/**
 * @file effect_069_3A4C.c
 * @brief Griever Summon
 */
#include "common.h"
#include "effect/effect_069_3A4C.h"
#include "psxsdk/inline_c.h"

#define FUNC_801A6104_GTE_FLAGS 0x60000

extern s32 D_801AE67C;

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A3A4C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A3FD8);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4188);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4394);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A446C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4534);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4910);

static s32 func_801A4B08(void) {

    D_801AE67C = (D_801AE67C * 128 - D_801AE67C - D_801AE67C - D_801AE67C + 14) & 0x7FFF;
    return D_801AE67C;
}

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4B34);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A4BB4);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A56A4);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5854);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5A2C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5B24);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5CA4);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5E2C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A5EC0);

POLY_F4 *func_801A5F54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A6010);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A60C4);

void *func_801A6104(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_801A6104_GTE_FLAGS)) {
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

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A657C);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A6758);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A67E0);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A6864);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A6E00);

INCLUDE_ASM("asm/ovl/effect_069/nonmatchings/effect_069_3A4C", func_801A7000);
