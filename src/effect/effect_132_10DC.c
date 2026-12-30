/**
 * @file effect_132_10DC.c
 * @brief Disolving Acid
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "effect/effect_132_024C.h"
#include "effect/effect_132_10DC.h"
#include "effect/lib/fill.h"
#include "effect/lib/func_801A0020.h"
#include "effect/lib/pose.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

#define D_801A92D0_UNK0_COUNT 64
#define D_801A92D0_UNK700_COUNT 32
#define D_801A92D0_UNKA00_COUNT 16
#define D_801A92D0_UNKE00_COUNT 16
#define D_801A92D0_UNK3B80_COUNT 3
#define D_801A92D0_UNK3BBC_COUNT 128
#define D_801A529C_SIZE 128
#define FUNC_801A165C_FLAG_2 0x2

typedef struct D_801A92D0_unk3BBC {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ u8 pad14[0x18 - 0x14];
    /** 0x18 */ struct D_801A92D0_unk3BBC *unk18;
} D_801A92D0_unk3BBC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
} func_801A14E8_arg0; /* 0x1C */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[(0x2D8 - 0x18) / 4];
} func_801A19C8_arg0; /* 0x2D8 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ D_801A92D0_unk3BBC *unk10;
    /** 0x14 */ D_801A92D0_unk3BBC *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ u8 pad30[0x38 - 0x30];
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ u8 pad3E[0x40 - 0x3E];
} func_801A1F10_arg0; /* 0x40 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
} func_801A2650_arg0; /* 0x14 */

typedef struct {
    /** 0x0000 */ func_801A14E8_arg0 unk0[D_801A92D0_UNK0_COUNT];
    /** 0x0700 */ u8 unk700[D_801A92D0_UNK700_COUNT][0x18];
    /** 0x0A00 */ func_801A1F10_arg0 unkA00[D_801A92D0_UNKA00_COUNT];
    /** 0x0E00 */ func_801A19C8_arg0 unkE00[D_801A92D0_UNKE00_COUNT];
    /** 0x3B80 */ func_801A2650_arg0 unk3B80[D_801A92D0_UNK3B80_COUNT];
    /** 0x3BBC */ D_801A92D0_unk3BBC unk3BBC[D_801A92D0_UNK3BBC_COUNT];
    /** 0x49BC */ SVECTOR unk49BC[68];
    /** 0x4BDC */ u8 unk4BDC[0x10000];
    /** 0x14BDC */ u8 unk14BDC[0x24A20 - 0x14BDC];
} D_801A92D0_data;

extern D_801A92D0_data *D_801CDD18;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A27C8_arg0;

extern func_801A27C8_arg0 D_801CDD00;

extern BattleSpriteAnim D_801A2B78;

extern BattleSpritePrim *D_801CDD1C;

extern BattleEffectSlot *D_801CDCF4;

extern EffectAnimSet *D_801CDCF0;

extern D_801A92D0_data D_801A92D0;

extern func_800B2A84_List D_801A523C;

extern func_800B2A84_List D_801A526C;

extern EffectPoseModel D_801A48AC;

extern EffectPoseModel D_801A2F6C;

extern EffectPoseModel D_801A3C0C;

extern func_800B2A84_List D_801A528C;

extern u8 D_801A4E24[];

extern BattleSpriteAnim D_801A2C54;

extern BattleSpriteAnim D_801A2D98;

extern BattleSpriteAnim D_801A2E74;

extern u8 D_801A4FD8[];

extern SVECTOR D_801A51E8[5][2];

extern func_800B2A84_List D_801A524C;

extern func_800B2A84_List D_801A525C;

extern func_800B2A84_List D_801A527C;

extern u8 D_801A529C[D_801A529C_SIZE][D_801A529C_SIZE];

extern s16 D_801A929C[];

static D_801A92D0_unk3BBC *func_801A1A98(s32 arg0);

static void func_801A1A28(SVECTOR *arg0);

s32 func_801A17BC(func_801A19C8_arg0 *arg0);

s32 func_801A1F10(func_801A1F10_arg0 *arg0);

s32 func_801A27C8(func_801A27C8_arg0 *arg0);

