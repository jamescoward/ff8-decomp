/**
 * @file effect_070_5440.c
 * @brief Shockwave Pulsar
 */
#include "common.h"
#include "effect/effect_070_5440.h"
#include "battle/bc_object1.h"
#include "psxsdk/inline_c.h"

#define FUNC_801A5A6C_GTE_FLAGS 0x60000

void func_801A5478(s32 arg0);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801B8CDC_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801B8CDC_Struct_Unk8 unk8[1];
} D_801B8CDC_Struct;

extern D_801B8CDC_Struct *D_801B8CDC;

void func_801A5580(void);

void func_801A5440(D_801B8CDC_Struct *arg0) {
    D_801B8CDC = arg0;
    arg0->unk0 = 0;
    D_801B8CDC->unk1 = 0;
    D_801B8CDC->unk3 = D_801B8CDC->unk4 = 0;
    D_801B8CDC->unk2 = 1;
}

void func_801A5478(s32 arg0) {
    D_801B8CDC_Struct_Unk8 *entry = &D_801B8CDC->unk8[D_801B8CDC->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B8CDC->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B8CDC->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B8CDC->unk2);
        D_801B8CDC->unk1 = entry->unk0 - 3;
    } else {
        D_801B8CDC->unk1 = 0;
    }
    D_801B8CDC->unk4++;
    D_801B8CDC->unk0 = 0;
}

void func_801A5548(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B8CDC_Struct *list = D_801B8CDC;
    D_801B8CDC_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A5580(void) {
    D_801B8CDC_Struct_Unk8 *entry;

    if (D_801B8CDC->unk0 != 0) {
        return;
    }
    if (D_801B8CDC->unk4 < D_801B8CDC->unk3) {
        entry = &D_801B8CDC->unk8[D_801B8CDC->unk4];
        if (D_801B8CDC->unk1 != 0) {
            D_801B8CDC->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A5478);
            D_801B8CDC->unk0 = 1;
        }
    } else if (D_801B8CDC->unk1 != 0) {
        D_801B8CDC->unk1--;
    }
}

s32 func_801A562C(void) {
    if (D_801B8CDC->unk3 != D_801B8CDC->unk4 || D_801B8CDC->unk0 != 0 || D_801B8CDC->unk2 == 0 || D_801B8CDC->unk1 != 0) {
        func_801A5580();
        return 1;
    }
    D_801B8CDC->unk3 = D_801B8CDC->unk4 = 0;
    D_801B8CDC->unk2 = 1;
    return 0;
}

static s32 func_801A56B4(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

static s32 func_801A5748(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A57DC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5814);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5850);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A58A8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5964);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5A34);

void *func_801A5A6C(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_801A5A6C_GTE_FLAGS)) {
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

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5EE4);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A60BC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A613C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A61BC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A61F4);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A62D0);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6394);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A64FC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A657C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A65DC);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6800);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A69F8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6A68);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6D08);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A6F64);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A705C);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A7DB8);

INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A82A8);
