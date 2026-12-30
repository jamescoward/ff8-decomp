/**
 * @file effect_022.c
 * @brief Bio
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object8.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/lib/scatter.h"
#include "effect/lib/rotz.h"
#include "effect/lib/step.h"
#include "effect/lib/tint.h"
#include "effect/effect_022_0D00.h"
#include "effect/effect_022_4C7C.h"
#include "effect/effect_022.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

void func_801A7578(EffectEntity *arg0);

void func_801A72F8(EffectEntity *arg0);

void func_801A7224(EffectEntity *arg0);

static void func_801A71DC(EffectEntity *entity);

void func_801A7148(EffectEntity *arg0);

void func_801A84AC(EffectEntity *entity);

void func_801A8384(EffectEntity *entity);

void func_801A8094(EffectEntity *entity);

void func_801A7F54(EffectEntity *arg0);

void func_801A7EAC(EffectEntity *entity);

void func_801A7D6C(EffectEntity *arg0);

void func_801A7CC4(EffectEntity *entity);

void func_801A79A0(EffectEntity *arg0);

void func_801A7964(EffectEntity *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x4];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ SVECTOR unk08[1];
} func_801A5820_unk4C;

// Here the bytes EffectEntity holds as an SVECTOR at 0x30 and a sprite animation at 0x4C are read as a VECTOR and a pointer to a list of SVECTORs.
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x30 - 0x24];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ u8 pad40[0x44 - 0x40];
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ func_801A5820_unk4C *unk4C;
} func_801A5820_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x8];
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ MATRIX unk10;
} func_801A5820_scratch;

// EffectEntity holds an SVECTOR at 0x30, but this function passes it to ScaleMatrix as a VECTOR.
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR pos;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ u8 pad48[0x4C - 0x48];
    /** 0x4C */ BattleSpriteAnim *unk4C;
    /** 0x50 */ s16 unk50;
} func_801A5724_arg0;

void func_801A5A40(EffectEntity *arg0);
void func_801A5B2C(EffectEntity *arg0);
static void func_801A5C14(EffectEntity *arg0);
static void func_801A5DB8(EffectEntity *arg0);
static void func_801A5DF4(EffectEntity *arg0);
static void func_801A5E4C(EffectEntity *arg0);
static void func_801A6234(EffectEntity *arg0);
static void func_801A66D4(EffectEntity *arg0);
static void func_801A67E8(EffectEntity *arg0);
static void func_801A6934(EffectEntity *arg0);
static void func_801A6A7C(EffectEntity *arg0);
static void func_801A6AB8(EffectEntity *arg0);
static void func_801A8554(EffectEntity *arg0);
static void func_801A86BC(EffectEntity *arg0);
void func_801A88F0(EffectEntity *arg0);
void func_801A896C(EffectEntity *arg0);
static void func_801A8AC4(EffectEntity *arg0);
static void func_801A6F18(EffectEntity *arg0);
static void func_801A7098(EffectEntity *arg0);
static void func_801A74CC(EffectEntity *arg0);
static void func_801A764C(EffectEntity *arg0);
static void func_801A76FC(EffectEntity *arg0);
static void func_801A776C(EffectEntity *arg0);
static void func_801A77C8(EffectEntity *arg0);
static void func_801A7870(EffectEntity *arg0);
static s32 func_801A7878(EffectEntity *arg0);
static void func_801A7DA8(EffectEntity *arg0);
static void func_801A7F90(EffectEntity *arg0);
static void func_801A82A8(EffectEntity *arg0);
static s32 func_801A82B0(EffectEntity *arg0);
static void func_801A8750(EffectEntity *arg0);
static void func_801A87B8(EffectEntity *arg0);
static void func_801A8820(EffectEntity *arg0);
static void func_801A8888(EffectEntity *arg0);
static void func_801A8A50(EffectEntity *arg0);
static void func_801A8CEC(EffectEntity *arg0);

