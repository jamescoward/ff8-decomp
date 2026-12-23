/**
 * @file effect_016_1EBC.c
 * @brief Recover
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object16.h"
#include "effect.h"
#include "effect/lib/common.h"
#include "effect/lib/entity.h"
#include "effect/effect_016_1EBC.h"
#include "character.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tint.h"

#define EFFECT_REJECT_FLAG_UNK01 0x1
#define EFFECT_REJECT_FLAG_UNK02 0x2
#define EFFECT_REJECT_FLAG_UNK04 0x4
#define EFFECT_REJECT_FLAG_UNK08 0x8
#define EFFECT_REJECT_FLAG_UNK10 0x10
#define EFFECT_REJECT_FLAG_UNK20 0x20
#define EFFECT_REJECT_FLAG_UNK40 0x40
#define EFFECT_REJECT_FLAG_UNK80 0x80

#define EFFECT_LIMIT_UNK321 321
#define EFFECT_LIMIT_UNK217 217

#define BATTLE_SPRITE_UV_MAX 0xFF

#define EFFECT_GTE_FLAG_UNK20000 0x20000
#define EFFECT_GTE_FLAG_UNK40000 0x40000

#define FUNC_801A2260_XY(x, y) ((x) | ((y) << 16))

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u16 x1;
    /** 0x0E */ u16 y1;
    /** 0x10 */ u16 x2;
    /** 0x12 */ u16 y2;
    /** 0x14 */ u16 x3;
    /** 0x16 */ u16 y3;
} func_801A2CD0_prim; /* 0x18 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
} func_801A3BB0_prim; /* 0x1C */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ u32 rgb1;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ u32 rgb2;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ u32 rgb3;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
} func_801A3ED4_prim; /* 0x24 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u32 xy0;
    /** 0x0C */ u32 xy1;
    /** 0x10 */ u32 xy2;
    /** 0x14 */ u32 xy3;
} func_801A2260_prim; /* 0x18 */

typedef union {
    u32 word;
    u8 byte[4];
} func_801A3010_uv; /* 0x4 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ func_801A3010_uv uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ func_801A3010_uv uv2;
} func_801A3010_prim; /* 0x20 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ func_801A3010_uv uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ func_801A3010_uv uv2;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
    /** 0x24 */ func_801A3010_uv uv3;
} func_801A3590_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ func_801A3010_uv uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ func_801A3010_uv uv2;
} func_801A4278_prim; /* 0x28 */

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb0;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ func_801A3010_uv uv0;
    /** 0x10 */ u32 rgb1;
    /** 0x14 */ u16 x1;
    /** 0x16 */ u16 y1;
    /** 0x18 */ func_801A3010_uv uv1;
    /** 0x1C */ u32 rgb2;
    /** 0x20 */ u16 x2;
    /** 0x22 */ u16 y2;
    /** 0x24 */ func_801A3010_uv uv2;
    /** 0x28 */ u32 rgb3;
    /** 0x2C */ u16 x3;
    /** 0x2E */ u16 y3;
    /** 0x30 */ func_801A3010_uv uv3;
} func_801A4838_prim; /* 0x34 */

// EffectEntity has an SVECTOR at 0x30, but func_801A2260 keeps a colour and a pointer in those bytes.
typedef struct {
    /** 0x00 */ u8 pad0[0x24];
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ union {
        EffectTintStep step;
        u32 word;
    } unk30;
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A2260_arg0; /* 0x3C */

// EffectEntity has SVECTORs at 0x30 and 0x40 and a sprite animation at 0x4C, but func_801A50EC reads those bytes as a VECTOR, a colour, an SVECTOR and a dispatch list.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x26 - 0x24];
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 pad28[0x30 - 0x28];
    /** 0x30 */ VECTOR unk30;
    /** 0x40 */ CVECTOR unk40;
    /** 0x44 */ SVECTOR unk44;
    /** 0x4C */ s32 *unk4C;
    /** 0x50 */ s16 unk50;
} func_801A50EC_arg0; /* 0x54 */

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

