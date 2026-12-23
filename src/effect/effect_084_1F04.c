/**
 * @file effect_084_1F04.c
 * @brief Angel Wing
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_084_1F04.h"
#include "character.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit.h"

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

#define EFFECT_GTE_FLAG_UNK20000 0x20000
#define EFFECT_GTE_FLAG_UNK40000 0x40000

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
} func_801A2D18_prim; /* 0x18 */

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
} func_801A3BF8_prim; /* 0x1C */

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
} func_801A3F1C_prim; /* 0x24 */

static EffectTri *func_801A2A30(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A2D18(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A3058(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A35D8(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3BF8(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A3F1C(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A42C0(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
EffectTri *func_801A4880(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static void func_801A2964(EffectEntity *entity);

static void func_801A2944(EffectEntity *entity);

void func_801A2564(EffectEntity *entity);

void func_801A22A8(EffectEntity *entity);

void func_801A2260(EffectEntity *entity);

void func_801A2630(EffectEntity *entity);

void func_801A28EC(EffectEntity *entity);

static void func_801A1F04(SVECTOR *arg0) {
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

static void func_801A2034(SVECTOR *arg0) {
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

static void func_801A2134(SVECTOR *arg0) {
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

void func_801A2260(EffectEntity *entity) {
    if (D_801E3A4C == 0) {
        entity->unk038.vx--;
        if (entity->unk038.vx <= 0) {
            entity->unk038.vx = 0;
            entity->pc++;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A22A8);

void func_801A2564(EffectEntity *entity) {
}

static s32 func_801A256C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A2260, func_801A22A8, func_801A2564 };

    handlers[entity->pc](entity);
    if (D_801E3A4C == 0) {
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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A2630);

void func_801A28EC(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        func_801A2630(entity);
        entity->pc++;
    }
}

static void func_801A2944(EffectEntity *entity) {
    func_801A2630(entity);
}

static void func_801A2964(EffectEntity *entity) {
}

s32 func_801A296C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A28EC, func_801A2944, func_801A2964 };

    handlers[entity->pc](entity);
    if (D_801E3A4C == 0) {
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

static EffectTri *func_801A2A30(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A2A30_entry *tri;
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

static EffectTri *func_801A2D18(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A2A30_entry *quad;
    func_801A2D18_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A2D18_prim *)arg3;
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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A3058);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A35D8);

static EffectTri *func_801A3BF8(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3BF8_entry *tri;
    func_801A3BF8_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3BF8_prim *)arg3;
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

static EffectTri *func_801A3F1C(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    func_801A3F1C_entry *quad;
    func_801A3F1C_prim *prim;
    s32 *cursor;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk2C.word;
    verts = arg0->unk4;
    prim = (func_801A3F1C_prim *)arg3;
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

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A42C0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A4880);

EffectTri *func_801A4F08(func_801A4F08_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->unk14 & EFFECT_EMIT_VERTS_SET)) {
        arg0->unk4 = (u32 *)(arg0->unk0 + 2);
    }
    arg0->unk2C.word = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]);
    gte_SetFarColor(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A2A30(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A2D18(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3058(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A35D8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3BF8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A3F1C(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A42C0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    if (*arg0->unk2C.word != 0) {
        arg3 = func_801A4880(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk2C.word++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5134);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A528C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A53D0);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A54EC);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A560C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5C70);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A5ED8);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A6124);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A637C);

INCLUDE_ASM("asm/ovl/effect_084/nonmatchings/effect_084_1F04", func_801A6604);
