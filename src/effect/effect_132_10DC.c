/**
 * @file effect_132_10DC.c
 * @brief Disolving Acid
 */
#include "common.h"
#include "effect/effect_132_10DC.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/lib/func_801A0020.h"
#include "effect/effect_132_024C.h"

#define D_801A92D0_UNK3BBC_COUNT 128
#define FUNC_801A165C_FLAG_2 0x2

typedef struct {
    /** 0x00 */ u8 pad0[6];
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u8 pad8[0x10];
    /** 0x18 */ s32 unk18;
} D_801A92D0_unk3BBC;

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x4E8];
    /** 0x0CE8 */ u8 unkCE8[0x1A2C - 0xCE8];
    /** 0x1A2C */ u8 unk1A2C[0x2190];
    /** 0x3BBC */ D_801A92D0_unk3BBC unk3BBC[D_801A92D0_UNK3BBC_COUNT];
    /** 0x49BC */ SVECTOR unk49BC[(0x21A2C - 0x49BC) / 8];
} D_801A92D0_data;

extern D_801A92D0_data *D_801CDD18;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A27C8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[30];
} func_801A19C8_arg0;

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

static D_801A92D0_unk3BBC *func_801A1A98(s16 arg0);

static void func_801A1A28(SVECTOR *arg0);

s32 func_801A17BC(func_801A19C8_arg0 *arg0);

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

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A14E8);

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

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A17BC);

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

static D_801A92D0_unk3BBC *func_801A1A98(s16 arg0) {
    s32 count = D_801A92D0_UNK3BBC_COUNT;
    D_801A92D0_unk3BBC *entry = D_801CDD18->unk3BBC;

    // The match needs the goto and the countdown: in a for, while or do loop gcc loads the -1
    // once before the loop, but the original loads it again for every entry.
loop:
    if (entry->unk6 != -1) {
        count--;
        entry++;
        if (count == 0) {
            return NULL;
        }
        goto loop;
    }
    entry->unk6 = arg0;
    entry->unk18 = 0;
    return entry;
}

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1ADC);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1CF0);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A1F10);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A2388);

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

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A2650);

INCLUDE_ASM("asm/ovl/effect_132/nonmatchings/effect_132_10DC", func_801A27C8);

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