static EffectTri *func_801A29E8(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A2CD0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3010(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3590(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3BB0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3ED4(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A4278(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A4838(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

void func_801A251C(EffectEntity *entity);

static void func_801A2260(EffectEntity *entity);

void func_801A2218(EffectEntity *entity);

void func_801A25E8(EffectEntity *entity);

static void func_801A28A4(EffectEntity *entity);

void func_801A50EC(func_801A50EC_arg0 *arg0);

static void *func_801A520C(func_801A5870_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

static void *func_801A5870(func_801A5870_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

void func_801A5AD8(EffectEntity *entity);

void func_801A5D24(EffectEntity *entity);

void func_801A5F7C(EffectEntity *entity, s16 arg1);

void func_801A6204(EffectEntity *entity, s16 arg1);

static void func_801A1EBC(SVECTOR *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    s16 minX, maxX, minZ, maxZ;
    s16 count;
    s32 i;
    BattleEffectSlot *slot;

    minX = maxX = minZ = maxZ = count = 0;
    // Slots 0 to 2 are the party and the enemies start at slot 3.
    for (i = 3; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            if (count == 0) {
                minX = maxX = slot->pos.vx;
                minZ = maxZ = slot->pos.vz;
            } else {
                if (slot->pos.vx < minX) {
                    minX = slot->pos.vx;
                } else if (slot->pos.vx > maxX) {
                    maxX = slot->pos.vx;
                }
                if (slot->pos.vz < minZ) {
                    minZ = slot->pos.vz;
                } else if (slot->pos.vz > maxZ) {
                    maxZ = slot->pos.vz;
                }
            }
            count++;
        }
    }
    arg0->vx = (minX + maxX) / 2;
    arg0->vy = 0;
    arg0->vz = (minZ + maxZ) / 2;
}

static void func_801A1FEC(SVECTOR *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    s16 count = 0;
    s32 i;

    arg0->vx = 0;
    arg0->vy = 0;
    arg0->vz = 0;
    // Slots 0 to 2 are the party and the enemies start at slot 3.
    for (i = 3; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            arg0->vx += D_800EF2D0[i].pos.vx;
            arg0->vz += D_800EF2D0[i].pos.vz;
            count++;
        }
    }
    if (count != 0) {
        arg0->vx /= count;
        arg0->vz /= count;
    }
}

static void func_801A20EC(SVECTOR *arg0) {
    SVECTOR unused; // the original's stack frame has room for it
    s16 minX, maxX, minZ, maxZ;
    s16 count;
    s32 i;
    BattleEffectSlot *slot;

    minX = maxX = minZ = maxZ = count = 0;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        slot = &D_800EF2D0[i];
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            if (count == 0) {
                minX = maxX = slot->pos.vx;
                minZ = maxZ = slot->pos.vz;
            } else {
                if (slot->pos.vx < minX) {
                    minX = slot->pos.vx;
                } else if (slot->pos.vx > maxX) {
                    maxX = slot->pos.vx;
                }
                if (slot->pos.vz < minZ) {
                    minZ = slot->pos.vz;
                } else if (slot->pos.vz > maxZ) {
                    maxZ = slot->pos.vz;
                }
            }
            count++;
        }
    }
    arg0->vx = (minX + maxX) / 2;
    arg0->vy = 0;
    arg0->vz = (minZ + maxZ) / 2;
}

void func_801A2218(EffectEntity *entity) {
    if (D_801D8444 == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

static void func_801A2260(EffectEntity *entity) {
    func_801A2260_arg0 *script = (func_801A2260_arg0 *)entity;
    EffectTintStep *steps = script->unk34;
    EffectTintStep step = steps[script->unk3A];
    s32 draw = 1;

    if (step.op == 0xFF) {
        script->flags |= EFFECT_FLAG_STOP;
        draw = 0;
    } else if (step.op == 0xFE) {
        if (script->unk24 >= step.b && D_801D8444 == 0) {
            script->unk3A++;
            script->unk30.step = steps[script->unk3A];
        }
    } else {
        script->unk30.step = steps[script->unk3A];
        if (D_801D8444 == 0) {
            script->unk3A++;
        }
    }
    if (draw == 1) {
        u32 *ot = &D_800FA5E8->frontOT[2];
        func_801A2260_prim *quad = (func_801A2260_prim *)D_800FA5F0; // D_800FA5F0 holds the address as a word
        DR_MODE *mode;

        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2260_XY(0, 0);
        quad->xy1 = FUNC_801A2260_XY(160, 0);
        quad->xy2 = FUNC_801A2260_XY(0, 120);
        quad->xy3 = FUNC_801A2260_XY(160, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2260_XY(160, 0);
        quad->xy1 = FUNC_801A2260_XY(320, 0);
        quad->xy2 = FUNC_801A2260_XY(160, 120);
        quad->xy3 = FUNC_801A2260_XY(320, 120);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2260_XY(0, 120);
        quad->xy1 = FUNC_801A2260_XY(160, 120);
        quad->xy2 = FUNC_801A2260_XY(0, 240);
        quad->xy3 = FUNC_801A2260_XY(160, 240);
        AddPrim(ot, quad);
        quad++;
        quad->rgb = script->unk30.word;
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad->xy0 = FUNC_801A2260_XY(160, 120);
        quad->xy1 = FUNC_801A2260_XY(320, 120);
        quad->xy2 = FUNC_801A2260_XY(160, 240);
        quad->xy3 = FUNC_801A2260_XY(320, 240);
        AddPrim(ot, quad);
        quad++;
        mode = (DR_MODE *)quad;
        SetDrawMode(mode, 0, 0, GetTPage(0, 1, 640, 0), NULL);
        AddPrim(ot, mode);
        D_800FA5F0 = (s32)(mode + 1);
    }
}

void func_801A251C(EffectEntity *entity) {
}

static s32 func_801A2524(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2218, func_801A2260, func_801A251C };

    handlers[entity->pc](entity);
    if (D_801D8444 == 0) {
        entity->unk038.vz++;
    }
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

INCLUDE_ASM("asm/ovl/effect_016/nonmatchings/effect_016_1EBC", func_801A25E8);

static void func_801A28A4(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A25E8(entity);
        entity->pc++;
    }
}

static void func_801A28FC(EffectEntity *entity) {
    func_801A25E8(entity);
}

static void func_801A291C(EffectEntity *entity) {
}

static s32 func_801A2924(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28A4, func_801A28FC, func_801A291C };

    handlers[entity->pc](entity);
    if (D_801D8444 == 0) {
        entity->unk038.vz++;
    }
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

static EffectTri *func_801A29E8(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A29E8_entry *tri;
    EffectTri *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.entry;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->unk4], &verts[tri->unk6], &verts[tri->unk8]);
        } while (0);
        gte_rtpt();
        setlen(prim, 4);
        prim->rgb = tri->unk0;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry = tri;
    return prim;
}

static EffectTri *func_801A2CD0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A29E8_entry *quad;
    func_801A2CD0_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A2CD0_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.entry;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->unk4], &verts[quad->unk6], &verts[quad->unk8]);
        gte_rtpt();
        setlen(prim, 5);
        prim->rgb = quad->unk0;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->unkA]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3010(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexTri *tri;
    func_801A3010_prim *prim;
    func_801A3010_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3010_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.texTri;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 7);
        prim->rgb = tri->colour;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = tri->uv0;
        prim->uv1.word = tri->uv1;
        prim->uv2.word = tri->idx2uv2 >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3010_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3010_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.texTri = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3590(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *quad;
    func_801A3590_prim *prim;
    func_801A3590_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3590_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.texQuad;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 9);
        prim->rgb = quad->colour;
        if (arg0->unk14 & EFFECT_EMIT_SEMITRANS) {
            prim->rgb |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_OPAQUE) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0;
        prim->uv1.word = quad->uv1;
        prim->uv2.word = quad->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->unkC);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            uv3 = prim->uv3.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                prim->uv3.byte[0] = uv3 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                                prim->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            uv3 = prim->uv3.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                prim->uv3.byte[1] = uv3 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                                prim->uv3.byte[1] = uv3;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3590_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A3590_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.texQuad = quad;
    return (EffectTri *)prim;
}