void *func_801A10DC(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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

static s32 func_801A14E8(func_801A14E8_arg0 *arg0) {
    BattleSpritePrim *work = D_801CDD1C;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    s32 *frame;
    s32 offset;

    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unkC);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(work->mtx.t);
    work->mtx.t[0] += D_800F02C8.t[0];
    work->mtx.t[1] += D_800F02C8.t[1];
    work->mtx.t[2] += D_800F02C8.t[2];
    // The match needs a byte offset added to the address as a number, made with a shift.
    offset = arg0->unkC.pad << 1;
    frame = (s32 *)((u8 *)work->anim + ((BattleSpriteAnim *)((intrptr_t)work->anim + offset))->offsets[0]);
    work->sprites = (BattleSprite *)frame;
    work->spriteCount = *frame;
    work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
    D_801CDD14 = func_801A10DC(work, D_800FA5E8->ot, 2, D_801CDD14);
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 8) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    return 0;
}

static s32 func_801A165C(void) {
    func_800B2A84_Node *node = D_801A523C.unk0;
    func_800B2A84_Node *last = NULL;
    s32 count = 0;

    while (node != NULL) {
        if (node->unk8(node) & FUNC_801A165C_FLAG_2) {
            node->unk0 = 0;
            if (last != NULL) {
                last->unk4 = node->unk4;
            } else {
                D_801A523C.unk0 = node->unk4;
            }
        } else {
            last = node;
            count++;
        }
        node = node->unk4;
    }
    D_801A523C.unk4 = last;
    return count;
}

s32 func_801A170C(void) {
    BattleSpritePrim *work;
    s32 count;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->anim = &D_801A2B78;
    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] = work->mtx.m[2][1] = 0;
    work->mtx.m[0][0] = work->mtx.m[1][1] = work->mtx.m[2][2] = 0x400;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    D_801CDD1C = work;
    work->clutRow[0] = D_801A2B78.clutRow[0];
    work->clutRow[1] = D_801A2B78.clutRow[1];
    work->clutRow[2] = D_801A2B78.clutRow[2];
    work->clutRow[3] = D_801A2B78.clutRow[3];
    count = func_801A165C();
    func_800B36B8(sizeof(BattleSpritePrim));
    return count;
}

s32 func_801A17BC(func_801A19C8_arg0 *arg0) {
    func_801A0350_arg2 req;
    BattleSpritePrim *prim;
    u32 frame;

    req.unk8 = D_801CDD18->unk49BC;
    req.unk0 = arg0->unk10;
    effectPoseWalk(arg0->unk18, func_801A0350, (EffectDrawRequest *)&req);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    if (arg0->unkC < 9) {
        func_800C96E4(&arg0->unk10, 0x800, -0x200);
        prim->anim = &D_801A2E74;
        prim->frame = arg0->unkC;
        prim->flags = 0;
        D_801CDD14 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CDD14);
    }
    frame = arg0->unkC - 4;
    if (frame < 12) {
        func_800C96E4(&arg0->unk10, 0x800, -0x200);
        prim->anim = &D_801A2C54;
        prim->frame = frame;
        prim->flags = 0;
        D_801CDD14 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CDD14);
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return (arg0->unkC > 15) * 2;
}

static void func_801A1930(SVECTOR *arg0) {
    func_801A19C8_arg0 *task;

    task = func_800B2A84(&D_801A526C, func_801A17BC);
    task->unkC = 0;
    task->unk10 = *arg0;
    if (rand() & 1) {
        effectPoseInit(&D_801A2F6C, task->unk18, 0xB0);
    } else {
        effectPoseInit(&D_801A3C0C, task->unk18, 0xB0);
    }
}

