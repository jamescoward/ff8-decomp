/**
 * @file effect_038_67C0.c
 * @brief Quake
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_038_67C0.h"
#include "effect/lib/sprite.h"
#include "effect/lib/common.h"
#include "effect/lib/step.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "effect/effect_038_335C.h"

#define EFFECT_ENTITY_UNK05C_FLAG_1 0x1

// Every x and y passes one of the two tests on it, so this is always 0.
static inline s16 func_801A67C0_offscreen(POLY_FT3 *prim) {
    s16 result = 1;

    if (prim->x0 < 320) {
        result = 0;
    } else if (prim->x0 > 0) {
        result = 0;
    } else if (prim->y0 < 160) {
        result = 0;
    } else if (prim->y0 > 0) {
        result = 0;
    } else if (prim->x1 < 320) {
        result = 0;
    } else if (prim->x1 > 0) {
        result = 0;
    } else if (prim->y1 < 160) {
        result = 0;
    } else if (prim->y1 > 0) {
        result = 0;
    } else if (prim->x2 < 320) {
        result = 0;
    } else if (prim->x2 > 0) {
        result = 0;
    } else if (prim->y2 < 160) {
        result = 0;
    } else if (prim->y2 > 0) {
        result = 0;
    }
    return result;
}

static void func_801A67C0(func_801A6CFC_task *arg0, u32 *arg1, s32 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    POLY_FT3 *prim = g_effectPrimCursor;
    s32 nclip;
    u32 otz;

    gte_ldv3(&arg0->unk5C[arg4], &arg0->unk5C[arg5], &arg0->unk5C[arg6]);
    gte_rtpt();
    gte_nclip();
    gte_stopz(&nclip);
    if (nclip > 0) {
        gte_stsxy3_ft3(prim);
        if (!func_801A67C0_offscreen(prim)) {
            gte_avsz3();
            gte_stotz(&otz);
            otz >>= arg2;
            setPolyFT3(prim);
            prim->u0 = arg0->unk94[arg4];
            prim->v0 = arg0->unk9A[arg4];
            prim->u1 = arg0->unk94[arg5];
            prim->v1 = arg0->unk9A[arg5];
            prim->u2 = arg0->unk94[arg6];
            prim->v2 = arg0->unk9A[arg6];
            prim->clut = arg0->unkA2;
            prim->tpage = arg0->unkA0;
            if (arg3 == 0) {
                *(u32 *)&prim->r0 = arg0->unkA4.word;
            } else {
                *(u32 *)&prim->r0 = arg0->unkA8.word;
            }
            addPrim(&arg1[otz], prim);
            prim++;
            g_effectPrimCursor = prim;
        }
    }
}

// Always 0, like func_801A67C0_offscreen.
static inline s16 func_801A6A5C_offscreen(POLY_FT4 *prim) {
    s16 result = 1;

    if (prim->x0 < 320) {
        result = 0;
    } else if (prim->x0 > 0) {
        result = 0;
    } else if (prim->y0 < 160) {
        result = 0;
    } else if (prim->y0 > 0) {
        result = 0;
    } else if (prim->x1 < 320) {
        result = 0;
    } else if (prim->x1 > 0) {
        result = 0;
    } else if (prim->y1 < 160) {
        result = 0;
    } else if (prim->y1 > 0) {
        result = 0;
    } else if (prim->x2 < 320) {
        result = 0;
    } else if (prim->x2 > 0) {
        result = 0;
    } else if (prim->y2 < 160) {
        result = 0;
    } else if (prim->y2 > 0) {
        result = 0;
    } else if (prim->y3 < 160) {
        result = 0;
    } else if (prim->y3 > 0) {
        result = 0;
    }
    return result;
}

static void func_801A6A5C(func_801A6CFC_task *arg0, u32 *arg1, s32 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    POLY_FT4 *prim = g_effectPrimCursor;
    s32 nclip;
    u32 otz;

    gte_ldv3(&arg0->unk5C[arg3], &arg0->unk5C[arg4], &arg0->unk5C[arg5]);
    gte_rtpt();
    gte_nclip();
    gte_stopz(&nclip);
    if (nclip > 0) {
        gte_stsxy3_ft3(prim);
        gte_ldv0(&arg0->unk5C[arg6]);
        gte_rtps();
        gte_stsxy(&prim->x3);
        if (!func_801A6A5C_offscreen(prim)) {
            gte_avsz4();
            gte_stotz(&otz);
            otz >>= arg2;
            setPolyFT4(prim);
            prim->u0 = prim->u2 = arg0->unk94[arg3];
            prim->v0 = prim->v2 = arg0->unk9A[arg3];
            prim->u1 = prim->u3 = arg0->unk94[arg4];
            prim->v1 = prim->v3 = arg0->unk9A[arg4];
            prim->clut = arg0->unkA2;
            prim->tpage = arg0->unkA0;
            *(u32 *)&prim->r0 = arg0->unkAC.word;
            addPrim(&arg1[otz], prim);
            prim++;
            g_effectPrimCursor = prim;
        }
    }
}

static void func_801A6CFC(EffectEntity *entity) {
    func_801A6CFC_task *task = (func_801A6CFC_task *)entity;
    u32 *ot = D_800FA5E8->ot;
    MATRIX m;
    s32 shift;

    effectMatrixIdentity(&m);
    m.t[0] = task->unk1C.vx;
    m.t[1] = task->unk1C.vy;
    m.t[2] = task->unk1C.vz;
    effectMatrixRotY(&m, task->unk46);
    effectMatrixRotX(&m, task->unk44);
    CompMatrix(&D_800F02C8, &m, &m);
    shift = 2;
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    func_801A67C0(task, ot, shift, 0, 0, 1, 2);
    func_801A67C0(task, ot, shift, 1, 5, 4, 3);
    func_801A6A5C(task, ot, shift, 1, 0, 4, 3);
    func_801A6A5C(task, ot, shift, 2, 1, 5, 4);
    func_801A6A5C(task, ot, shift, 0, 2, 3, 5);
}

static void func_801A6EAC(EffectEntity *entity) {
    func_801A6CFC_task *task = (func_801A6CFC_task *)entity;

    task->unk56 = -128 - (rand() & 0xFF);
    task->unk8C = (rand() & 0x7F) - 64;
    task->unk8E = (rand() & 0x7F) - 64;
    task->unk29++;
}

static void func_801A6F10(EffectEntity *entity) {
    func_801A6CFC_task *task = (func_801A6CFC_task *)entity;

    task->unk44 = (task->unk44 + task->unk8C) & 0xFFF;
    task->unk46 = (task->unk46 + task->unk8E) & 0xFFF;
    task->unk56 += 64;
    task->unk1C.vy += task->unk56;
    if (task->unk1C.vy >= 0) {
        D_801B1718--;
        task->unk26 |= EFFECT_FLAG_STOP;
        task->unk29++;
    }
}

static void func_801A6F90(EffectEntity *entity) {
}

static s32 func_801A6F98(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A6EAC, func_801A6F10, func_801A6F90 };

    handlers[entity->pc](entity);
    func_801A6CFC(entity);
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

static void func_801A7040(func_801A6CFC_task *arg0, D_801B177C_entry *arg1, s16 arg2, s16 arg3) {
    arg0->unk5C[arg2].vx = (arg0->unk1C.vx - arg1->unk00[arg3].vx) * (rand() % 3584 + 0x200) / 4096;
    arg0->unk5C[arg2].vz = (arg0->unk1C.vz - arg1->unk00[arg3].vz) * (rand() % 3584 + 0x200) / 4096;
    arg0->unk5C[arg2].vy = arg0->unk1C.vy - arg1->unk00[arg3].vy;
    arg0->unk5C[arg2 + 3].vx = arg0->unk5C[arg2].vx * (rand() % 3584 + 0x200) / 4096;
    arg0->unk5C[arg2 + 3].vz = arg0->unk5C[arg2].vz * (rand() % 3584 + 0x200) / 4096;
    arg0->unk5C[arg2 + 3].vy = arg0->unk5C[arg2].vy + rand() % 768 + 0x80;
    arg0->unk94[arg2] = arg0->unk94[arg2 + 3] = arg1->unk64[arg3];
    arg0->unk9A[arg2] = arg0->unk9A[arg2 + 3] = arg1->unk69[arg3];
}

void func_801A729C(void) {
    EffectEntity *owner = D_801B1714;
    D_801B177C_entry *cell;
    func_801A6CFC_task *task;
    SVECTOR pos;
    s16 found;
    s16 a;
    s16 b;
    s16 c;

    cell = &D_801B177C[(s16)(rand() % D_801B182E)];
    found = 1;
    switch (cell->unk6E) {
    case 1:
        a = 0;
        b = 1;
        c = 3;
        break;
    case 2:
        a = 0;
        b = 1;
        c = 4;
        break;
    default:
        found = a = b = c = 0;
        break;
    }
    if (found != 1) {
        return;
    }
    pos.vx = (cell->unk00[a].vx + cell->unk00[b].vx + cell->unk00[c].vx) / 3;
    pos.vy = (cell->unk00[a].vy + cell->unk00[b].vy + cell->unk00[c].vy) / 3;
    pos.vz = (cell->unk00[a].vz + cell->unk00[b].vz + cell->unk00[c].vz) / 3;
    if (pos.vx > D_801B1836 && pos.vx < D_801B1838 && pos.vz > D_801B183A && pos.vz < D_801B183C) {
        D_801B1718++;
        task = effectSpawnTask(&D_801B1704, func_801A6F98, sizeof(func_801A6CFC_task), owner);
        task->unk1C = pos;
        func_801A7040(task, cell, 0, a);
        func_801A7040(task, cell, 1, b);
        func_801A7040(task, cell, 2, c);
        task->unkA0 = cell->unk30;
        task->unkA2 = cell->unk32;
        task->unkA4.word = cell->unk28.word;
        task->unkA8.word = cell->unk2C.word;
        task->unkA8.cv.cd = cell->unk28.cv.cd;
        task->unkAC.word = cell->unk2C.word;
        task->unk1C.vy = D_801B1784[func_801A34F0(task->unk1C.vx, task->unk1C.vz)].unk2;
    }
}

static void func_801A758C(EffectEntity *entity) {
    func_801A7644_task *task = (func_801A7644_task *)entity;

    task->unk4C = &D_801AB1AC;
    task->unk52 = 15;
    task->unkA0.pad = -((rand() & 0xF) + 8);
    task->unk29++;
}

static void func_801A75E4(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        D_801B171A--;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A763C(EffectEntity *entity) {
}

static s32 func_801A7644(func_801A7644_task *task) {
    EffectHandler handlers[3] = { func_801A758C, func_801A75E4, func_801A763C };
    s32 i;

    handlers[task->unk29]((EffectEntity *)task);
    task->unkA0.vy += task->unkA0.pad;
    task->unkA0.vy -= task->unkA0.vy / 8;
    for (i = 0; i < 6; i++) {
        if (task->unk58[i].unk8 == 1) {
            task->unk58[i].unk0.vy += task->unkA0.vy;
            task->unk1C = task->unk58[i].unk0;
            effectDrawSprite((EffectEntity *)task);
        }
    }
    task->unk24++;
    if (task->unk26 & EFFECT_FLAG_STOP) {
        if (task->unk28 != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)task);
        return 2;
    }
    return 0;
}

static void func_801A7794(EffectEntity *entity) {
    func_801A7644_task *task = (func_801A7644_task *)entity;

    task->unk4C = &D_801AB068;
    task->unk52 = 11;
    task->unkA0.vy = -100 - (rand() & 0x7F);
    task->unkA0.pad = (rand() & 7) + 6;
    task->unkA0.vx = (rand() & 0x7F) - 64;
    task->unkA0.vz = (rand() & 0x7F) - 64;
    task->unk29++;
}

static void func_801A781C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        D_801B171C--;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A7874(EffectEntity *entity) {
}

static s32 func_801A787C(func_801A7644_task *task) {
    EffectHandler handlers[3] = { func_801A7794, func_801A781C, func_801A7874 };
    s32 i;

    handlers[task->unk29]((EffectEntity *)task);
    task->unkA0.vy += task->unkA0.pad;
    for (i = 0; i < 6; i++) {
        if (task->unk58[i].unk8 == 1) {
            task->unk58[i].unk0.vx += task->unkA0.vx;
            task->unk58[i].unk0.vy += task->unkA0.vy;
            task->unk58[i].unk0.vz += task->unkA0.vz;
            task->unk1C = task->unk58[i].unk0;
            effectDrawSprite((EffectEntity *)task);
        }
    }
    task->unk24++;
    if (task->unk26 & EFFECT_FLAG_STOP) {
        if (task->unk28 != 0) {
            return 0;
        }
        effectReleaseWait((EffectEntity *)task);
        return 2;
    }
    return 0;
}

static s32 func_801A79D0(SVECTOR *arg0) {
    D_801B177C_entry *cell;
    s16 found;
    s16 a;
    s16 b;
    s16 c;
    s32 i;

    for (i = 0; i < 8; i++) {
        cell = &D_801B177C[(s16)(rand() % D_801B182E)];
        found = 1;
        switch (cell->unk6E) {
        case 1:
            a = 0;
            b = 1;
            c = 3;
            break;
        case 2:
            a = 0;
            b = 1;
            c = 4;
            break;
        default:
            found = a = b = c = 0;
            break;
        }
        if (found == 1) {
            arg0->vx = (cell->unk00[a].vx + cell->unk00[b].vx + cell->unk00[c].vx) / 3;
            arg0->vy = (cell->unk00[a].vy + cell->unk00[b].vy + cell->unk00[c].vy) / 3;
            arg0->vz = (cell->unk00[a].vz + cell->unk00[b].vz + cell->unk00[c].vz) / 3;
            if (arg0->vx < D_801B1836 || arg0->vx > D_801B1838 || arg0->vz < D_801B183A || arg0->vz > D_801B183C) {
                found = 0;
            }
            if (found == 1) {
                arg0->vx += (rand() & 0x7FF) - 0x400;
                arg0->vz += (rand() & 0x7FF) - 0x400;
                return 1;
            }
        }
    }
    return found;
}

void func_801A7C1C(s32 arg0) {
    EffectEntity *owner = D_801B1714;
    func_801A7644_task *task;
    SVECTOR pos;
    s32 found;
    s32 next;
    s32 i;

    found = func_801A79D0(&pos);
    if (found == 1) {
        D_801B171A++;
        task = effectSpawnTask(&D_801AFB74, func_801A7644, sizeof(func_801A7644_task), owner);
        task->unk58[0].unk0 = pos;
        task->unk58[0].unk0.vy = D_801B1784[func_801A34F0(pos.vx, pos.vz)].unk2;
        task->unk58[0].unk8 = found;
        for (i = 1; i < arg0; i++) {
            next = func_801A79D0(&pos);
            if (next == 1) {
                task->unk58[i].unk0 = pos;
                task->unk58[i].unk0.vy = D_801B1784[func_801A34F0(pos.vx, pos.vz)].unk2;
                task->unk58[i].unk0.vy += (rand() & 0x3FF) - 0x200;
                task->unk58[i].unk8 = next;
            }
        }
    }
}

void func_801A7D94(void) {
    EffectEntity *owner = D_801B1714;
    func_801A7644_task *task;
    SVECTOR pos;
    s32 found;
    s32 next;
    s32 i;

    found = func_801A79D0(&pos);
    if (found == 1) {
        D_801B171C++;
        task = effectSpawnTask(&D_801AFB74, func_801A787C, sizeof(func_801A7644_task), owner);
        task->unk58[0].unk0 = pos;
        task->unk58[0].unk0.vy = D_801B1784[func_801A34F0(pos.vx, pos.vz)].unk2;
        task->unk58[0].unk8 = found;
        for (i = 1; i < 6; i++) {
            next = func_801A79D0(&pos);
            if (next == 1) {
                task->unk58[i].unk0 = pos;
                task->unk58[i].unk0.vy = D_801B1784[func_801A34F0(pos.vx, pos.vz)].unk2;
                task->unk58[i].unk0.vy -= rand() & 0x3FF;
                task->unk58[i].unk8 = next;
            }
        }
    }
}

static void func_801A7EFC(EffectEntity *entity) {
    func_801A7644_task *task = (func_801A7644_task *)entity;

    task->unk4C = &D_801AAF24;
    task->unk52 = 11;
    task->unkA0.vy = -48 - (rand() & 0xFF);
    task->unkA0.vx = (rand() & 0x7F) - 64;
    task->unkA0.vz = (rand() & 0x7F) - 64;
    task->unk29++;
}

static void func_801A7F74(EffectEntity *entity) {
    ((func_801A7644_task *)entity)->unkA0.vy -= ((func_801A7644_task *)entity)->unkA0.vy / 16;
    ((func_801A7644_task *)entity)->unk1C.vx += ((func_801A7644_task *)entity)->unkA0.vx;
    ((func_801A7644_task *)entity)->unk1C.vy += ((func_801A7644_task *)entity)->unkA0.vy;
    ((func_801A7644_task *)entity)->unk1C.vz += ((func_801A7644_task *)entity)->unkA0.vz;
    if (effectStepCounter(entity) != 0) {
        D_801B171E--;
        (*((func_801A7644_task *)entity)->unkA8)--;
        ((func_801A7644_task *)entity)->unk26 |= EFFECT_FLAG_STOP;
        ((func_801A7644_task *)entity)->unk29++;
    }
}

static void func_801A8030(EffectEntity *entity) {
}

static s32 func_801A8038(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A7EFC, func_801A7F74, func_801A8030 };

    handlers[entity->pc](entity);
    effectDrawSprite(entity);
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

void func_801A80E0(SVECTOR *arg0, SVECTOR *arg1, u8 *arg2) {
    EffectEntity *owner = D_801B1714;
    func_801A7644_task *task;

    if (*arg2 == 0 && D_801B182A < 12 && (rand() & 3) == 0) {
        D_801B171E++;
        arg2++;
        task = effectSpawnTask(&D_801AFB74, func_801A8038, sizeof(func_801A7644_task), owner);
        task->unk1C.vx = (arg0->vx + arg1->vx) / 2;
        task->unk1C.vy = (arg0->vy + arg1->vy) / 2 - (rand() & 0x1FF);
        task->unk1C.vz = (arg0->vz + arg1->vz) / 2;
        task->unkA8 = arg2;
    }
}

void func_801A81F4(void) {
}

static void func_801A81FC(void) {
    func_801A81FC_entry *entries;
    MATRIX m;
    MATRIX screen;
    func_800BB1B4_arg1 *work;
    s16 level;

    effectMatrixIdentity(&m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    CompMatrix(&D_800F02C8, &m, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    work = func_800B3698(sizeof(func_800BB1B4_arg1));
    entries = (func_801A81FC_entry *)D_800EF738;
    work->unk18 = 320;
    work->unk14 = 0;
    work->unk16 = 0;
    work->unk1A = 216;
    level = entries[1].unk00.half.level;
    *(s32 *)&work->unk1C.cv = entries[1].unk28;
    work->unk20 = -1;
    work->unk24 = level;
    work->unk04 = (func_800BB368_out *)D_800F085C;
    work->unk10 = D_800FA4FC;
    func_800BCF6C(&entries[1].unk14, &entries[1].unk14.unk00C, 0);
    g_effectPrimCursor = func_801A5CA8(&entries[1].mesh, work, g_effectPrimCursor);
    func_800B36B8(sizeof(func_800BB1B4_arg1));
}

void func_801A82EC(void) {
}

static void func_801A82F4(void) {
    BattleEffectSlot *slot;
    D_801B18B4_entry *saved = D_801B18B4;
    s32 i;

    for (i = 0, slot = D_800EF2D0; i < D_800EF2D0_COUNT; i++, slot++) {
        saved->unk00 = *(SVECTOR *)&slot->unkC;
        saved->unk08 = slot->pos;
        saved->unk10 = 0;
        saved->unk12 = 0;
        saved++;
    }
}

static inline s32 func_801A8378_inner(EffectEntity *entity, BattleEffectSlot *slot) {
    s32 i;
    s32 result = 0;

    for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
        if (slot == &D_800EF2D0[entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0]) {
            result = 1;
            break;
        }
    }
    return result;
}

static void func_801A8378(EffectEntity *entity, BattleEffectSlot *slot, s32 arg2) {
    D_801B18B4_entry *saved = &D_801B18B4[arg2];
    s16 height;
    s16 tile;
    s16 found;

    tile = func_801A34F0(saved->unk08.vx, saved->unk08.vz);
    height = D_801B1784[tile].unk2;
    switch (saved->unk10) {
    case 0:
        if (slot->pos.vy >= height) {
            slot->pos.vy = height;
            slot->unkC = saved->unk00.vx + (rand() & 0x7F) - 64;
            slot->facing = saved->unk00.vy + (rand() & 0x7F) - 64;
            slot->unk10 = saved->unk00.vz + (rand() & 0x7F) - 64;
            slot->pos.vx = saved->unk08.vx + (rand() & 0x7F) - 64;
            slot->pos.vz = saved->unk08.vz + (rand() & 0x7F) - 64;
        } else {
            saved->unk12 = -48;
            *(SVECTOR *)&slot->unkC = saved->unk00;
            slot->pos.vx = saved->unk08.vx;
            slot->pos.vz = saved->unk08.vz;
            saved->unk10++;
        }
        break;
    case 1:
        saved->unk12 += 48;
        slot->pos.vy += saved->unk12;
        if (slot->pos.vy >= height) {
            saved->unk12 = 0;
            slot->pos.vy = height;
            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                found = func_801A8378_inner(entity, slot);
                if (found == 1) {
                    if (rand() & 1) {
                        if (!(slot->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK02)) {
                            func_800C2BD0(slot, 4);
                        }
                    } else {
                        if (!(slot->unk8 & BATTLE_SLOT_UNK8_FLAG_UNK02)) {
                            func_800C2BD0(slot, 5);
                        }
                    }
                }
            }
            saved->unk10--;
        }
        break;
    }
}

static void func_801A8624(void) {
    BattleEffectSlot *slot;
    D_801B18B4_entry *saved = D_801B18B4;
    s32 i;

    for (i = 0, slot = D_800EF2D0; i < D_800EF2D0_COUNT; i++, slot++) {
        *(SVECTOR *)&slot->unkC = saved->unk00;
        slot->pos = saved->unk08;
        saved++;
    }
}

static void func_801A8698(EffectEntity *entity) {
    func_801A6538(entity);
    entity->pc++;
}

static void func_801A86D0(EffectEntity *entity) {
    func_801A81F4();
    func_801A81FC();
    entity->unk030.vx = 16;
    entity->pc++;
}

static void func_801A8714(EffectEntity *entity) {
    SVECTOR pos;

    func_801A81FC();
    entity->unk030.vx--;
    if (entity->unk030.vx < 0) {
        effectSlotAnchor1(entity, &pos);
        entity->pc++;
    }
}

static void func_801A8770(EffectEntity *entity) {
    BattleEffectSlot *slot;
    s32 i;

    slot = D_800EF2D0;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        D_801B1874[i] = slot->flags;
        slot++;
    }
    entity->pos.vx = 0;
    if (D_801B1720 != 0) {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags |= BATTLE_SLOT_FLAG_UNK800;
                slot->unk028.cv = D_800E3D10;
                slot->unk028.cv.cd = 2;
            }
            slot++;
        }
    } else {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags |= BATTLE_SLOT_FLAG_UNK800;
                slot->unk028.cv = D_800E3D10;
                slot->unk028.cv.cd = 2;
            }
            slot++;
        }
    }
    func_801A81FC();
    entity->pc++;
}

static void func_801A88E8(EffectEntity *entity) {
    BattleEffectSlot *slot;
    s32 i;

    entity->pos.vx += 0x200;
    if (entity->pos.vx >= 0x1000) {
        entity->pos.vx = 0x1000;
        D_801B1840 = 1;
        func_800C4764(D_801AA7B4, 0, 128);
        entity->pc++;
    }
    if (D_801B1720 != 0) {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->unk028.cv.r = D_800E3D10.r - D_800E3D10.r * entity->pos.vx / 4096;
                slot->unk028.cv.g = D_800E3D10.g - D_800E3D10.g * entity->pos.vx / 4096;
                slot->unk028.cv.b = D_800E3D10.b - D_800E3D10.b * entity->pos.vx / 4096;
                slot->unk02C.cv.r = D_800E3E80.r - D_800E3E80.r * entity->pos.vx / 4096;
                slot->unk02C.cv.g = D_800E3E80.g - D_800E3E80.g * entity->pos.vx / 4096;
                slot->unk02C.cv.b = D_800E3E80.b - D_800E3E80.b * entity->pos.vx / 4096;
            }
            slot++;
        }
    } else {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->unk028.cv.r = D_800E3D10.r - D_800E3D10.r * entity->pos.vx / 4096;
                slot->unk028.cv.g = D_800E3D10.g - D_800E3D10.g * entity->pos.vx / 4096;
                slot->unk028.cv.b = D_800E3D10.b - D_800E3D10.b * entity->pos.vx / 4096;
                slot->unk02C.cv.r = D_800E3E80.r - D_800E3E80.r * entity->pos.vx / 4096;
                slot->unk02C.cv.g = D_800E3E80.g - D_800E3E80.g * entity->pos.vx / 4096;
                slot->unk02C.cv.b = D_800E3E80.b - D_800E3E80.b * entity->pos.vx / 4096;
            }
            slot++;
        }
    }
    func_801A81FC();
}

static void func_801A8C38(EffectEntity *entity) {
    BattleEffectSlot *slot;
    s32 i;

    if (D_801B1720 != 0) {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
            slot++;
        }
    } else {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
            slot++;
        }
    }
    if (D_801B1720 != 0) {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags |= BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK20;
            }
            slot++;
        }
    } else {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags |= BATTLE_SLOT_FLAG_UNK1000 | BATTLE_SLOT_FLAG_UNK20;
            }
            slot++;
        }
    }
    entity->pc++;
    func_801A81FC();
}

static void func_801A8DC0(EffectEntity *entity) {
    if (D_801B1826 == 5) {
        func_801A82F4();
        func_800C4764(D_801AA8F4, 1, 128);
        entity->pc++;
    }
    func_801A81FC();
}

static void func_801A8E28(EffectEntity *entity) {
    BattleEffectSlot *slot;
    s32 i;

    if (D_801B1720 != 0) {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                func_801A8378(entity, slot, i);
            }
            slot++;
        }
    } else {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                func_801A8378(entity, slot, i + 3);
            }
            slot++;
        }
    }
    func_801A81FC();
    if (D_801B1826 == 7) {
        func_801A8624();
        func_801A82EC();
        entity->pc++;
    }
}

static void func_801A8F44(EffectEntity *entity) {
    BattleEffectSlot *slot;
    s32 i;

    entity->pos.vx = 0x1000;
    if (D_801B1720 != 0) {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                // The original has i here, not i + 3.
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04;
            }
            slot++;
        }
    } else {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04;
            }
            slot++;
        }
    }
    if (D_801B1720 != 0) {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK1000;
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK20;
            }
            slot++;
        }
    } else {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                // The original has i here, not i + 3.
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK1000;
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK20;
            }
            slot++;
        }
    }
    entity->pc++;
}

static void func_801A9154(EffectEntity *entity) {
    BattleEffectSlot *slot;
    s32 i;

    entity->pos.vx -= 0x100;
    if (entity->pos.vx <= 0) {
        entity->pos.vx = 0;
        entity->pc++;
    }
    if (D_801B1720 != 0) {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->unk028.cv.r = D_800E3D10.r - D_800E3D10.r * entity->pos.vx / 4096;
                slot->unk028.cv.g = D_800E3D10.g - D_800E3D10.g * entity->pos.vx / 4096;
                slot->unk028.cv.b = D_800E3D10.b - D_800E3D10.b * entity->pos.vx / 4096;
                slot->unk02C.cv.r = D_800E3E80.r - D_800E3E80.r * entity->pos.vx / 4096;
                slot->unk02C.cv.g = D_800E3E80.g - D_800E3E80.g * entity->pos.vx / 4096;
                slot->unk02C.cv.b = D_800E3E80.b - D_800E3E80.b * entity->pos.vx / 4096;
            }
            slot++;
        }
    } else {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->unk028.cv.r = D_800E3D10.r - D_800E3D10.r * entity->pos.vx / 4096;
                slot->unk028.cv.g = D_800E3D10.g - D_800E3D10.g * entity->pos.vx / 4096;
                slot->unk028.cv.b = D_800E3D10.b - D_800E3D10.b * entity->pos.vx / 4096;
                slot->unk02C.cv.r = D_800E3E80.r - D_800E3E80.r * entity->pos.vx / 4096;
                slot->unk02C.cv.g = D_800E3E80.g - D_800E3E80.g * entity->pos.vx / 4096;
                slot->unk02C.cv.b = D_800E3E80.b - D_800E3E80.b * entity->pos.vx / 4096;
            }
            slot++;
        }
    }
}

static void func_801A9450(EffectEntity *entity) {
    BattleEffectSlot *slot;
    s32 i;

    if (D_801B1720 != 0) {
        slot = &D_800EF2D0[3];
        for (i = 0; i < 4; i++) {
            if (!(D_801B1874[i + 3] & BATTLE_SLOT_FLAG_UNK04)) {
                // The original has i here, not i + 3.
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK800;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK800;
                slot->unk028.cv = D_800E3D10;
                slot->unk02C.cv = D_800E3E80;
            }
            slot++;
        }
    } else {
        slot = D_800EF2D0;
        for (i = 0; i < 3; i++) {
            if (!(D_801B1874[i] & BATTLE_SLOT_FLAG_UNK04)) {
                slot->flags &= ~BATTLE_SLOT_FLAG_UNK800;
                slot->flags |= D_801B1874[i] & BATTLE_SLOT_FLAG_UNK800;
                slot->unk028.cv = D_800E3D10;
                slot->unk02C.cv = D_800E3E80;
            }
            slot++;
        }
    }
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

static void func_801A95D4(EffectEntity *entity) {
}

static s32 func_801A95DC(EffectEntity *entity) {
    EffectHandler handlers[12] = {
        func_801A8698, func_801A86D0, func_801A8714, func_801A8770, func_801A88E8, func_801A8C38,
        func_801A8DC0, func_801A8E28, func_801A8F44, func_801A9154, func_801A9450, func_801A95D4
    };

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

static void func_801A9698(EffectEntity *entity) {
    if (entity->unk024 >= 3) {
        entity->pc++;
    }
}

static void func_801A96C4(EffectEntity *entity) {
    if (D_801AB358[entity->unk024] == 127) {
        entity->pc++;
    } else {
        D_800F02C2 = D_801AB358[entity->unk024];
    }
}

static void func_801A9710(EffectEntity *entity) {
    if (D_801B1826 == 5) {
        entity->pc++;
    }
}

static void func_801A973C(EffectEntity *entity) {
    D_800F02C2 = D_801AB384[entity->unk024 & 0xF];
    if (D_801B1826 == 7) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A9794(EffectEntity *entity) {
}

static s32 func_801A979C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9698, func_801A96C4, func_801A9710,
                                  func_801A973C, func_801A9794 };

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

static void func_801A984C(EffectEntity *entity) {
    func_800C4764(D_801AA7B4, 0, 128);
    entity->pc++;
}

static void func_801A9894(EffectEntity *entity) {
    if (entity->unk024 >= 48) {
        func_800C4764(D_801AA8F4, 1, 128);
        entity->pc++;
    }
}

static void func_801A98EC(EffectEntity *entity) {
    // The match needs the frame read through a pointer.
    s16 *frame = &entity->unk024;

    D_800F02C2 = D_801AB384[*frame & 0xF];
    if (*frame >= 96) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A9944(EffectEntity *entity) {
}

static s32 func_801A994C(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801A984C, func_801A9894, func_801A98EC,
                                  func_801A9944 };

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

static void func_801A99F8(EffectEntity *entity) {
    func_801A81FC_entry *entries = (func_801A81FC_entry *)D_800EF738;
    s32 drawn = 0;

    if (entries[1].unk00.word & FUNC_801A81FC_ENTRY_FLAG_100) {
        drawn = *entries[1].mesh.parts != 0;
    }
    if (drawn == 1) {
        effectSpawnTask(&D_801AB834, func_801A95DC, 0x34, entity);
        effectSpawnTask(&D_801AB834, func_801A979C, 0x34, entity);
    } else {
        effectSpawnTask(&D_801AB834, func_801A994C, 0x34, entity);
    }
    entity->pc++;
}

static void func_801A9AB8(EffectEntity *entity) {
    s32 i;

    if (entity->wait == 0) {
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[i]);
        }
        entity->unk010->unk063 = 0;
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A9BA4(EffectEntity *entity) {
}

static s32 func_801A9BAC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A99F8, func_801A9AB8, func_801A9BA4 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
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

static void func_801A9C5C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9C70(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801AB614, func_801A9BAC, 0x58, entity);
    entity->pc++;
}

static void func_801A9CC8(EffectEntity *entity) {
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

static void func_801A9D18(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

static void func_801A9D48(EffectEntity *entity) {
}

s32 func_801A9D50(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9C5C, func_801A9C70, func_801A9CC8, func_801A9D18,
                                  func_801A9D48 };

    if (entity->unk05C & EFFECT_ENTITY_UNK05C_FLAG_1) {
        g_effectPrimCursor = D_801AB3BC;
    } else {
        g_effectPrimCursor = D_801AB3C0;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = func_800B2B68(&D_801AB614);
    entity->unk05E += func_800B2B68(&D_801AB834);
    entity->unk05E += func_800B2B68(&D_801AFB74);
    entity->unk05E += func_800B2B68(&D_801B1704);
    entity->unk05C++;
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