static EffectTri *func_801A3BB0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3BB0_entry *tri;
    func_801A3BB0_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3BB0_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.entry14;
    for (i = 0; i < count; i++, tri++) {
        // The do/while (0) does nothing, but the compiled code only matches the original with it.
        do {
            gte_ldv3(&verts[tri->unk4], &verts[tri->unk6], &verts[tri->unk8]);
        } while (0);
        gte_rtpt();
        setlen(prim, 6);
        prim->rgb0 = tri->unk0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->unkC, &tri->unk10, &prim->rgb0);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                    } else {
                        prim->rgb1 = tri->unkC;
                        prim->rgb2 = tri->unk10;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry14 = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A3ED4(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3ED4_entry *quad;
    func_801A3ED4_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3ED4_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.entry18;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->unk4], &verts[quad->unk6], &verts[quad->unk8]);
        gte_rtpt();
        setlen(prim, 8);
        prim->rgb0 = quad->unk0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->unkA]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->unkC, &quad->unk10, &quad->unk14);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                        gte_ldrgb(&prim->rgb0);
                        gte_dpcs();
                        gte_strgb(&prim->rgb0);
                    } else {
                        prim->rgb1 = quad->unkC;
                        prim->rgb2 = quad->unk10;
                        prim->rgb3 = quad->unk14;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    addPrim(&arg1[arg0->unk38 >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk2C.entry18 = quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A4278(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *tri;
    func_801A4278_prim *prim;
    func_801A4278_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A4278_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    tri = arg0->unk2C.gouraudTexTri;
    // A for loop here gives i and verts each other's registers.
    i = 0;
    if (count > 0) {
        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
            gte_rtpt();
            setlen(prim, 9);
            prim->rgb0 = tri->colour0;
            if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
                prim->rgb0 |= EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
                prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0;
            prim->uv1.word = tri->uv1;
            prim->uv2.word = tri->idx2uv2 >> 16;
            gte_stflg(&arg0->unk3C);
            if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
                gte_nclip();
                reject = 0;
                gte_stopz(&arg0->unk30);
                if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                        reject = EFFECT_REJECT_FLAG_UNK01;
                    }
                    if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                        reject |= EFFECT_REJECT_FLAG_UNK02;
                    }
                    if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                        reject |= EFFECT_REJECT_FLAG_UNK04;
                    }
                    if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK10;
                    }
                    if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK20;
                    }
                    if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                        reject |= EFFECT_REJECT_FLAG_UNK40;
                    }
                    if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04)) !=
                            (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04) &&
                        (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) !=
                            (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40)) {
                        gte_stotz(&arg0->unk38);
                        if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->rgb0);
                            gte_lddp(arg0->unkC);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                        } else {
                            prim->rgb1 = tri->colour1;
                            prim->rgb2 = tri->colour2;
                        }
                        arg0->unk38 += arg0->unk10;
                        if (arg0->unk38 < 0) {
                            arg0->unk38 = 0;
                        }
                        ot = &arg1[arg0->unk38 >> arg2];
                        if ((arg0->unk1A | arg0->unk18) != 0) {
                            if (arg0->unk18 != 0) {
                                uv0 = prim->uv0.byte[0] + arg0->unk18;
                                uv1 = prim->uv1.byte[0] + arg0->unk18;
                                uv2 = prim->uv2.byte[0] + arg0->unk18;
                                if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                    prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                    prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                    prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                } else {
                                    prim->uv0.byte[0] = uv0;
                                    prim->uv1.byte[0] = uv1;
                                    prim->uv2.byte[0] = uv2;
                                }
                            }
                            if (arg0->unk1A != 0) {
                                uv0 = prim->uv0.byte[1] + arg0->unk1A;
                                uv1 = prim->uv1.byte[1] + arg0->unk1A;
                                uv2 = prim->uv2.byte[1] + arg0->unk1A;
                                if ((uv0 | uv1 | uv2) > BATTLE_SPRITE_UV_MAX) {
                                    prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                    prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                    prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                } else {
                                    prim->uv0.byte[1] = uv0;
                                    prim->uv1.byte[1] = uv1;
                                    prim->uv2.byte[1] = uv2;
                                }
                            }
                            poly = prim++;
                            twin = (DR_TWIN *)prim;
                            prim = (func_801A4278_prim *)(twin + 1);
                            setTexWindow(twin, &arg0->unk1C);
                            addPrim(ot, twin);
                            addPrim(ot, poly);
                            twin = (DR_TWIN *)prim;
                            prim = (func_801A4278_prim *)(twin + 1);
                            setTexWindow(twin, &arg0->unk24);
                            addPrim(ot, twin);
                        } else {
                            addPrim(ot, prim);
                            prim++;
                        }
                    }
                }
            }
            i++;
            tri++;
        } while (i < count);
    }
    arg0->unk2C.gouraudTexTri = tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A4838(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *quad;
    func_801A4838_prim *prim;
    func_801A4838_prim *poly;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 uv0;
    s32 uv1;
    s32 uv2;
    s32 uv3;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A4838_prim *)arg3;
    count = cursor[0];
    arg0->unk2C.word = cursor + 1;
    quad = arg0->unk2C.gouraudTexQuad;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 12);
        prim->rgb0 = quad->colour0;
        if (arg0->unk14 & EFFECT_EMIT_G_SEMITRANS) {
            prim->rgb0 |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk14 & EFFECT_EMIT_G_OPAQUE) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0;
        prim->uv1.word = quad->uv1;
        prim->uv2.word = quad->uv23;
        prim->uv3.word = prim->uv2.word >> 16;
        gte_stflg(&arg0->unk3C);
        if (!(arg0->unk3C & (EFFECT_GTE_FLAG_UNK20000 | EFFECT_GTE_FLAG_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk30);
            if (arg0->unk30 >= 0 || (arg0->unk14 & EFFECT_EMIT_G_TWO_SIDED)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_LIMIT_UNK321) {
                    reject = EFFECT_REJECT_FLAG_UNK01;
                }
                if (prim->x1 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK02;
                }
                if (prim->x2 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK04;
                }
                if (prim->y0 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK10;
                }
                if (prim->y1 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK20;
                }
                if (prim->y2 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK40;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_LIMIT_UNK321) {
                    reject |= EFFECT_REJECT_FLAG_UNK08;
                }
                if (prim->y3 >= EFFECT_LIMIT_UNK217) {
                    reject |= EFFECT_REJECT_FLAG_UNK80;
                }
                if ((reject & (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                               EFFECT_REJECT_FLAG_UNK08)) !=
                        (EFFECT_REJECT_FLAG_UNK01 | EFFECT_REJECT_FLAG_UNK02 | EFFECT_REJECT_FLAG_UNK04 |
                         EFFECT_REJECT_FLAG_UNK08) &&
                    (reject & (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                               EFFECT_REJECT_FLAG_UNK80)) !=
                        (EFFECT_REJECT_FLAG_UNK10 | EFFECT_REJECT_FLAG_UNK20 | EFFECT_REJECT_FLAG_UNK40 |
                         EFFECT_REJECT_FLAG_UNK80)) {
                    gte_stotz(&arg0->unk38);
                    if (arg0->unk14 & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unkC);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                        gte_ldrgb(&prim->rgb0);
                        gte_dpcs();
                        gte_strgb(&prim->rgb0);
                    } else {
                        prim->rgb1 = quad->colour1;
                        prim->rgb2 = quad->colour2;
                        prim->rgb3 = quad->colour3;
                    }
                    arg0->unk38 += arg0->unk10;
                    if (arg0->unk38 < 0) {
                        arg0->unk38 = 0;
                    }
                    ot = &arg1[arg0->unk38 >> arg2];
                    if ((arg0->unk1A | arg0->unk18) != 0) {
                        if (arg0->unk18 != 0) {
                            uv0 = prim->uv0.byte[0] + arg0->unk18;
                            uv1 = prim->uv1.byte[0] + arg0->unk18;
                            uv2 = prim->uv2.byte[0] + arg0->unk18;
                            uv3 = prim->uv3.byte[0] + arg0->unk18;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[0] = uv0 - arg0->unk24.w;
                                prim->uv1.byte[0] = uv1 - arg0->unk24.w;
                                prim->uv2.byte[0] = uv2 - arg0->unk24.w;
                                prim->uv3.byte[0] = uv3 - arg0->unk24.w;
                            } else {
                                prim->uv0.byte[0] = uv0;
                                prim->uv1.byte[0] = uv1;
                                prim->uv2.byte[0] = uv2;
                                prim->uv3.byte[0] = uv3;
                            }
                        }
                        if (arg0->unk1A != 0) {
                            uv0 = prim->uv0.byte[1] + arg0->unk1A;
                            uv1 = prim->uv1.byte[1] + arg0->unk1A;
                            uv2 = prim->uv2.byte[1] + arg0->unk1A;
                            uv3 = prim->uv3.byte[1] + arg0->unk1A;
                            if ((uv0 | uv1 | uv2 | uv3) > BATTLE_SPRITE_UV_MAX) {
                                prim->uv0.byte[1] = uv0 - arg0->unk24.h;
                                prim->uv1.byte[1] = uv1 - arg0->unk24.h;
                                prim->uv2.byte[1] = uv2 - arg0->unk24.h;
                                prim->uv3.byte[1] = uv3 - arg0->unk24.h;
                            } else {
                                prim->uv0.byte[1] = uv0;
                                prim->uv1.byte[1] = uv1;
                                prim->uv2.byte[1] = uv2;
                                prim->uv3.byte[1] = uv3;
                            }
                        }
                        poly = prim++;
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A4838_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk1C);
                        addPrim(ot, twin);
                        addPrim(ot, poly);
                        twin = (DR_TWIN *)prim;
                        prim = (func_801A4838_prim *)(twin + 1);
                        setTexWindow(twin, &arg0->unk24);
                        addPrim(ot, twin);
                    } else {
                        addPrim(ot, prim);
                        prim++;
                    }
                }
            }
        }
    }
    arg0->unk2C.gouraudTexQuad = quad;
    return (EffectTri *)prim;
}