s32 func_801A19C8(func_801A19C8_arg0 *arg0) {
    func_801A0350_arg2 req;

    req.unk8 = D_801CDD18->unk49BC;
    req.unk0 = arg0->unk10;
    return effectPoseWalk(arg0->unk18, func_801A0350, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

static void func_801A1A28(SVECTOR *arg0) {
    func_801A19C8_arg0 *task;

    task = func_800B2A84(&D_801A526C, func_801A19C8);
    task->unkC = 0;
    task->unk10 = *arg0;
    effectPoseInit(&D_801A48AC, task->unk18, 0x78);
}

static D_801A92D0_unk3BBC *func_801A1A98(s32 arg0) {
    s32 count = D_801A92D0_UNK3BBC_COUNT;
    D_801A92D0_unk3BBC *entry = D_801CDD18->unk3BBC;

    // The match needs the goto and the countdown: in a for, while or do loop gcc loads the -1
    // once before the loop, but the original loads it again for every entry.
loop:
    if (entry->unk0.pad != -1) {
        count--;
        entry++;
        if (count == 0) {
            return NULL;
        }
        goto loop;
    }
    entry->unk0.pad = arg0;
    entry->unk18 = NULL;
    return entry;
}

static void func_801A1ADC(D_801A92D0_unk3BBC *arg0, D_801A92D0_unk3BBC *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 x;
    s32 y;
    s32 absDy;
    s32 absDx;
    s32 length;
    s32 dirX;
    s32 dirY;
    s32 scale;

    if (arg0->unkC < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unkC < 0) {
            return;
        }
        y = arg1->unk8.vx - arg0->unk8.vx;
        absDx = y;
        if (absDx < 0) {
            absDx = -absDx;
        }
        if (absDx > D_801A529C_SIZE - 1) {
            absDx = D_801A529C_SIZE - 1;
        }
        x = arg0->unk8.vy - arg1->unk8.vy;
        absDy = x;
        if (absDy < 0) {
            absDy = -absDy;
        }
        if (absDy > D_801A529C_SIZE - 1) {
            absDy = D_801A529C_SIZE - 1;
        }
        length = D_801A529C[absDy][absDx];
        if (arg2 != NULL) {
            if (length == 0) {
                x = arg3->vx = arg2->vx;
                y = arg3->vy = arg2->vy;
            } else {
                dirX = (x << 12) / length;
                dirY = (y << 12) / length;
                x = dirX + arg2->vx;
                y = dirY + arg2->vy;
                arg3->vx = dirX;
                arg3->vy = dirY;
                if (x == 0 && y == 0) {
                    x = dirX * 2;
                    y = dirY * 2;
                }
                // the match needs length reused here, and the subtraction in its own statement
                length = (x * x + y * y) >> 13;
                length = ONE * 4 - length;
                x = (x * length) >> 13;
                y = (y * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unkC = -1;
                return;
            }
            x = (x << 12) / length;
            y = (y << 12) / length;
            arg3->vx = x;
            arg3->vy = y;
        }
        scale = arg1->unk0.pad * 32 / (arg0->unkC + 512);
        x = (x * scale) >> 12;
        y = (y * scale) >> 12;
    } else {
        x = y = 0;
    }
    arg0->unk10.vx = arg0->unk8.vx + x;
    arg0->unk8.vx -= x;
    arg0->unk10.vy = arg0->unk8.vy + y;
    arg0->unk8.vy -= y;
}

static void func_801A1CF0(D_801A92D0_unk3BBC *arg0, s32 arg1) {
    DVECTOR dir;
    D_801A92D0_unk3BBC *entry;
    D_801A92D0_unk3BBC *next;
    POLY_GT4 *prim;
    u32 *ot;
    s32 top;
    u16 bottom;
    s32 i;

    entry = arg0;
    func_801A1ADC(entry, entry->unk18, NULL, &dir);
    entry = entry->unk18;
    // the match needs both loops to count down and to end on i != -1
    for (i = arg1 - 3; i != -1; i--) {
        func_801A1ADC(entry, entry->unk18, &dir, &dir);
        entry = entry->unk18;
    }
    func_801A1ADC(entry, NULL, &dir, NULL);

    entry = arg0;
    for (i = arg1 - 2; i != -1; i--) {
        next = entry->unk18;
        if (entry->unkC > 0 && next->unkC > 0 && entry->unkE < 8) {
            prim = D_801CDD14;
            D_801CDD14 = prim + 1;
            // x and y are copied as one word, and u, v and the CLUT or texture page are stored as one
            *(s32 *)&prim->x0 = *(s32 *)&entry->unk8;
            *(s32 *)&prim->x1 = *(s32 *)&entry->unk10;
            top = (224 - ((u16)entry->unkE << 5)) << 8; // the match needs the cast, or gcc loads it signed
            bottom = top + 0x2000;
            if (bottom > 0xFF00) {
                bottom = 0xFF00;
            }
            *(u32 *)&prim->u0 = (getClut(320, 240) << 16) | bottom | 72;
            *(u32 *)&prim->u1 = (getTPage(1, 1, 576, 256) << 16) | bottom | 120;
            *(s16 *)&prim->u2 = top | 72;
            *(s16 *)&prim->u3 = top | 120;
            *(s32 *)&prim->x2 = *(s32 *)&next->unk8;
            *(s32 *)&prim->x3 = *(s32 *)&next->unk10;
            // r, g, b and code in one store
            *(u32 *)&prim->r0 = *(u32 *)&prim->r1 = 0x808080;
            *(u32 *)&prim->r2 = *(u32 *)&prim->r3 = 0x808080;
            setPolyGT4(prim);
            setSemiTrans(prim, 1);
            ot = &D_800FA5E8->ot[(entry->unkC + next->unkC) >> 3];
            addPrim(ot, prim);
        }
        entry = next;
    }
}

#ifdef NON_MATCHING
s32 func_801A1F10(func_801A1F10_arg0 *arg0) {
    SVECTOR pos;
    D_801A92D0_unk3BBC *entry;
    D_801A92D0_unk3BBC *point;
    D_801A92D0_unk3BBC *next;
    func_801A14E8_arg0 *task;
    BattleSpritePrim *prim;
    s32 weight;
    s32 index;
    s32 i;

    if (arg0->unk3C > 0) {
        entry = func_801A1A98(arg0->unk3A);
        if (entry == NULL) {
            arg0->unk18.pad = 0x1000;
            goto draw;
        }
        entry->unkE = arg0->unkE++;
        arg0->unk14->unk18 = entry;
        arg0->unk14 = entry;
        arg0->unk3C--;
    }
    arg0->unk18.pad += 0x100;
    weight = arg0->unk18.pad;
    weight = D_801A929C[weight / 256];
    weight -= 0xC0;
    entry = arg0->unk10;
    do {
        if (weight > 0x1080 && entry == arg0->unk10) {
            if (entry->unkE == 0) {
                if (arg0->unk28.pad == 0) {
                    func_801A1930(&arg0->unk28);
                } else {
                    func_801A1A28(&arg0->unk28);
                }
            }
            entry->unk0.pad = -1;
            arg0->unk10 = entry->unk18;
            arg0->unkE--;
            if (arg0->unkE < 2) {
                return 2;
            }
        }
        if (weight >= 0x1080) {
            weight = ONE;
        }
        gte_lddp(ONE - weight);
        gte_ldsv(&arg0->unk18);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&arg0->unk20);
        gte_gpl1();
        gte_stsv(&pos);
        gte_lddp(ONE - weight);
        gte_ldsv(&pos);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&arg0->unk28);
        gte_gpl1();
        gte_stsv(&entry->unk0);
        entry = entry->unk18;
        weight -= 0xC0;
    } while (entry != NULL);
    for (i = 3; i != 0; i--) {
        index = rand() & 3;
        point = arg0->unk10;
        next = point->unk18;
        while (next != NULL) {
            if (point->unkE == index) {
                task = func_800B2A84(&D_801A523C, func_801A14E8);
                if (task != NULL) {
                    task->unkC = point->unk0;
                    task->unkC.pad = 0;
                    task->unk14.vx = ((next->unk0.vx - point->unk0.vx) >> 1) + (rand() & 0x7F) - 64;
                    task->unk14.vy = ((next->unk0.vy - point->unk0.vy) >> 1) + (rand() & 0x7F) - 64;
                    task->unk14.vz = ((next->unk0.vz - point->unk0.vz) >> 1) + (rand() & 0x7F) - 64;
                }
            }
            point = next;
            next = next->unk18;
        }
    }
draw:
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    entry = arg0->unk10;
    do {
        s32 depth;

        gte_ldv0(&entry->unk0);
        gte_rtps();
        gte_stsxy(&entry->unk8);
        gte_stszotz(&depth);
        entry->unkC = depth;
        entry = entry->unk18;
    } while (entry != NULL);
    if (arg0->unkE >= 2) {
        func_801A1CF0(arg0->unk10, arg0->unkE);
    }
    if (arg0->unkC < 8) {
        func_800C96E4(&arg0->unk18, 0x1000, -0x400);
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801A2D98;
        prim->frame = arg0->unkC;
        prim->flags = 0;
        D_801CDD14 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CDD14);
        func_800B36B8(sizeof(BattleSpritePrim));
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1F10);
#endif

