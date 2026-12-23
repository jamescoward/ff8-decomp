/**
 * @file effect_260_53B8.c
 * @brief Shockwave Pulsar (Quistis)
 */
#include "common.h"
#include "effect/effect_260_53B8.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object1.h"
#include "psxsdk/inline_c.h"

#define FUNC_801A5A60_GTE_FLAGS 0x60000

void func_801A53F0(s32 arg0);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801BA920_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801BA920_Struct_Unk8 unk8[1];
} D_801BA920_Struct;

extern D_801BA920_Struct *D_801BA920;

void func_801A54F8(void);

void func_801A53B8(D_801BA920_Struct *arg0) {
    D_801BA920 = arg0;
    arg0->unk0 = 0;
    D_801BA920->unk1 = 0;
    D_801BA920->unk3 = D_801BA920->unk4 = 0;
    D_801BA920->unk2 = 1;
}

void func_801A53F0(s32 arg0) {
    D_801BA920_Struct_Unk8 *entry = &D_801BA920->unk8[D_801BA920->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801BA920->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801BA920->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801BA920->unk2);
        D_801BA920->unk1 = entry->unk0 - 3;
    } else {
        D_801BA920->unk1 = 0;
    }
    D_801BA920->unk4++;
    D_801BA920->unk0 = 0;
}

void func_801A54C0(s16 arg0, u8 *arg1, s16 arg2) {
    D_801BA920_Struct *list = D_801BA920;
    D_801BA920_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A54F8(void) {
    D_801BA920_Struct_Unk8 *entry;

    if (D_801BA920->unk0 != 0) {
        return;
    }
    if (D_801BA920->unk4 < D_801BA920->unk3) {
        entry = &D_801BA920->unk8[D_801BA920->unk4];
        if (D_801BA920->unk1 != 0) {
            D_801BA920->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A53F0);
            D_801BA920->unk0 = 1;
        }
    } else if (D_801BA920->unk1 != 0) {
        D_801BA920->unk1--;
    }
}

s32 func_801A55A4(void) {
    if (D_801BA920->unk3 != D_801BA920->unk4 || D_801BA920->unk0 != 0 || D_801BA920->unk2 == 0 || D_801BA920->unk1 != 0) {
        func_801A54F8();
        return 1;
    }
    D_801BA920->unk3 = D_801BA920->unk4 = 0;
    D_801BA920->unk2 = 1;
    return 0;
}

static s32 func_801A562C(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801BA920->unk4 && D_801BA920->unk2 != 0 && D_801BA920->unk1 == 0) || arg0 + 1 < D_801BA920->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A54F8();
    }
    return ready;
}

static s32 func_801A56C0(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801BA920->unk4 && D_801BA920->unk2 != 0 && D_801BA920->unk1 == 0) || arg0 + 1 < D_801BA920->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A54F8();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5754);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A578C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A57C8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5820);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5870);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A589C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5958);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5A28);

void *func_801A5A60(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_801A5A60_GTE_FLAGS)) {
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

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5ED8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A60B0);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6130);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A61B0);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A61E8);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A62AC);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6414);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6494);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A64F4);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6724);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A691C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6988);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6C28);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A6F8C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A7084);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A7E0C);

INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A8468);