EffectTri *func_801A4EC0(func_801A4EC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk14 & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk2C.word = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A29E8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A2CD0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3010(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3590(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3BB0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3ED4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A4278(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A4838(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    return arg3;
}

void func_801A50EC(func_801A50EC_arg0 *arg0) {
    MATRIX mtx;
    BattleEffectPrim *prim;

    if (arg0->flags & EFFECT_FLAG_DONE) {
        return;
    }
    effectMatrixIdentity(&mtx);
    effectMatrixRotX(&mtx, arg0->unk44.vx);
    effectMatrixRotZ(&mtx, arg0->unk44.vz);
    effectMatrixRotY(&mtx, arg0->unk44.vy);
    mtx.t[0] = arg0->unk1C.vx;
    mtx.t[1] = arg0->unk1C.vy;
    mtx.t[2] = arg0->unk1C.vz;
    ScaleMatrix(&mtx, &arg0->unk30);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = arg0->unk4C;
    prim->unk08.cv = arg0->unk40;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    prim->depth = arg0->unk50;
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
}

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
    g_effectPrimCursor = func_801A5870(&work->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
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
    g_effectPrimCursor = func_801A5870(&work->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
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
    g_effectPrimCursor = func_801A5870(&draw->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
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
    g_effectPrimCursor = func_801A5870(&draw->unk0, D_800FA5E8->ot, 2, g_effectPrimCursor);
    func_800B36B8(sizeof(func_801A6204_scratch));
    work = NULL;
}
