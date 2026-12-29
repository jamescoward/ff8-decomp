#include "common.h"
#include "effect/effect_316_1FDC.h"
#include "battle/bc_object16.h"
#include "psxsdk/inline_c.h"

static void *func_801A2120(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3);

POLY_F4 *func_801A1FDC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

POLY_F4 *func_801A1FDC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

static POLY_F4 *func_801A2098(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6) {
    s32 last;

    if (arg0 >= arg4) {
        last = arg4 - 1;
        return func_801A1FDC(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg5, arg6);
    }
    return func_801A1FDC(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg6);
}

static void *func_801A2120(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2530);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2694);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2730);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A27DC);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A28C8);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2908);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2BE8);

INCLUDE_ASM("asm/ovl/effect_316/nonmatchings/effect_316_1FDC", func_801A2D80);