static D_801A92D0_unk3BBC *func_801A2388(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, SVECTOR *arg4, SVECTOR *arg5) {
    SVECTOR offset;
    D_801A92D0_unk3BBC *entry;
    func_801A1F10_arg0 *task;

    entry = func_801A1A98(arg3);
    if (entry != NULL) {
        task = func_800B2A84(&D_801A525C, func_801A1F10);
        if (task != NULL) {
            entry->unkE = 0;
            if (arg5->pad == 0) {
                offset.vx = arg5->vx >> 1;
                offset.vy = 0;
                offset.vz = 0;
                ApplyMatrixSV(&D_801CDCF4->mtx, &offset, &offset);
                arg1->vx += offset.vx;
                arg1->vz += offset.vz;
                arg1->vy = 0;
                arg1->pad = 1;
            } else {
                arg1->pad = 0;
            }
            task->unkC = 0;
            task->unk18 = *arg0;
            task->unk20 = task->unk18;
            task->unk20.vx += arg4->vx >> 1;
            task->unk20.vy += arg4->vy;
            task->unk20.vz += arg4->vz >> 1;
            task->unk28 = *arg1;
            task->unkE = 1;
            task->unk18.pad = 0;
            task->unk10 = task->unk14 = entry;
            task->unk38 = arg2;
            task->unk3C = 8;
            task->unk3A = arg3;
            return entry;
        }
        entry->unk0.pad = -1;
    }
    return NULL;
}

