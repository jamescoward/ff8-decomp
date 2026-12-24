#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect_params.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/common.h"
#include "effect/lib/rotz.h"
#include "effect/lib/func_801A520C.h"

#define BATTLE_SPRITE_UV_MAX 0xFF

#define EFFECT_GTE_FLAG_UNK20000 0x20000
#define EFFECT_GTE_FLAG_UNK40000 0x40000

typedef struct {
    /** 0x00 */ BattleSpritePrim unk0;
    /** 0xB4 */ s16 unkB4;
    /** 0xB6 */ u8 padB6[0xB8 - 0xB6];
} func_801A5870_arg0; /* 0xB8 */

typedef struct {
    /** 0x00 */ func_801A5870_arg0 unk0;
    /** 0xB8 */ MATRIX unkB8;
} func_801A5AD8_scratch; /* 0xD8 */

typedef struct {
    /** 0x00 */ func_801A5870_arg0 unk0;
    /** 0xB8 */ MATRIX unkB8;
    /** 0xD8 */ VECTOR unkD8;
} func_801A6204_scratch; /* 0xE8 */

static void *func_801A520C(func_801A5870_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static void *func_801A5870(func_801A5870_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A520C(func_801A5870_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_FT4 *p = arg3;
    POLY_FT4 *next;
    BattleSprite *sprite = arg0->unk0.sprites;
    s32 count = arg0->unk0.spriteCount;
    s32 i;
    s32 flags;
    s32 value; // the angle, then each scale: the match needs one local for all three
    s32 w;
    s32 h;
    s32 uv;
    u32 shade;
    DR_MODE *tp;

    for (i = 0; i < count; i++, sprite++) {
        arg0->unk0.m.m[2][1] = 0;
        arg0->unk0.m.m[2][0] = 0;
        arg0->unk0.m.m[1][2] = 0;
        arg0->unk0.m.m[1][0] = 0;
        arg0->unk0.m.m[0][2] = 0;
        arg0->unk0.m.m[0][1] = 0;
        arg0->unk0.m.m[2][2] = ONE;
        flags = sprite->flags;
        if (flags & BATTLE_SPRITE_TRANSFORMED) {
            value = sprite->angle;
            if (value == 0) {
                arg0->unk0.cos = ONE;
                arg0->unk0.sin = 0;
                arg0->unk0.lastAngle = 0;
            } else if (value != arg0->unk0.lastAngle) {
                arg0->unk0.cos = rcos(value);
                arg0->unk0.sin = rsin(value);
                arg0->unk0.lastAngle = value;
            }
            value = sprite->scaleX;
            arg0->unk0.m.m[0][0] = arg0->unk0.cos * value >> 12;
            arg0->unk0.m.m[1][0] = arg0->unk0.sin * value >> 12;
            value = sprite->scaleY;
            arg0->unk0.m.m[0][1] = -arg0->unk0.sin * value >> 12;
            arg0->unk0.m.m[1][1] = arg0->unk0.cos * value >> 12;
        } else {
            arg0->unk0.m.m[1][1] = ONE;
            arg0->unk0.m.m[0][0] = ONE;
        }
        w = sprite->w;
        h = sprite->h;
        arg0->unk0.corners[2].vx = -(w << 3);
        arg0->unk0.corners[0].vx = -(w << 3);
        arg0->unk0.corners[3].vx = w << 3;
        arg0->unk0.corners[1].vx = w << 3;
        arg0->unk0.corners[1].vy = -(h << 3);
        arg0->unk0.corners[0].vy = -(h << 3);
        arg0->unk0.corners[3].vy = h << 3;
        arg0->unk0.corners[2].vy = h << 3;
        arg0->unk0.m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->unk0.m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->unk0.m.t[2] = 0;
        // The packet is filled in between the GTE steps that multiply mtx by m, one column at a time.
        gte_SetRotMatrix(&arg0->unk0.mtx);
        gte_ldclmv(&arg0->unk0.m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        // The sprite's first two words are laid out like the packet's colour and texture words.
        *(u32 *)&p->r0 = *(u32 *)&sprite->w;
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->unk0.m.m[0][0]);
        gte_ldclmv(&arg0->unk0.m.m[0][1]);
        gte_rtir();
        p->r0 = p->b0 = p->g0;
        shade = p->r0 * arg0->unk0.colour.r;
        p->r0 = shade >> 7;
        gte_stclmv(&arg0->unk0.m.m[0][1]);
        gte_ldclmv(&arg0->unk0.m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        shade = p->g0 * arg0->unk0.colour.g;
        p->g0 = shade >> 7;
        gte_stclmv(&arg0->unk0.m.m[0][2]);
        gte_SetTransMatrix(&arg0->unk0.mtx);
        gte_ldlv0(arg0->unk0.m.t);
        gte_rt();
        p->v1 = sprite->v;
        shade = p->b0 * arg0->unk0.colour.b;
        p->b0 = shade >> 7;
        gte_stlvnl(arg0->unk0.m.t);
        gte_SetRotMatrix(&arg0->unk0.m);
        gte_SetTransMatrix(&arg0->unk0.m);
        gte_ldv3(&arg0->unk0.corners[0], &arg0->unk0.corners[1], &arg0->unk0.corners[2]);
        gte_rtpt();
        uv = sprite->u + w - arg0->unk0.uvInset;
        if (uv > BATTLE_SPRITE_UV_MAX) {
            uv = BATTLE_SPRITE_UV_MAX;
        }
        p->u3 = uv;
        p->u1 = uv;
        // The cast makes the shift unsigned, so only the top four bits of the flags are left.
        p->clut += getClut(0, arg0->unk0.clutRow[(u16)flags >> BATTLE_SPRITE_CLUT_ROW_SHIFT]);
        gte_stflg(&arg0->unk0.gteFlag);
        if (!(arg0->unk0.gteFlag & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->unk0.corners[3]);
            gte_rtps();
            uv = sprite->v + h - arg0->unk0.uvInset;
            if (uv > BATTLE_SPRITE_UV_MAX) {
                uv = BATTLE_SPRITE_UV_MAX;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            if (arg0->unk0.otz >= 0) {
                arg0->unk0.otz += arg0->unkB4;
                if (arg0->unk0.otz < 0) {
                    arg0->unk0.otz = 0;
                }
                addPrim(&arg1[arg2], p);
                p++;
            } else {
                gte_avsz4();
                gte_stotz(&arg0->unk0.otz);
                arg0->unk0.otz += arg0->unkB4;
                if (arg0->unk0.otz < 0) {
                    arg0->unk0.otz = 0;
                }
                arg2 = arg0->unk0.otz >> arg2;
                if (arg0->unk0.flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                    next = p + 1;
                    // This is setDrawTPage written out. The match needs next moved on between the two stores.
                    setlen(next, 1);
                    tp = (DR_MODE *)next;
                    next = (POLY_FT4 *)(tp + 1);
                    tp->code[0] = _get_mode(0, 1, getTPage(0, 1, 0, 0));
                    addPrim(&arg1[arg2], tp);
                    addPrim(&arg1[arg2], p);
                    p = next;
                } else {
                    addPrim(&arg1[arg2], p);
                    p++;
                }
            }
        }
    }
    return p;
}

static void *func_801A5870(func_801A5870_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    BattleSpriteAnim *anim = arg0->unk0.anim;
    u16 *offsets = anim->offsets;
    u8 *frame;

    arg0->unk0.frameCount = anim->frameCount;
    // Frames are byte offsets into the animation, and each starts with its sprite count.
    frame = (u8 *)anim + offsets[arg0->unk0.frame];
    arg0->unk0.sprites = (BattleSprite *)frame;
    arg0->unk0.spriteCount = *(s32 *)frame;
    // Stepping over the count through the field, not through frame, is needed for the match.
    arg0->unk0.sprites = (BattleSprite *)((s32 *)arg0->unk0.sprites + 1);
    arg0->unk0.nextOffset = offsets[arg0->unk0.frame + 1];
    if (arg0->unk0.spriteCount < 0) {
        arg0->unk0.spriteCount &= ~BATTLE_SPRITE_COUNT_FLAG;
        arg0->unk0.flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
    }
    arg0->unk0.corners[3].vz = 0;
    arg0->unk0.corners[2].vz = 0;
    arg0->unk0.corners[1].vz = 0;
    arg0->unk0.corners[0].vz = 0;
    gte_ReadRotMatrix(&arg0->unk0.mtx);
    if (arg0->unk0.flags & BATTLE_SPRITE_FLAG_ROTATE) {
        RotMatrixZ(arg0->unk0.angle - D_800F02A0, &arg0->unk0.mtx);
    } else if (!(arg0->unk0.flags & BATTLE_SPRITE_FLAG_NO_ROLL)) {
        RotMatrixZ(-D_800F02A0, &arg0->unk0.mtx);
    }
    if (arg0->unk0.flags & BATTLE_SPRITE_FLAG_SCALE) {
        arg0->unk0.scale.vz = ONE;
        ScaleMatrixL(&arg0->unk0.mtx, &arg0->unk0.scale);
    }
    if (!(arg0->unk0.flags & BATTLE_SPRITE_FLAG_COLOUR)) {
        // The original sets all four bytes of the colour with one word store.
        *(u32 *)&arg0->unk0.colour = BATTLE_SPRITE_COLOUR_DEFAULT;
    }
    if (!(arg0->unk0.flags & BATTLE_SPRITE_FLAG_KEEP_CLUT0)) {
        arg0->unk0.clutRow[0] = anim->clutRow[0];
    }
    if (!(arg0->unk0.flags & BATTLE_SPRITE_FLAG_KEEP_CLUT1)) {
        arg0->unk0.clutRow[1] = anim->clutRow[1];
    }
    if (!(arg0->unk0.flags & BATTLE_SPRITE_FLAG_KEEP_CLUT2)) {
        arg0->unk0.clutRow[2] = anim->clutRow[2];
    }
    if (!(arg0->unk0.flags & BATTLE_SPRITE_FLAG_KEEP_CLUT3)) {
        arg0->unk0.clutRow[3] = anim->clutRow[3];
    }
    if (arg0->unk0.flags & BATTLE_SPRITE_FLAG_UV_INSET) {
        arg0->unk0.uvInset = 1;
    } else {
        arg0->unk0.uvInset = 0;
    }
    arg0->unk0.cos = ONE;
    arg0->unk0.lastAngle = 0;
    arg0->unk0.sin = 0;
    arg0->unk0.otz = -1;
    return func_801A520C(arg0, arg1, arg2, arg3);
}

void func_801A5AD8(EffectEntity *entity) {
    func_801A5AD8_scratch *work;
    MATRIX *mtx;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    work = func_800B3698(sizeof(func_801A5AD8_scratch));
    mtx = &work->unkB8;
    TransposeMatrix(&D_800F02C8, mtx);
    work->unkB8.t[0] = entity->pos.vx;
    work->unkB8.t[1] = entity->pos.vy;
    work->unkB8.t[2] = entity->pos.vz;
    gte_MulMatrix0(&D_800F02C8, mtx, mtx);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(work->unkB8.t);
    gte_rt();
    gte_stlvnl(work->unkB8.t);
    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    work->unk0.unk0.anim = entity->unk04C;
    work->unk0.unk0.frame = entity->unk050;
    work->unk0.unk0.flags = 0;
    work->unk0.unkB4 = entity->unk056;
#if EFFECT_SPRITE_D_800FA5F0
    D_800FA5F0 = (s32)func_801A5870(&work->unk0, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
#else
    g_effectPrimCursor = func_801A5870(&work->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
#endif
    func_800B36B8(sizeof(func_801A5AD8_scratch));
}

void func_801A5D24(EffectEntity *entity) {
    func_801A5AD8_scratch *work;
    MATRIX *mtx;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    work = func_800B3698(sizeof(func_801A5AD8_scratch));
    mtx = &work->unkB8;
    TransposeMatrix(&D_800F02C8, mtx);
    effectMatrixRotZ(mtx, entity->unk040.vz);
    work->unkB8.t[0] = entity->pos.vx;
    work->unkB8.t[1] = entity->pos.vy;
    work->unkB8.t[2] = entity->pos.vz;
    gte_MulMatrix0(&D_800F02C8, mtx, mtx);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(work->unkB8.t);
    gte_rt();
    gte_stlvnl(work->unkB8.t);
    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    work->unk0.unk0.anim = entity->unk04C;
    work->unk0.unk0.frame = entity->unk050;
    work->unk0.unk0.flags = 0;
    work->unk0.unkB4 = entity->unk056;
#if EFFECT_SPRITE_D_800FA5F0
    D_800FA5F0 = (s32)func_801A5870(&work->unk0, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
#else
    g_effectPrimCursor = func_801A5870(&work->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
#endif
    func_800B36B8(sizeof(func_801A5AD8_scratch));
}

void func_801A5F7C(EffectEntity *entity, s16 arg1) {
    func_801A6204_scratch *work;
    func_801A6204_scratch *draw;
    MATRIX *mtx;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    work = func_800B3698(sizeof(func_801A6204_scratch));
    mtx = &work->unkB8;
    TransposeMatrix(&D_800F02C8, mtx);
    draw = work;
    if (arg1 != ONE) {
        work->unkD8.vx = work->unkD8.vy = work->unkD8.vz = arg1;
        ScaleMatrix(mtx, &work->unkD8);
        // Clearing work here and at the end does nothing, but the compiled code only matches the original with both.
        work = NULL;
    }
    draw->unkB8.t[0] = entity->pos.vx;
    draw->unkB8.t[1] = entity->pos.vy;
    draw->unkB8.t[2] = entity->pos.vz;
    // This is gte_MulMatrix0 written out. The match needs mtx for the first column and draw for the other two.
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldclmv(mtx);
    gte_rtir();
    gte_stclmv(mtx);
    gte_ldclmv(&draw->unkB8.m[0][1]);
    gte_rtir();
    gte_stclmv(&draw->unkB8.m[0][1]);
    gte_ldclmv(&draw->unkB8.m[0][2]);
    gte_rtir();
    gte_stclmv(&draw->unkB8.m[0][2]);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(draw->unkB8.t);
    gte_rt();
    gte_stlvnl(draw->unkB8.t);
    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    draw->unk0.unk0.anim = entity->unk04C;
    draw->unk0.unk0.frame = entity->unk050;
    draw->unk0.unk0.flags = 0;
    draw->unk0.unkB4 = entity->unk056;
#if EFFECT_SPRITE_D_800FA5F0
    D_800FA5F0 = (s32)func_801A5870(&draw->unk0, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
#else
    g_effectPrimCursor = func_801A5870(&draw->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
#endif
    func_800B36B8(sizeof(func_801A6204_scratch));
    work = NULL;
}

void func_801A6204(EffectEntity *entity, s16 arg1) {
    func_801A6204_scratch *work;
    func_801A6204_scratch *draw;
    MATRIX *mtx;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    work = func_800B3698(sizeof(func_801A6204_scratch));
    mtx = &work->unkB8;
    effectMatrixIdentity(mtx);
    draw = work;
    if (arg1 != ONE) {
        work->unkD8.vx = work->unkD8.vy = work->unkD8.vz = arg1;
        ScaleMatrix(mtx, &work->unkD8);
        // Clearing work here and at the end does nothing, but the compiled code only matches the original with both.
        work = NULL;
    }
    draw->unkB8.t[0] = entity->pos.vx;
    draw->unkB8.t[1] = entity->pos.vy;
    draw->unkB8.t[2] = entity->pos.vz;
    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    draw->unk0.unk0.anim = entity->unk04C;
    draw->unk0.unk0.frame = entity->unk050;
    draw->unk0.unk0.flags = 0;
    draw->unk0.unkB4 = entity->unk056;
#if EFFECT_SPRITE_D_800FA5F0
    D_800FA5F0 = (s32)func_801A5870(&draw->unk0, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
#else
    g_effectPrimCursor = func_801A5870(&draw->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
#endif
    func_800B36B8(sizeof(func_801A6204_scratch));
    work = NULL;
}
