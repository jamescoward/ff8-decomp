/**
 * @file effect_106_152C.c
 * @brief Reflect
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_106.h"
#include "effect/effect_106_152C.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

#define FUNC_801A1FC4_FLAG_2 0x2

#define D_801B1554_COUNT 1
#define D_801B1574_COUNT 3
#define D_801B1694_COUNT 256
#define D_801B3294_COUNT 24
#define D_801B3534_COUNT 9

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ MATRIX unk14;
    /** 0x34 */ MATRIX unk34;
    /** 0x54 */ SVECTOR unk54;
} func_801A2334_arg0; /* 0x5C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ func_801A2334_arg0 *unk18;
} func_801A1750_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 padF[0x10 - 0xF];
    /** 0x10 */ s32 unk10;
} func_801A27B0_arg0; /* 0x14 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ BattleSprite unk4[1];
} func_801A1DCC_frame;

// A list like func_800B2A84_List, with the pool its nodes come from.
typedef struct {
    /** 0x00 */ func_800B2A84_Node *unk0;
    /** 0x04 */ func_800B2A84_Node *unk4;
    /** 0x08 */ func_800B2A84_Node *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801AD514_List;

extern s32 D_801AA5F0[];
extern SVECTOR D_801AA5F8[];
extern s32 D_801AC510[];
extern s32 D_801AC5E8[];
extern u8 D_801ACC70[];
extern u8 D_801A2C24[];
extern u8 D_801AD420[];
extern func_800B2A84_List D_801AD4F4;
extern func_800B2A84_List D_801AD504;
extern func_800B2A84_List D_801AD524;
extern func_800B2A84_List D_801AD534;
extern s16 D_801B1544;
extern s16 D_801B1546;
extern EffectAnimSet *D_801B1548;
extern func_801A27B0_arg0 D_801B1554[D_801B1554_COUNT];
extern func_801A2334_arg0 D_801B1574[D_801B1574_COUNT];
extern func_801A1750_arg0 D_801B1694[D_801B1694_COUNT];
extern func_801A1750_arg0 D_801B3294[D_801B3294_COUNT];
extern func_801A1750_arg0 D_801B3534[D_801B3534_COUNT];
extern void *D_801B3630;
extern u8 D_801B3634[2][0x10000];

extern BattleSpritePrim *D_801D3638;

extern BattleSpriteAnim D_801AA444;

static s32 func_801A1FC4(void);

extern DVECTOR D_801AD544[];

extern s32 D_801D3634;

static void func_801A1D94(s32 arg0);

extern D_801AD514_List D_801AD514;

void func_801A152C(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR pt1;
    SVECTOR pt2;

    func_800B3960(arg0, 0xF1, 0, &pt1);
    func_800B3960(arg0, 0xF0, 0, &pt2);
    arg1->vx = (pt1.vx + pt2.vx) >> 1;
    arg1->vy = (pt1.vy + pt2.vy) >> 1;
    arg1->vz = (pt1.vz + pt2.vz) >> 1;
}