void func_801A257C(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801CDCF4->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801CDCF4->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static s32 func_801A2650(func_801A2650_arg0 *arg0) {
    SVECTOR from;
    SVECTOR to;
    SVECTOR dir;
    SVECTOR *points;
    u32 time;

    if (arg0->unkC == 10) {
        func_800C4764(D_801A4FD8, 0, 0x80);
    }
    time = arg0->unkC - 20;
    if (time < 10 && !(time & 1)) {
        points = D_801A51E8[time >> 1];
        func_801A257C(points, &from);
        points++;
        func_800B3960(arg0->unk10, (rand() * arg0->unk10->unk060.mesh->skeleton->count) >> 15, 0, &to);
        ApplyMatrixSV(&D_801CDCF4->mtx, points, &dir);
        func_801A2388(&from, &to, arg0->unk10 - D_800EF2D0, 150, &dir, points);
    }
    if (arg0->unkC >= 45) {
        func_800BFE1C(D_801CDCF0->anims->parts);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A27C8(func_801A27C8_arg0 *arg0) {
    func_801A2650_arg0 *task;
    BattleEffectSlot *slot;
    D_801A92D0_unk3BBC *entry;
    s32 shotsRunning;
    s32 splashesRunning;
    s32 otherRunning;
    s32 trailsRunning;
    s32 spritesRunning;
    s32 count;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801CDD14 = D_801CDD18->unk4BDC;
    } else {
        arg0->unk10 = 1;
        D_801CDD14 = D_801CDD18->unk14BDC;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A527C, D_801CDD18->unk3B80, sizeof(func_801A2650_arg0), D_801A92D0_UNK3B80_COUNT);
            func_800B2A00(&D_801A526C, D_801CDD18->unkE00, sizeof(func_801A19C8_arg0), D_801A92D0_UNKE00_COUNT);
            func_800B2A00(&D_801A525C, D_801CDD18->unkA00, sizeof(func_801A1F10_arg0), D_801A92D0_UNKA00_COUNT);
            func_800B2A00(&D_801A524C, D_801CDD18->unk700, sizeof(D_801CDD18->unk700[0]), D_801A92D0_UNK700_COUNT);
            func_800B2A00(&D_801A523C, D_801CDD18->unk0, sizeof(func_801A14E8_arg0), D_801A92D0_UNK0_COUNT);
            entry = D_801CDD18->unk3BBC;
            for (count = D_801A92D0_UNK3BBC_COUNT; count != 0; count--, entry++) {
                entry->unk0.pad = -1;
            }
        }
        if (arg0->unkE <= D_801CDCF0->anims->unk011) {
            slot = &D_800EF2D0[D_801CDCF0->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801CDD18->unk3B80;
            for (i = 0; i < D_801A92D0_UNK3B80_COUNT; i++, task++) {
                if ((task->node.unk0 & 1) && task->unk10 == slot) {
                    arg0->unkC = 0;
                    goto run;
                }
            }
            task = func_800B2A84(&D_801A527C, func_801A2650);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, 2);
                task->unkE = arg0->unkE;
                task->unk10 = slot;
                arg0->unkE++;
            }
        }
    }
run:
    if (arg0->unkF != 0) {
        shotsRunning = func_800B2B68(&D_801A527C);
        splashesRunning = func_800B2B68(&D_801A526C);
        otherRunning = func_800B2B68(&D_801A524C);
        trailsRunning = func_800B2B68(&D_801A525C);
        spritesRunning = func_801A170C();
        if (arg0->unkF != 0 && shotsRunning == 0 && splashesRunning == 0 && otherRunning == 0 && trailsRunning == 0 && spritesRunning == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A2AA8(EffectAnimSet *arg0) {
    func_801A27C8_arg0 *task;

    func_800BB084(&D_801A92D0);
    D_801CDD18 = &D_801A92D0;
    D_801CDCF0 = arg0;
    D_801CDCF4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A528C, &D_801CDD00, sizeof(D_801CDD00), 1);
    task = func_800B2A84(&D_801A528C, func_801A27C8);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A4E24);
    return &D_801A528C;
}