void func_801A568C(EffectEntity *arg0, s16 arg1) {
    s16 count;
    BattleSpritePrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    func_800C96E4(&arg0->pos, arg1, arg0->unk054);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk04C;
    count = arg0->unk050;
    prim->flags = 0;
    prim->frame = count;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

void func_801A5724(EffectEntity *arg0) {
    func_801A5724_arg0 *entity = (func_801A5724_arg0 *)arg0;
    MATRIX mtx;
    BattleSpritePrim *prim;

    if (entity->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, entity->unk40.vy);
    effectMatrixRotZ(&mtx, entity->unk40.vz);
    effectMatrixRotX(&mtx, entity->unk40.vx);
    ScaleMatrix(&mtx, &entity->unk30);
    mtx.t[0] = entity->pos.vx;
    mtx.t[1] = entity->pos.vy;
    mtx.t[2] = entity->pos.vz;
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = entity->unk4C;
    prim->frame = entity->unk50;
    prim->flags = 0;
    g_effectPrimCursor = func_800C9E10(prim, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(BattleSpritePrim));
}

void func_801A5820(EffectEntity *arg0, s16 arg1) {
    func_801A5820_arg0 *entity;
    func_801A5820_scratch *s;
    func_801A722C_arg0 *child;
    SVECTOR unused; // the original's stack frame has room for it
    SVECTOR *v;
    MATRIX *m;
    func_801A5820_unk4C *data;
    s32 count;
    s32 i;

    entity = (func_801A5820_arg0 *)arg0;
    s = func_800B3698(sizeof(func_801A5820_scratch));
    s->unk08 = entity->unk1C;
    m = &s->unk10;
    RotMatrix(&entity->unk44, m);
    m->t[0] = s->unk08.vx;
    m->t[1] = s->unk08.vy;
    m->t[2] = s->unk08.vz;
    ScaleMatrix(m, &entity->unk30);
    SetRotMatrix(m);
    SetTransMatrix(m);
    data = entity->unk4C;
    // The match needs these split and interleaved; count = data->unk04 / 8 - 1 does not match.
    v = data->unk08;
    count = data->unk04;
    v += arg1 * 2;
    count /= 8;
    count--;
    for (i = 0; i < count; i++) {
        // The match needs the owner passed through the view pointer, not arg0.
        child = effectSpawnTask(&D_801EC688, func_801A6D04, sizeof(func_801A722C_arg0), (EffectEntity *)entity);
        gte_ldv0(v);
        gte_rt();
        gte_stsv(&child->unk01C);
        child->unk058 = child->unk01C - s->unk08.vx;
        child->unk05A = child->unk01E - s->unk08.vy;
        child->unk05C = child->unk020 - s->unk08.vz;
        child->unk058 /= 8;
        child->unk05A /= 8;
        child->unk05C /= 8;
        child->unk060 = -child->unk058 / 16;
        child->unk062 = -child->unk05A / 16;
        child->unk064 = -child->unk05C / 16;
        v += 8;
    }
    func_800B36B8(sizeof(func_801A5820_scratch));
}

void func_801A5A40(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent = arg0->unk014;

    arg0->unk01C = parent->unk078;
    arg0->unk044.vy = parent->unk082;
    arg0->unk06C = &D_801AD3C4;
    arg0->unk04C = &D_801AE264;
    arg0->unk084 = 0x400;
    arg0->unk070 = &D_801B328C;
    arg0->unk050 = 0;
    arg0->unk030.vx = arg0->unk030.vy = arg0->unk030.vz = parent->unk086;
    func_801A5528(arg0->unk06C, arg0->unk070, arg0->unk04C, arg0->unk084);
    if (parent->unk088 == 1) {
        func_801A4F6C(arg0);
    } else {
        func_801A4C7C(arg0);
    }
    arg0->unk029++;
}

void func_801A5B2C(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent = arg0->unk014;

    arg0->unk084 += 0x400;
    if (arg0->unk084 >= ONE) {
        arg0->unk074 = 4;
        arg0->unk04C = &D_801B412C;
        arg0->unk076 = 0;
        arg0->unk06C = D_801BA9DC[arg0->unk074];
        arg0->unk070 = D_801BA9DC[arg0->unk076];
        arg0->unk084 = 0;
        arg0->unk029++;
    }
    func_801A5528(arg0->unk06C, arg0->unk070, arg0->unk04C, arg0->unk084);
    // The match needs the task passed through entity, not arg0.
    if (parent->unk088 == 1) {
        func_801A4F6C((func_801A66D4_arg0 *)entity);
    } else {
        func_801A4C7C((func_801A66D4_arg0 *)entity);
    }
}

static void func_801A5C14(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent = arg0->unk014;
    EffectTintScript *tint;

    arg0->unk084 += 0x400;
    if (arg0->unk084 >= ONE) {
        arg0->unk074 = arg0->unk076;
        arg0->unk076 += rand() % 3 + 1;
        while (arg0->unk076 >= 4) {
            arg0->unk076 -= 4;
        }
        arg0->unk06C = D_801BA9DC[arg0->unk074];
        arg0->unk070 = D_801BA9DC[arg0->unk076];
        arg0->unk084 = 0;
        arg0->unk08A++;
    }
    func_801A5528(arg0->unk06C, arg0->unk070, arg0->unk04C, arg0->unk084);
    if (parent->unk088 == 1) {
        func_801A4F6C(arg0);
    } else {
        func_801A4C7C(arg0);
    }
    if (arg0->unk08A >= 5) {
        // The match needs the task passed through the view pointer, not entity.
        func_801A5820((EffectEntity *)arg0, 0);
        parent->unk080 = 1;
        tint = effectSpawnTask(&D_801ED308, effectTintPlay, sizeof(EffectTintScript), (EffectEntity *)arg0);
        tint->steps = D_801E3D38;
        arg0->unk029++;
    }
}

static void func_801A5DB8(EffectEntity *arg0) {
    func_801A5820(arg0, 1);
    arg0->pc++;
}

static void func_801A5DF4(EffectEntity *arg0) {
    func_801A5820(arg0, 2);
    arg0->pc++;
}

static void func_801A5E30(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

static void func_801A5E4C(EffectEntity *arg0) {
}

s32 func_801A5E54(EffectEntity *entity) {
    EffectHandler handlers[7] = {
        func_801A5A40, func_801A5B2C, func_801A5C14, func_801A5DB8,
        func_801A5DF4, func_801A5E30, func_801A5E4C
    };
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent;

    handlers[arg0->unk029](entity);
    parent = arg0->unk014;
    arg0->unk064.vx += (rand() & 0x7F) + 0x80;
    arg0->unk064.vy += (rand() & 0x3F) + 0x40;
    arg0->unk064.vz += (rand() & 0x3F) + 0x10;
    arg0->unk064.vx &= 0x7FF;
    arg0->unk064.vy &= 0x7FF;
    arg0->unk064.vz &= 0x7FF;
    arg0->unk030.vx = arg0->unk030.vy = arg0->unk030.vz = parent->unk086;
    arg0->unk030.vx += parent->unk086 / 4 * rsin(arg0->unk064.vx) / 4096;
    arg0->unk030.vy += parent->unk086 / 4 * rsin(arg0->unk064.vy) / 4096;
    arg0->unk030.vz += parent->unk086 / 4 * rsin(arg0->unk064.vz) / 4096;
    arg0->unk044.vx += (rand() & 0x1F) + 0x20;
    arg0->unk044.vy += (rand() & 0x1F) + 0x20;
    arg0->unk044.vx &= 0xFFF;
    arg0->unk044.vy &= 0xFFF;
    arg0->unk024++;
    if (arg0->unk026 & EFFECT_FLAG_STOP) {
        if (arg0->unk028 != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A60B8(func_801A66D4_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR turned;
    MATRIX mtx;
    func_801A8ACC_arg0 *parent = arg0->unk014;

    pos = arg0->unk05C;
    pos.vx += (arg0->unk054.vx - arg0->unk05C.vx) * arg0->unk092 / 4096;
    pos.vy += (arg0->unk054.vy - arg0->unk05C.vy) * arg0->unk092 / 4096;
    pos.vz += (arg0->unk054.vz - arg0->unk05C.vz) * arg0->unk092 / 4096;
    effectMatrixIdentity(&mtx);
    effectMatrixRotY(&mtx, arg0->unk078);
    ApplyMatrixSV(&mtx, &pos, &turned);
    arg0->unk01C = parent->unk078;
    arg0->unk01C.vx += turned.vx;
    arg0->unk01C.vy += turned.vy;
    arg0->unk01C.vz += turned.vz;
}

static void func_801A6234(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent = arg0->unk014;

    arg0->unk030.vx = arg0->unk030.vy = arg0->unk030.vz = parent->unk086 / 2;
    switch (arg0->unk08C) {
    case 0:
        arg0->unk054.vx = -(parent->unk086 * 4240) / 40960;
        arg0->unk054.vy = parent->unk086 * 2720 / 40960;
        arg0->unk054.vz = -(parent->unk086 * 1200) / 40960;
        arg0->unk044.vy = 0x800;
        break;
    case 1:
        arg0->unk054.vx = -(parent->unk086 * 240) / 40960;
        arg0->unk054.vy = parent->unk086 * 4400 / 40960;
        arg0->unk054.vz = -(parent->unk086 * 80) / 40960;
        arg0->unk044.vy = 0x800;
        break;
    case 2:
        arg0->unk054.vx = parent->unk086 * 1760 / 40960;
        arg0->unk054.vy = -(parent->unk086 * 5200) / 40960;
        arg0->unk054.vz = parent->unk086 * 80 / 40960;
        arg0->unk044.vy = 0xA00;
        break;
    case 3:
        arg0->unk054.vx = -(parent->unk086 * 400) / 40960;
        arg0->unk054.vy = parent->unk086 * 80 / 40960;
        arg0->unk054.vz = -(parent->unk086 * 5200) / 40960;
        arg0->unk044.vy = 0x100;
        break;
    case 4:
        arg0->unk054.vx = -(parent->unk086 * 1760) / 40960;
        arg0->unk054.vy = -(parent->unk086 * 160) / 40960;
        arg0->unk054.vz = parent->unk086 * 4400 / 40960;
        arg0->unk044.vy = 0xC00;
        break;
    case 5:
        arg0->unk054.vx = parent->unk086 * 5200 / 40960;
        arg0->unk054.vy = parent->unk086 * 1440 / 40960;
        arg0->unk054.vz = parent->unk086 * 640 / 40960;
        arg0->unk044.vy = 0xC00;
        break;
    }
    arg0->unk05C.vx = arg0->unk054.vx * 2;
    arg0->unk05C.vy = -(parent->unk086 * 640) / 8192 - parent->unk078.vy;
    arg0->unk05C.vz = arg0->unk054.vz * 2;
    arg0->unk078 = parent->unk082;
    arg0->unk076 = 1;
    arg0->unk074 = 0;
    arg0->unk04C = &D_801AA6C0;
    arg0->unk06C = D_801AD3A8[arg0->unk074];
    arg0->unk070 = D_801AD3A8[arg0->unk076];
    arg0->unk050 = 0;
    arg0->unk029++;
}

static void func_801A66D4(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent;

    arg0->unk084 += 0x800;
    if (arg0->unk084 > 0x1000) {
        arg0->unk084 -= 0x1000;
        arg0->unk074++;
        arg0->unk076++;
        if (arg0->unk074 >= 4) {
            parent = arg0->unk014;
            arg0->unk04C = &D_801AC818;
            arg0->unk074 = 5;
            arg0->unk076 = 6;
            arg0->unk090 = 30 - parent->unk024;
            arg0->unk082 = (arg0->unk078 - parent->unk082) & 0xFFF;
            arg0->unk096 = arg0->unk030.vx - parent->unk086;
            if (arg0->unk082 >= 0x800) {
                arg0->unk082 -= 0x1000;
            }
            arg0->unk094 = 1;
            arg0->unk029++;
        }
        arg0->unk06C = D_801AD3A8[arg0->unk074];
        arg0->unk070 = D_801AD3A8[arg0->unk076];
    }
}

static void func_801A67E8(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent = arg0->unk014;

    arg0->unk078 = parent->unk082 + arg0->unk082 * (arg0->unk090 - arg0->unk08E) / arg0->unk090;
    arg0->unk030.vx = arg0->unk030.vy = arg0->unk030.vz =
        parent->unk086 + arg0->unk096 * (arg0->unk090 - arg0->unk08E) / arg0->unk090;
    arg0->unk08E++;
    arg0->unk092 = (arg0->unk08E << 12) / arg0->unk090;
    arg0->unk084 += 0x400;
    if (arg0->unk084 >= ONE) {
        arg0->unk084 = ONE;
        arg0->unk029++;
    }
}

static void func_801A6934(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent = arg0->unk014;

    arg0->unk078 = parent->unk082 + arg0->unk082 * (arg0->unk090 - arg0->unk08E) / arg0->unk090;
    arg0->unk030.vx = arg0->unk030.vy = arg0->unk030.vz =
        parent->unk086 + arg0->unk096 * (arg0->unk090 - arg0->unk08E) / arg0->unk090;
    arg0->unk08E++;
    arg0->unk092 = (arg0->unk08E << 12) / arg0->unk090;
    if (arg0->unk08E >= arg0->unk090) {
        arg0->unk026 |= EFFECT_FLAG_STOP;
        arg0->unk029++;
    }
}

static void func_801A6A7C(EffectEntity *entity) {
    func_801A66D4_arg0 *arg0 = (func_801A66D4_arg0 *)entity;
    func_801A8ACC_arg0 *parent;

    parent = arg0->unk014;
    if (parent->unk024 >= 30) {
        arg0->unk026 |= EFFECT_FLAG_STOP;
        arg0->unk029++;
    }
}

static void func_801A6AB8(EffectEntity *arg0) {
}

s32 func_801A6AC0(func_801A66D4_arg0 *arg0) {
    EffectHandler handlers[6] = {
        func_801A6234, func_801A66D4, func_801A67E8, func_801A6934,
        func_801A6A7C, func_801A6AB8
    };

    handlers[arg0->unk029]((EffectEntity *)arg0);
    func_801A60B8(arg0);
    func_801A5528(arg0->unk06C, arg0->unk070, arg0->unk04C, arg0->unk084);
    if (arg0->unk094 == 0) {
        func_801A4C7C(arg0);
    } else {
        func_801A4F6C(arg0);
    }
    arg0->unk024++;
    if (arg0->unk026 & EFFECT_FLAG_STOP) {
        if (arg0->unk028 != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)arg0);
        return 2;
    }
    return 0;
}

void func_801A6BC0(EffectEntity *arg0) {
    // EffectHandler fixes the parameter type, but 0x30 holds a VECTOR here where EffectEntity has two SVECTORs.
    func_801A722C_arg0 *view = (func_801A722C_arg0 *)arg0;
    EffectModel *model = arg0->unk014;

    view->unk030.vx = view->unk030.vy = view->unk030.vz = model->unk086 * ((rand() & 7) + 1) / 8;
    arg0->unk04C = &D_801AA0D4;
    arg0->unk052 = 12;
    arg0->pc++;
}

void func_801A6C48(EffectEntity *arg0) {
    // EffectHandler fixes the parameter type, but 0x60 holds three s16 here where EffectEntity has bytes.
    func_801A722C_arg0 *view = (func_801A722C_arg0 *)arg0;

    arg0->unk058 += view->unk060;
    arg0->unk05A += view->unk062;
    arg0->unk05C += view->unk064;
    arg0->unk05A -= 6;
    arg0->pos.vx += arg0->unk058;
    arg0->pos.vy += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    if (effectStepCounter(arg0)) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A6CFC(EffectEntity *arg0) {
}

s32 func_801A6D04(EffectEntity *arg0) {
    EffectHandler handlers[3] = { func_801A6BC0, func_801A6C48, func_801A6CFC };

    handlers[arg0->pc](arg0);
    if (arg0->pos.vy > 0) {
        arg0->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
    }
    func_801A568C(arg0, arg0->unk030.vx);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A6DD0(EffectEntity *arg0) {
    if (arg0->unk068 == 0) {
        arg0->unk04C = &D_801A9950;
    } else {
        arg0->unk04C = &D_801A9AFC;
    }
    arg0->unk052 = 15;
    arg0->unk05A = -0x40;
    arg0->unk06A = rand() & 0xFFF;
    arg0->unk06C = (rand() & 0x80) + 0x1C0;
    arg0->pc++;
}

void func_801A6E50(EffectEntity *arg0) {
    u16 angle;

    angle = (arg0->unk06A + arg0->unk06C) & 0xFFF;
    arg0->unk06A = angle;
    arg0->unk058 = rsin(angle) / 128;
    arg0->unk05C = rcos(arg0->unk06A) / 128;
    arg0->pos.vx += arg0->unk058;
    arg0->pos.vy += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    if (effectStepCounter(arg0) != 0) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

static void func_801A6F18(EffectEntity *arg0) {
}

s32 func_801A6F20(EffectEntity *arg0) {
    EffectHandler handlers[3] = { func_801A6DD0, func_801A6E50, func_801A6F18 };

    handlers[arg0->pc](arg0);
    func_801A568C(arg0, arg0->unk030.vx);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A6FCC(EffectEntity *arg0) {
    arg0->unk040.vx = 0x400;
    if (arg0->unk068 == 0) {
        arg0->unk04C = &D_801A9CA8;
    } else {
        arg0->unk04C = &D_801A9E1C;
    }
    arg0->unk052 = 12;
    arg0->pc++;
}

void func_801A700C(EffectEntity *arg0) {
    func_801A722C_arg0 *child;
    // 0x30 holds a VECTOR here where EffectEntity has two SVECTORs.
    func_801A722C_arg0 *view = (func_801A722C_arg0 *)arg0;

    if (effectStepCounter(arg0) != 0) {
        child = effectSpawnTask(&D_801EC688, func_801A6F20, 0x70, arg0);
        child->unk068 = view->unk068;
        child->unk030 = view->unk030;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

static void func_801A7098(EffectEntity *arg0) {
}

s32 func_801A70A0(EffectEntity *arg0) {
    EffectHandler handlers[3] = { func_801A6FCC, func_801A700C, func_801A7098 };

    handlers[arg0->pc](arg0);
    func_801A5724(arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A7148(EffectEntity *arg0) {
    EffectModel *model = arg0->unk014;

    arg0->pos = model->unk078;
    effectScatter(arg0, model->unk086 * 0x300 / 4096);
    arg0->unk04C = &D_801AA234;
    arg0->unk052 = 15;
    arg0->pc++;
}

static void func_801A71DC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7224(EffectEntity *arg0) {
}

s32 func_801A722C(EffectEntity *arg0) {
    EffectHandler handlers[3] = { func_801A7148, func_801A71DC, func_801A7224 };

    handlers[arg0->pc](arg0);
    if (arg0->pos.vy > 0) {
        arg0->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
    }
    func_801A568C(arg0, arg0->unk030.vx);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A72F8(EffectEntity *arg0) {
    EffectModel *model = arg0->unk014;
    s32 steps;

    arg0->pos = model->unk078;
    func_801A0D00(arg0, model->unk086 * 0x500 / 4096);
    arg0->unk04C = &D_801A9F90;
    steps = (rand() & 7) + 12;
    arg0->unk058 = (arg0->pos.vx - model->unk078.vx) / steps;
    arg0->unk05A = (arg0->pos.vy - model->unk078.vy) / steps;
    arg0->unk05C = (arg0->pos.vz - model->unk078.vz) / steps;
    ((SVECTOR *)arg0->unk060)->vx = -arg0->unk058 / 12;
    ((SVECTOR *)arg0->unk060)->vy = -arg0->unk05A / 12;
    ((SVECTOR *)arg0->unk060)->vz = -arg0->unk05C / 12;
    arg0->unk052 = 11;
    arg0->pc++;
}

static void func_801A74CC(EffectEntity *arg0) {
    // 0x60..0x65 holds an SVECTOR on this path, overlaying unk060 and unk063.
    arg0->unk058 += ((SVECTOR *)arg0->unk060)->vx;
    arg0->unk05A += ((SVECTOR *)arg0->unk060)->vy;
    arg0->unk05C += ((SVECTOR *)arg0->unk060)->vz;
    arg0->pos.vx += arg0->unk058;
    arg0->pos.vy += arg0->unk05A;
    arg0->pos.vz += arg0->unk05C;
    if (effectStepCounter(arg0)) {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A7578(EffectEntity *arg0) {
}

s32 func_801A7580(EffectEntity *arg0) {
    EffectHandler handlers[3] = { func_801A72F8, func_801A74CC, func_801A7578 };

    handlers[arg0->pc](arg0);
    if (arg0->pos.vy > 0) {
        arg0->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
    }
    func_801A568C(arg0, arg0->unk030.vx);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

static void func_801A764C(EffectEntity *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk02D];

    func_801A1508(&D_801F3118, &D_801F3108, &D_801ED318, &D_801ED348, slot, arg0->unk02D);
    arg0->flags |= EFFECT_FLAG_UNK08;
    slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    arg0->pc++;
}

static void func_801A76FC(EffectEntity *arg0) {
    D_801F3118.unk0F2 += 64;
    if (D_801F3118.unk0F2 > 768) {
        D_801F3118.unk0F2 = 768;
    }
    D_801F3118.unk0CE += 512;
    if (D_801F3118.unk0CE >= 0x1000) {
        D_801F3118.unk0CE = 0x1000;
        arg0->pc++;
    }
}

static void func_801A776C(EffectEntity *arg0) {
    D_801F3118.unk0F2 += 64;
    if (D_801F3118.unk0F2 > 768) {
        D_801F3118.unk0F2 = 768;
    }
    if (arg0->unk024 >= 26) {
        arg0->pc++;
    }
}

static void func_801A77C8(EffectEntity *arg0) {
    BattleEffectSlot *slot;
    EffectModel *model;

    D_801F3118.unk0F2 -= 64;
    if (D_801F3118.unk0F2 < 0) {
        D_801F3118.unk0F2 = 0;
    }
    D_801F3118.unk0CE -= 256;
    if (D_801F3118.unk0CE <= 0) {
        arg0->flags &= ~EFFECT_FLAG_UNK08;
        slot = &D_800EF2D0[arg0->unk02D];
        model = arg0->unk010;
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        model->unk063 = 0;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

static void func_801A7870(EffectEntity *arg0) {
}

static s32 func_801A7878(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A764C, func_801A76FC, func_801A776C, func_801A77C8,
        func_801A7870
    };
    EffectRender *render = &D_801F3118;

    handlers[arg0->pc](arg0);
    render->unk0CC = (render->unk0CC + 160) & 0xFFF;
    if (arg0->flags & EFFECT_FLAG_UNK08) {
        func_801A1E00(render);
    }
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A7964(EffectEntity *arg0) {
    EffectModel *model = arg0->unk014;

    arg0->pos = model->unk078;
    arg0->pc++;
}

void func_801A79A0(EffectEntity *arg0) {
    func_801A722C_arg0 *child;
    EffectModel *model;
    s32 count;
    s32 i;
    s32 angle;
    s16 radius;

    if (arg0->unk024 < 21) {
        count = D_801E3D48[arg0->unk024];
        model = arg0->unk014;
        for (i = 0; i < count; i++) {
            angle = rand() & 0xFFF;
            radius = ((rand() % 384 + 0x380) * model->unk086) / 4096;
            child = effectSpawnTask(&D_801EC688, func_801A70A0, 112, arg0);
            child->unk068 = rand() & 0x1;
            child->unk01C += rsin(angle) * radius / 4096;
            child->unk020 += rcos(angle) * radius / 4096;
            child->unk01E = 0;
            child->unk030.vx = child->unk030.vy = child->unk030.vz = model->unk086;
        }
        count = D_801E3D68[arg0->unk024];
        for (i = 0; i < count; i++) {
            angle = rand() & 0xFFF;
            radius = ((rand() % 384 + 0x380) * model->unk086) / 4096;
            child = effectSpawnTask(&D_801EC688, func_801A6F20, 112, arg0);
            child->unk068 = rand() & 0x1;
            child->unk01C += rsin(angle) * radius / 4096;
            child->unk020 += rcos(angle) * radius / 4096;
            radius = effectModelBottom(arg0);
            child->unk01E = radius * (rand() & 0xFFF) / 4096;
            child->unk030.vx = child->unk030.vy = child->unk030.vz = model->unk086 - model->unk086 * (rand() & 0x7FF) / 4096;
        }
    } else {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A7CC4(EffectEntity *entity) {
}

static s32 func_801A7CCC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7964, func_801A79A0, func_801A7CC4 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A7D6C(EffectEntity *arg0) {
    EffectModel *model = arg0->unk014;

    arg0->pos = model->unk078;
    arg0->pc++;
}

static void func_801A7DA8(EffectEntity *arg0) {
    func_801A722C_arg0 *child;
    EffectModel *model;
    s32 count;
    s32 i;

    if (arg0->unk024 < 25) {
        count = D_801E3D88[arg0->unk024];
        model = arg0->unk014;
        for (i = 0; i < count; i++) {
            child = effectSpawnTask(&D_801EC688, func_801A722C, 112, arg0);
            if (rand() & 0x1) {
                child->unk030.vx = child->unk030.vy = child->unk030.vz = model->unk086;
            } else {
                child->unk030.vx = child->unk030.vy = child->unk030.vz = model->unk086 / 2;
            }
        }
    } else {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A7EAC(EffectEntity *entity) {
}

static s32 func_801A7EB4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7D6C, func_801A7DA8, func_801A7EAC };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A7F54(EffectEntity *arg0) {
    EffectModel *model = arg0->unk014;

    arg0->pos = model->unk078;
    arg0->pc++;
}

static void func_801A7F90(EffectEntity *arg0) {
    func_801A722C_arg0 *child;
    EffectModel *model;
    s32 count;
    s32 i;

    if (arg0->unk024 < 21) {
        count = D_801E3DA8[arg0->unk024];
        model = arg0->unk014;
        for (i = 0; i < count; i++) {
            child = effectSpawnTask(&D_801EC688, func_801A7580, 112, arg0);
            if (rand() & 0x1) {
                child->unk030.vx = child->unk030.vy = child->unk030.vz = model->unk086;
            } else {
                child->unk030.vx = child->unk030.vy = child->unk030.vz = model->unk086 / 2;
            }
        }
    } else {
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A8094(EffectEntity *entity) {
}

static s32 func_801A809C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7F54, func_801A7F90, func_801A8094 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A813C(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx = 0;
    for (i = 0; i < 4; i++) {
        tint->level = 0;
        tint->b = 0;
        tint->g = 0;
        tint->r = 0;
        tint++;
    }
    entity->pc++;
}

void func_801A8184(EffectEntity *entity) {
    BattleTint *tint = D_800EF738;
    s32 i;

    entity->pos.vx += 0x80;
    if (entity->pos.vx >= 0x400) {
        entity->pos.vx = 0x400;
        entity->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = entity->pos.vx;
        tint++;
    }
}

void func_801A81E0(EffectEntity *arg0) {
    if (arg0->unk014->unk080 != 0) {
        arg0->pos.vy = 0;
        arg0->pc++;
    }
}

void func_801A8210(EffectEntity *arg0) {
    arg0->pos.vy++;
    if (arg0->pos.vy >= 4) {
        arg0->pc++;
    }
}

void func_801A824C(EffectEntity *arg0) {
    // The match needs a pointer walk here: neither D_800EF738[i] nor tint[i] compiles to the same code.
    BattleTint *tint = D_800EF738;
    s32 i;

    arg0->pos.vx -= 0x80;
    if (arg0->pos.vx <= 0) {
        arg0->pos.vx = 0;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
    for (i = 0; i < 4; i++) {
        tint->level = arg0->pos.vx;
        tint++;
    }
}

static void func_801A82A8(EffectEntity *arg0) {
}

static s32 func_801A82B0(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A813C, func_801A8184, func_801A81E0, func_801A8210,
        func_801A824C, func_801A82A8
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A8368(EffectEntity *entity) {
    entity->unk030.vy = 0;
    entity->unk030.vz = 1;
    entity->pc++;
}

void func_801A8384(EffectEntity *entity) {
    EffectModel *model = entity->unk014;

    entity->unk030.pad += 0x800;
    if (entity->unk030.pad >= ONE) {
        entity->unk030.pad = 0;
        entity->unk030.vy = entity->unk030.vz;
        entity->unk030.vz += (rand() & 1) + 1;
        while (entity->unk030.vz >= 3) {
            entity->unk030.vz -= 3;
        }
    }
    func_801A0DD0(D_801A9944[entity->unk030.vy], D_801A9944[entity->unk030.vz], &D_801A90C4, entity->unk030.pad, 128);
    func_800BB084(&D_801A90C4);
    if (model->unk080 != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A84AC(EffectEntity *entity) {
}

static s32 func_801A84B4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8368, func_801A8384, func_801A84AC };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A8554(EffectEntity *entity) {
    func_801A8ACC_arg0 *arg0 = (func_801A8ACC_arg0 *)entity;
    EffectEntity *child;

    // The match needs the task passed through the view pointer, not entity.
    effectSlotAnchor1((EffectEntity *)arg0, &arg0->unk078);
    arg0->unk078.vy = effectModelCentreY((EffectEntity *)arg0);
    arg0->unk084 = effectModelHalfHeight((EffectEntity *)arg0);
    if (arg0->unk084 > 0xA00) {
        arg0->unk084 = 0xA00;
    }
    arg0->unk086 = (arg0->unk084 << 12) / 432;
    if (arg0->unk086 < 0x1000) {
        arg0->unk086 = 0x1000;
    } else if (arg0->unk086 > 0x4000) {
        arg0->unk086 = 0x4000;
    }
    arg0->unk086 = arg0->unk086 * 0xB00 / 4096;
    if (arg0->unk084 + arg0->unk078.vy > -512) {
        arg0->unk088 = 1;
        arg0->unk078.vy = arg0->unk078.vy * 0xC00 / 4096;
    }
    effectSpawnTask(&D_801E4338, func_801A82B0, 0x38, (EffectEntity *)arg0);
    child = effectSpawnTask(&D_801ED278, func_801A6AC0, sizeof(func_801A66D4_arg0), (EffectEntity *)arg0);
    child->unk08C = 0;
    arg0->unk029++;
}

static void func_801A86BC(EffectEntity *arg0) {
    EffectEntity *child;

    if (arg0->unk024 >= 2) {
        effectSpawnTask(&D_801E4338, func_801A7CCC, 0x38, arg0);
        if (arg0->unk024 >= 2) {
            child = effectSpawnTask(&D_801ED278, func_801A6AC0, 0x98, arg0);
            child->unk08C = 1;
            arg0->pc++;
        }
    }
}

static void func_801A8750(EffectEntity *arg0) {
    EffectEntity *child;

    if (arg0->unk024 >= 4) {
        child = effectSpawnTask(&D_801ED278, func_801A6AC0, 152, arg0);
        child->unk08C = 2;
        arg0->pc++;
    }
}

static void func_801A87B8(EffectEntity *arg0) {
    EffectEntity *child;

    if (arg0->unk024 >= 6) {
        child = effectSpawnTask(&D_801ED278, func_801A6AC0, 152, arg0);
        child->unk08C = 3;
        arg0->pc++;
    }
}

static void func_801A8820(EffectEntity *arg0) {
    EffectEntity *child;

    if (arg0->unk024 >= 8) {
        child = effectSpawnTask(&D_801ED278, func_801A6AC0, 152, arg0);
        child->unk08C = 4;
        arg0->pc++;
    }
}

static void func_801A8888(EffectEntity *arg0) {
    EffectEntity *child;

    if (arg0->unk024 >= 10) {
        child = effectSpawnTask(&D_801ED278, func_801A6AC0, 152, arg0);
        child->unk08C = 5;
        arg0->pc++;
    }
}

void func_801A88F0(EffectEntity *arg0) {
    if (arg0->unk024 >= 30) {
        effectSpawnTask(&D_801E4338, func_801A84B4, 0x38, arg0);
        effectSpawnTask(&D_801ED278, func_801A5E54, 0x98, arg0);
        arg0->pc++;
    }
}

void func_801A896C(EffectEntity *arg0) {
    if (arg0->unk024 >= 0x20) {
        effectSpawnTask(&D_801E4338, func_801A7EB4, 0x38, arg0);
        effectSpawnTask(&D_801E4338, func_801A809C, 0x38, arg0);
        arg0->pc++;
    }
}

static void func_801A89F0(EffectEntity *entity) {
    if (entity->unk024 >= 0x22) {
        effectSpawnTask(&D_801E4338, func_801A7878, 0x38, entity);
        entity->pc++;
    }
}

static void func_801A8A50(EffectEntity *arg0) {
    if (arg0->unk080 == 1) {
        func_800BFE1C(arg0->animSet->anims[arg0->unk02A].parts);
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

static void func_801A8AC4(EffectEntity *arg0) {
}

s32 func_801A8ACC(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A8554, func_801A86BC, func_801A8750, func_801A87B8,
        func_801A8820, func_801A8888, func_801A88F0, func_801A896C,
        func_801A89F0, func_801A8A50, func_801A8AC4
    };
    func_801A8ACC_arg0 *arg0 = (func_801A8ACC_arg0 *)entity;

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[arg0->unk029](entity);
    arg0->unk082 = (arg0->unk082 - 0x40) & 0xFFF;
    effectMatrixIdentity(&arg0->unk058);
    effectMatrixRotY(&arg0->unk058, (s16)arg0->unk082);
    if (arg0->unk024 == 0) {
        func_800C4764(D_801A8F80, 0, 0x80);
    }
    arg0->unk024++;
    if (arg0->unk026 & EFFECT_FLAG_STOP) {
        if (arg0->unk028 != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A8C00(EffectEntity *entity) {
    entity->pc++;
}

void func_801A8C14(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E40F8, func_801A8ACC, 0x8C, entity);
    entity->pc++;
}

void func_801A8C6C(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

void func_801A8CBC(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A8CEC(EffectEntity *arg0) {
}

s32 func_801A8CF4(EffectEntity *arg0) {
    EffectHandler handlers[5] = {
        func_801A8C00, func_801A8C14, func_801A8C6C, func_801A8CBC,
        func_801A8CEC
    };

    if (arg0->unk05C & 0x1) {
        g_effectPrimCursor = D_801E3DE0;
    } else {
        g_effectPrimCursor = D_801E3DE4;
    }
    effectCacheAnimSlotAnchors(arg0);
    handlers[arg0->pc](arg0);
    arg0->unk05E = func_800B2B68(&D_801E40F8);
    arg0->unk05E += func_800B2B68(&D_801E4338);
    arg0->unk05E += func_800B2B68(&D_801EC688);
    arg0->unk05E += func_800B2B68(&D_801ED278);
    arg0->unk05E += func_800B2B68(&D_801ED308);
    arg0->unk05C++;
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}