void func_801A15C8(s16 arg0, MATRIX *arg1, s16 arg2) {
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

static void func_801A1668(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = ONE;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

static void func_801A16DC(s16 arg0, MATRIX *arg1) {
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

static s32 func_801A1750(func_801A1750_arg0 *arg0) {
    SVECTOR pos;
    VECTOR trans;
    MATRIX mtx;
    BattleEffectPrim *prim;
    s16 scale;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    pos.vx = pos.vy = 0;
    pos.vz = arg0->unkE;
    SetRotMatrix(&arg0->unk18->unk34);
    SetTransMatrix(&arg0->unk18->unk34);
    gte_ldv0(&pos);
    gte_rt();
    gte_stlvnl(&trans);
    // SetTransMatrix only reads t, the last member, so this points it at a matrix whose t is trans.
    SetTransMatrix((MATRIX *)((u8 *)&trans - (sizeof(MATRIX) - sizeof(mtx.t))));
    scale = arg0->unk10;
    mtx.m[0][1] = mtx.m[0][2] = mtx.m[1][0] = mtx.m[1][2] = mtx.m[2][0] = mtx.m[2][1] = 0;
    mtx.m[0][0] = mtx.m[1][1] = mtx.m[2][2] = scale;
    MulMatrix(&mtx, &arg0->unk18->unk34);
    SetRotMatrix(&mtx);
    prim->dispatch = D_801AC5E8;
    prim->depth = rsin(arg0->unkC * 1024 / 20);
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_801B3630 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B3630);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (arg0->unkC >= 20) {
        return 2;
    }
    arg0->unk12 += arg0->unk14;
    if (arg0->unk12 < 16) {
        arg0->unk12 = 16;
    }
    arg0->unk10 += arg0->unk12;
    arg0->unkC++;
    return 0;
}


static void *func_801A1908(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        // The sprite's first two words are laid out like the packet's colour and texture words.
        *(u32 *)&p->r0 = *(u32 *)&sprite->w;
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
        p->clut += arg0->clutRow[(u16)flags >> BATTLE_SPRITE_CLUT_ROW_SHIFT] << 6;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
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


void func_801A1D14(SVECTOR *arg0, SVECTOR *arg1, s32 arg2) {
    DVECTOR *turn = &D_801AD544[arg2 & 0xFFF];
    s32 cosine = turn->vy;
    s32 sine = -turn->vx;

    arg1->vx = (arg0->vx * cosine - arg0->vy * sine) >> 12;
    arg1->vy = (arg0->vx * sine + arg0->vy * cosine) >> 12;
    arg1->vz = arg0->vz;
}

static void func_801A1D94(s32 arg0) {
    D_801D3634 = arg0;
}

static s32 func_801A1DA0(void) {

    D_801D3634 = (D_801D3634 * 128 - D_801D3634 - D_801D3634 - D_801D3634 + 14) & 0x7FFF;
    return D_801D3634;
}

static s32 func_801A1DCC(func_801A1750_arg0 *arg0) {
    SVECTOR out;
    SVECTOR pos;
    BattleSpritePrim *prim = D_801D3638;
    BattleSpriteAnim *anim;
    u16 *offsets;
    func_801A1DCC_frame *frame;

    if (arg0->unk18->unkC >= 20) {
        if (arg0->unk14 == 0) {
            arg0->unk14 = (func_801A1DA0() & 0x3F) + 128;
        } else {
            arg0->unk14 -= 16;
            if (arg0->unk14 <= 0) {
                arg0->unk14 = 1;
            }
        }
        pos = arg0->unk18->unk54;
        arg0->unk12 += arg0->unk14;
        pos.vz = arg0->unk12;
        func_801A1D14(&pos, &out, arg0->unkE);
    } else {
        func_801A1D14(&arg0->unk18->unk54, &out, arg0->unkE);
        arg0->unk12 = arg0->unk18->unk54.vz;
    }
    gte_SetRotMatrix(&arg0->unk18->unk34);
    gte_SetTransMatrix(&arg0->unk18->unk34);
    gte_ldv0(&out);
    gte_rt();
    gte_stlvnl(prim->mtx.t);
    prim->mtx.m[0][0] = prim->mtx.m[1][1] = prim->mtx.m[2][2] = arg0->unk10;
    anim = prim->anim;
    offsets = anim->offsets; // the code only matches with this local
    // Frames are stored as byte offsets from the start of the animation.
    frame = (func_801A1DCC_frame *)((u8 *)anim + offsets[arg0->unkC]);
    // The code only matches when sprites first holds the frame itself, and the
    // address of the first sprite is then taken from it with a cast.
    prim->sprites = (BattleSprite *)frame;
    prim->spriteCount = frame->unk0;
    prim->sprites = ((func_801A1DCC_frame *)prim->sprites)->unk4;
    D_801B3630 = func_801A1908(prim, D_800FA5E8->ot, 2, D_801B3630);
    if (arg0->unkC >= 15) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}


static s32 func_801A1FC4(void) {
    func_800B2A84_Node *node = D_801AD514.unk0;
    func_800B2A84_Node *last = NULL;
    s32 count = 0;

    while (node != NULL) {
        if (node->unk8(node) & FUNC_801A1FC4_FLAG_2) {
            node->unk0 = 0;
            if (last != NULL) {
                last->unk4 = node->unk4;
            } else {
                D_801AD514.unk0 = node->unk4;
            }
        } else {
            last = node;
            count++;
        }
        node = node->unk4;
    }
    D_801AD514.unk4 = last;
    return count;
}

s32 func_801A2074(void) {
    BattleSpritePrim *work;
    s32 count;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->anim = &D_801AA444;
    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] = work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    D_801D3638 = work;
    work->clutRow[0] = D_801AA444.clutRow[0];
    work->clutRow[1] = D_801AA444.clutRow[1];
    work->clutRow[2] = D_801AA444.clutRow[2];
    work->clutRow[3] = D_801AA444.clutRow[3];
    count = func_801A1FC4();
    func_800B36B8(sizeof(BattleSpritePrim));
    return count;
}

static s32 func_801A2114(func_801A1750_arg0 *arg0) {
    SVECTOR out;
    MATRIX mtx;
    MATRIX rot;
    MATRIX scale;
    BattleEffectPrim *prim;

    prim = func_800B3698(sizeof(BattleEffectPrim));
    func_801A1D14(&arg0->unk18->unk54, &out, arg0->unk10);
    SetRotMatrix(&arg0->unk18->unk34);
    SetTransMatrix(&arg0->unk18->unk34);
    gte_ldv0(&out);
    gte_rt();
    gte_stlvnl(mtx.t);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
    if (arg0->unkC > 10) {
        prim->depth = (arg0->unkC - 10) * ONE / 6;
        scale.m[0][0] = ONE - prim->depth;
        prim->depth = (prim->depth >> 1) + ONE / 2;
    } else {
        scale.m[0][0] = ONE;
        prim->depth = ONE / 2;
    }
    scale.m[1][1] = scale.m[2][2] = ONE;
    scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
    func_801A16DC(-arg0->unk10, &rot);
    MulMatrix(&rot, &scale);
    MulMatrix2(&arg0->unk18->unk34, &rot);
    func_801A1668(arg0->unkE, &mtx);
    MulMatrix2(&rot, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim->dispatch = D_801AC510;
    D_801B3630 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801B3630);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (arg0->unkC >= 16) {
        return 2;
    }
    arg0->unk10 += arg0->unk12;
    arg0->unkE += arg0->unk14;
    arg0->unkC++;
    return 0;
}


static s32 func_801A2334(func_801A2334_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR unused[3]; // the original stack frame has room for them
    func_801A1750_arg0 *task;
    func_801A146C_arg0 *work;
    void **head;
    func_800B2A84_Node *node;
    SVECTOR *from;
    SVECTOR *to;
    s32 scale;
    s32 index;
    s32 part;
    s32 step;
    s32 i;
    s32 j;
    u32 time;

    scale = arg0->unk10->unk026 * 4;
    if (scale > 0x1000) {
        scale = 0x1000;
    }
    func_801A15C8(arg0->unk10->facing, &arg0->unk14, scale);
    CompMatrix(&D_800F02C8, &arg0->unk14, &arg0->unk34);
    time = arg0->unkC;
    if (time < 20) {
        part = (-(time << 12) + (time << 16)) / 20;
        index = part >> 12;
        part &= 0xFFF;
        from = &D_801AA5F8[index];
        to = from + 1;
        arg0->unk54.vy = from->vy + (((to->vy - from->vy) * part) >> 12);
        arg0->unk54.vz = from->vz + (((to->vz - from->vz) * part) >> 12);
        arg0->unk54.vx = 0;
        step = func_801A1DA0();
        // The match needs the count to go down.
        for (i = 12; i != 0; i--) {
            // func_800B2A84 written out, for the list that has its own pool; the match needs the jump out of the search.
            node = D_801AD514.unk8;
            for (j = 0; j < D_801AD514.unkE; j++) {
                if (!(node->unk0 & FUNC_800B2A38_FLAG_1)) {
                    node->unk0 |= FUNC_800B2A38_FLAG_1;
                    node->unk2 = 0;
                    node->unk4 = NULL;
                    node->unk8 = (s32 (*)(func_800B2A84_Node *))func_801A1DCC;
                    if (D_801AD514.unk4 != NULL) {
                        D_801AD514.unk4->unk4 = node;
                    } else {
                        D_801AD514.unk0 = node;
                    }
                    D_801AD514.unk4 = node;
                    task = (func_801A1750_arg0 *)node;
                    goto found;
                }
                node = (func_800B2A84_Node *)((u8 *)node + D_801AD514.unkC);
            }
            task = NULL;
        found:
            if (task != NULL) {
                task->unkE = step;
                step += 0x155;
                task->unkC = task->unk12 = task->unk14 = 0;
                task->unk18 = arg0;
                task->unk10 = (func_801A1DA0() & 0x3FF) + 0x200;
            }
        }
    }
    time = arg0->unkC - 5;
    if (time < 35) {
        work = func_800B3698(sizeof(func_801A146C_arg0));
        work->unk0 = D_801AA5F0;
        work->unk10.w = work->unk10.h = 0x100;
        work->unk10.x = work->unk10.y = 0;
        work->unk18.w = 0x40;
        work->unk18.x = work->unk18.y = 0;
        work->unk18.h = 0x80;
        work->unkC = 0;
        work->unkE = -((u16)arg0->unkC * 8) & 0x7F;
        work->unk5C = D_801B1544;
        work->unk4.r = work->unk4.g = work->unk4.b = 0;
        if (time < 21) {
            work->unk5E = D_801B1544 + D_801B1546 * (time + 1) / 20;
            work->unk8 = 0;
        } else {
            work->unk5E = D_801B1544 + D_801B1546;
            work->unk8 = ((time - 20) << 12) / 15;
        }
        SetRotMatrix(&arg0->unk34);
        SetTransMatrix(&arg0->unk34);
        head = &D_801B3630;
        *head = func_801A146C(work, D_800FA5E8->ot, 2, *head);
        if (time < 18 && time % 6 == 0) {
            task = func_800B2A84(&D_801AD534, func_801A1750);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                task->unk18 = arg0;
                task->unkE = (work->unk5E * scale) >> 12;
                task->unk10 = 0x800;
                task->unk12 = 0x100;
                task->unk14 = -8;
            }
        }
        func_800B36B8(sizeof(func_801A146C_arg0));
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(arg0->unk10, &pos);
        func_800C4784(D_801AD420, 0x101, &pos);
    }
    if (arg0->unkC == 35) {
        func_800BFE1C(D_801B1548->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 40) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

static s32 func_801A27B0(func_801A27B0_arg0 *arg0) {
    SVECTOR pos;
    func_801A2334_arg0 *main;
    func_801A1750_arg0 *task;
    BattleEffectSlot *slot;
    s32 angle;
    s32 mains;
    s32 rings;
    s32 waves;
    s32 sprites;
    s32 i;
    s32 j;

    if (arg0->unk10 != 0) {
        D_801B3630 = D_801B3634[0];
        arg0->unk10 = 0;
    } else {
        D_801B3630 = D_801B3634[1];
        arg0->unk10 = 1;
    }
    if (arg0->unkC == 0 && D_801B1548->anims->unk011 >= arg0->unkE) {
        slot = &D_800EF2D0[D_801B1548->anims[arg0->unkE].parts->half[0].unk0];
        for (i = 0, main = D_801B1574; i < D_801B1574_COUNT; i++, main++) {
            if ((main->node.unk0 & FUNC_800B2A38_FLAG_1) && main->unk10 == slot && main->unkC < 36) {
                arg0->unkC = 0;
                goto run;
            }
        }
        main = func_800B2A84(&D_801AD504, func_801A2334);
        effectFillWords((s32 *)&main->unkC, 0, (sizeof(*main) - sizeof(main->node)) / sizeof(s32));
        main->unkE = arg0->unkE;
        main->unk10 = slot;
        func_801A152C(slot, &pos);
        main->unk14.t[0] = pos.vx;
        main->unk14.t[1] = pos.vy;
        main->unk14.t[2] = pos.vz;
        arg0->unkE++;
        angle = func_801A1DA0();
        // The match needs the count to go down.
        for (j = 8; j != 0; j--) {
            task = func_800B2A84(&D_801AD524, func_801A2114);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                task->unkE = 0x400;
                task->unk18 = main;
                task->unk10 = angle;
                task->unk12 = 0x10;
                if (func_801A1DA0() & 1) {
                    task->unk12 = -task->unk12;
                }
                angle += 0x200;
                task->unk14 = -37 - (func_801A1DA0() & 0x1F);
            }
        }
    }
run:
    mains = func_800B2B68(&D_801AD504);
    rings = func_800B2B68(&D_801AD524);
    waves = func_800B2B68(&D_801AD534);
    sprites = func_801A2074();
    if (mains == 0 && sprites == 0 && rings == 0 && waves == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A2A80(EffectAnimSet *arg0) {
    func_801A27B0_arg0 *task;
    SVECTOR *vertex;
    s16 low;
    s16 high;
    s32 count;

    D_801B1548 = arg0;
    func_800B2A00(&D_801AD4F4, D_801B1554, sizeof(func_801A27B0_arg0), D_801B1554_COUNT);
    task = func_800B2A84(&D_801AD4F4, func_801A27B0);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
    func_800B2A00(&D_801AD504, D_801B1574, sizeof(func_801A2334_arg0), D_801B1574_COUNT);
    func_800B2A00(&D_801AD514, D_801B1694, sizeof(func_801A1750_arg0), D_801B1694_COUNT);
    func_800B2A00(&D_801AD524, D_801B3294, sizeof(func_801A1750_arg0), D_801B3294_COUNT);
    func_800B2A00(&D_801AD534, D_801B3534, sizeof(func_801A1750_arg0), D_801B3534_COUNT);
    vertex = D_801AA5F8;
    high = vertex->vz;
    count = ((s32 *)vertex)[-1] - 1;
    vertex++;
    low = high;
    do {
        if (vertex->vz < low) {
            low = vertex->vz;
        } else if (vertex->vz > high) {
            high = vertex->vz;
        }
        count--;
        vertex++;
    } while (count != 0);
    D_801B1544 = low;
    D_801B1546 = high - low;
    D_801B1546 += D_801B1546 >> 4;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801ACC70);
        func_800BB084(D_801A2C24);
    }
    func_801A1D94(rand());
    return &D_801AD4F4;
}
