/**
 * @file effect_100_1934.c
 * @brief ChocoBocle
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_100_1934.h"
#include "effect/lib/common.h"
#include "character.h"
#include "effect/effect_100_4400.h"
#include "effect/lib/func_801A199C.h"
#include "effect/lib/emit_common.h"
#include "effect/gte_ldv3_block.h"

static EffectTri *func_80191DC8(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

EffectTri *func_801920C8(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

EffectTri *func_80192420(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

EffectTri *func_801927DC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

EffectTri *func_80192BF4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

EffectTri *func_80192F30(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

EffectTri *func_801932EC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

EffectTri *func_801936DC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4);

void func_80191D20(EffectEntity *entity);

void func_80191934(SVECTOR *arg0) {
    SVECTOR unused;
    s16 minX, maxX, minZ, maxZ;
    s16 count;
    s32 i;
    BattleEffectSlot *slot;

    minX = maxX = minZ = maxZ = count = 0;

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

static void func_80191A64(SVECTOR *arg0) {
    SVECTOR unused;
    s16 count = 0;
    s32 i;

    arg0->vx = 0;
    arg0->vy = 0;
    arg0->vz = 0;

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

static void func_80191B64(SVECTOR *arg0) {
    SVECTOR unused;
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

void func_80191C90(EffectEntity *entity) {
    entity->unk038.vx--;
    if (entity->unk038.vx <= 0) {
        entity->unk038.vx = 0;
        entity->pc++;
    }
}

void func_80191CC4(EffectEntity *entity) {
    func_80191CC4_arg0 *script = (func_80191CC4_arg0 *)entity;

    if (script->unk34[entity->unk038.vx] == 0x7F) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    } else {
        D_800F02C2 = script->unk34[entity->unk038.vx];
    }
    entity->unk038.vx++;
}

void func_80191D20(EffectEntity *entity) {
}

s32 func_80191D28(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_80191C90, func_80191CC4, func_80191D20 };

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

static EffectTri *func_80191DC8(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectEmitTri *entry;
    EffectTri *tri;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitTri *)next;
    for (i = 0, tri = arg3; i < count; i++, entry++) {
        gte_ldv3_block(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(tri, 4);
        colour = entry->colour;
        tri->rgb = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            tri->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            tri->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
                gte_stsxy3(&tri->x0, &tri->x1, &tri->x2);
                gte_avsz3();
                if (tri->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (tri->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (tri->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (tri->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (tri->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (tri->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&tri->rgb);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&tri->rgb);
                    }
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], tri);
                    tri++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return tri;
}

EffectTri *func_801920C8(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectEmitQuad *entry;
    EffectQuad *quad;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitQuad *)next;
    for (i = 0, quad = (EffectQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3_block(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 5);
        colour = entry->colour;
        quad->rgb = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            quad->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            quad->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
                gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
                gte_ldv0(&verts[entry->idx3]);
                gte_rtps();
                if (quad->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (quad->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (quad->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (quad->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (quad->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (quad->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&quad->x3);
                gte_avsz4();
                if (quad->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (quad->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&quad->rgb);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&quad->rgb);
                    }
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], quad);
                    quad++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return (EffectTri *)quad;
}

EffectTri *func_80192420(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectEmitTexTri *entry;
    EffectTexTri *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitTexTri *)next;
    for (i = 0, prim = (EffectTexTri *)arg3; i < count; i++, entry++) {
        gte_ldv3_block(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        gte_rtpt();
        setlen(prim, 7);
        colour = entry->colour;
        prim->rgb = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            prim->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = entry->uv0 + arg0->unk18;
        prim->uv1.word = entry->uv1 + arg0->unk18;
        prim->uv2.word = (entry->idx2uv2 >> 16) + arg0->unk18;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                prim->uv1.h.id = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                prim->uv0.h.id = prim->uv0.h.id + arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                prim->uv0.h.id = arg0->cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return (EffectTri *)prim;
}

EffectTri *func_801927DC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectEmitTexQuad *quad;
    EffectTexQuad *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    quad = (EffectEmitTexQuad *)next;
    for (i = 0, prim = (EffectTexQuad *)arg3; i < count; i++, quad++) {
        gte_ldv3_block(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 9);
        colour = quad->colour;
        prim->rgb = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            prim->rgb = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            prim->rgb &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0 + arg0->unk18;
        prim->uv1.word = quad->uv1 + arg0->unk18;
        uv = quad->uv23 + (arg0->unk18 + (arg0->unk18 << 16));
        prim->uv2.word = uv;
        prim->uv3.word = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                prim->uv1.h.id = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                prim->uv0.h.id = prim->uv0.h.id + arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                prim->uv0.h.id = arg0->cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK10)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK40) {
                        gte_ldrgb(&prim->rgb);
                        gte_lddp(arg0->depth);
                        gte_dpcs();
                        gte_strgb(&prim->rgb);
                    }
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)quad;
    return (EffectTri *)prim;
}

EffectTri *func_80192BF4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectGouraudTri *tri;
    EffectEmitGouraudTri *entry;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;
    u16 idx0, idx1, idx2;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitGouraudTri *)next;
    for (i = 0, tri = (EffectGouraudTri *)arg3; i < count; i++, entry++) {
        // The index locals keep the GTE loads out of the wrapper's loop depth so arg0 keeps its register.
        idx0 = entry->idx0;
        idx1 = entry->idx1;
        idx2 = entry->idx2;
        gte_ldv3_block(&verts[idx0], &verts[idx1], &verts[idx2]);
        gte_rtpt();
        setlen(tri, 6);
        colour = entry->colour0;
        tri->rgb0 = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            tri->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            tri->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&tri->x0, &tri->x1, &tri->x2);
                gte_avsz3();
                if (tri->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (tri->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (tri->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (tri->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (tri->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (tri->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                    } else {
                        tri->rgb1 = entry->colour1;
                        tri->rgb2 = entry->colour2;
                    }
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], tri);
                    tri++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return (EffectTri *)tri;
}

EffectTri *func_80192F30(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectGouraudQuad *quad;
    EffectEmitGouraudQuad *entry;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;
    u16 idx0, idx1, idx2;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitGouraudQuad *)next;
    for (i = 0, quad = (EffectGouraudQuad *)arg3; i < count; i++, entry++) {
        idx0 = entry->idx0;
        idx1 = entry->idx1;
        idx2 = entry->idx2;
        gte_ldv3_block(&verts[idx0], &verts[idx1], &verts[idx2]);
        gte_rtpt();
        setlen(quad, 8);
        colour = entry->colour0;
        quad->rgb0 = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            quad->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            quad->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
                gte_ldv0(&verts[entry->idx3]);
                gte_rtps();
                if (quad->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (quad->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (quad->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (quad->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (quad->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (quad->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&quad->x3);
                gte_avsz4();
                if (quad->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (quad->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&quad->rgb1, &quad->rgb2, &quad->rgb3);
                        gte_ldrgb(&quad->rgb0);
                        gte_dpcs();
                        gte_strgb(&quad->rgb0);
                    } else {
                        quad->rgb1 = entry->colour1;
                        quad->rgb2 = entry->colour2;
                        quad->rgb3 = entry->colour3;
                    }
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], quad);
                    quad++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return (EffectTri *)quad;
}

EffectTri *func_801932EC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectEmitGouraudTexTri *entry;
    EffectGouraudTexTri *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    entry = (EffectEmitGouraudTexTri *)next;
    for (i = 0, prim = (EffectGouraudTexTri *)arg3; i < count; i++, entry++) {
        gte_ldv3_block(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        gte_rtpt();
        setlen(prim, 9);
        colour = entry->colour0;
        prim->rgb0 = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            prim->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = entry->uv0 + arg0->unk18;
        prim->uv1.word = entry->uv1 + arg0->unk18;
        prim->uv2.word = (entry->idx2uv2 >> 16) + arg0->unk18;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                prim->uv1.h.id = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                prim->uv0.h.id = prim->uv0.h.id + arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                prim->uv0.h.id = arg0->cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&entry->colour1, &entry->colour2, &prim->rgb0);
                        gte_lddp(arg0->depth);
                        gte_dpct();
                        gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                    } else {
                        prim->rgb1 = entry->colour1;
                        prim->rgb2 = entry->colour2;
                    }
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)entry;
    return (EffectTri *)prim;
}

EffectTri *func_801936DC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    EffectEmitGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk20;
    verts = arg0->unk04;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk20 = next;
    quad = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, prim = (EffectGouraudTexQuad *)arg3; i < count; i++, quad++) {
        gte_ldv3_block(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 12);
        colour = quad->colour0;
        prim->rgb0 = colour;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK02) {
            prim->rgb0 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK08) {
            prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->uv0.word = quad->uv0 + arg0->unk18;
        prim->uv1.word = quad->uv1 + arg0->unk18;
        uv = quad->uv23 + (arg0->unk18 + (arg0->unk18 << 16));
        prim->uv2.word = uv;
        prim->uv3.word = uv >> 16;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK400) {
                prim->uv1.h.id = prim->uv1.h.id + arg0->unk10;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK100) {
                prim->uv1.h.id = arg0->unk10;
            }
            if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK800) {
                prim->uv0.h.id = prim->uv0.h.id + arg0->cmd;
            } else if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK200) {
                prim->uv0.h.id = arg0->cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk24);
            if (arg0->unk24 >= 0 || (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK20)) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->x3);
                gte_avsz4();
                if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk2C);
                    if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->depth);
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
                    arg0->unk2C += arg4;
                    if (arg0->unk2C < 16) {
                        arg0->unk2C = 16;
                    }
                    addPrim(&arg1[arg0->unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk20 = (s32 *)quad;
    return (EffectTri *)prim;
}

EffectTri *func_80193B58(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, EffectTri *arg3, s16 arg4) {
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK2000)) {
        arg0->unk04 = arg0->dispatch + 2;
    }
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch);
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_ldfcb(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
    if (*arg0->unk20 != 0) {
        arg3 = func_80191DC8(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801920C8(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80192420(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801927DC(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80192BF4(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80192F30(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801932EC(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801936DC(arg0, arg1, arg2, arg3, arg4);
    } else {
        arg0->unk20++;
    }
    return arg3;
}
