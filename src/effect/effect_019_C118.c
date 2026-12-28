/**
 * @file effect_019_C118.c
 * @brief Raldo Ball
 */
#include "common.h"
#include "effect/effect_019_C118.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/common.h"
#include "effect/lib/step.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/effect_019.h"
#include "effect/effect_019_1C38.h"
#include "peripherals/gamepad.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"

#define EFFECT_FRAME_ODD 0x1

#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
} func_801AD038_vertex; /* 0x14 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24[4];
    /** 0x34 */ SVECTOR unk34;
    /** 0x3C */ u8 pad3C[0x4C - 0x3C];
    /** 0x4C */ SVECTOR unk4C;
    /** 0x54 */ SVECTOR unk54;
    /** 0x5C */ SVECTOR unk5C;
    /** 0x64 */ u8 pad64[0x78 - 0x64];
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ u32 unk90;
    /** 0x94 */ u32 unk94;
    /** 0x98 */ u32 unk98;
    /** 0x9C */ u16 unk9C;
    /** 0x9E */ u16 unk9E;
    /** 0xA0 */ s16 unkA0;
    /** 0xA2 */ s16 unkA2;
    /** 0xA4 */ s16 unkA4;
    /** 0xA6 */ s16 unkA6;
} func_801AD038_scratch; /* 0xA8 */

// The task keeps four of each of these from 0x6C on, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x6C];
    /** 0x6C */ SVECTOR unk6C[4];
    /** 0x8C */ SVECTOR unk8C[4];
    /** 0xAC */ s16 unkAC[4];
    /** 0xB4 */ u8 padB4[0xB8 - 0xB4];
} func_801AC73C_arg0; /* 0xB8 */

// The task of func_801A22A0 keeps a pointer at 0x34, where EffectEntity has a vector.
typedef struct {
    /** 0x00 */ u8 pad0[0x34];
    /** 0x34 */ EffectTintStep *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u8 pad3A[0x40 - 0x3A];
} func_801AE0EC_task; /* 0x40 */

// effect_params.h includes this file's header, so the header can't use a type of particle.h.
extern EffectPoseTables D_801E2404;

void func_801AC2CC(SVECTOR *arg0);

static s32 func_801AEC84(EffectEntity *entity);

void func_801ACE7C(EffectEntity *entity);

void func_801ACB20(EffectEntity *entity);

void func_801AEC7C(EffectEntity *entity);

void func_801AEC54(EffectEntity *entity);

void func_801AEC14(EffectEntity *entity);

void func_801AEB94(EffectEntity *entity);

void func_801AEB40(EffectEntity *entity);

void func_801AC224(EffectEntity *entity);

void func_801AC1DC(EffectEntity *entity);

void func_801AC118(EffectEntity *entity);

void func_801ADE30(EffectEntity *entity, D_801E2340_Struct *arg1);

void func_801AC118(EffectEntity *entity) {
    EffectDrawScript *script = (EffectDrawScript *)entity;
    SVECTOR pos;

    if (entity->unk024 >= script->stopFrame) {
        pos = D_800EF2D0[entity->unk02C].pos;
        pos.vy = -0x300;
        *(SVECTOR *)&script->unk290 = pos; // the three fields from unk290 on are the start of an SVECTOR
        effectDrawScriptStart(script);
        effectDrawScriptRun(script);
        entity->pc++;
    }
}

void func_801AC1DC(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AC224(EffectEntity *entity) {
}

static s32 func_801AC22C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AC118, func_801AC1DC, func_801AC224 };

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

void func_801AC2CC(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = g_effectPrimCursor;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    g_effectPrimCursor = line;
}

static void func_801AC45C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AC2CC(&pos);
}

void func_801AC494(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801D8834 >= 63) {
            D_801D8834 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801D8834 < 0) {
            D_801D8834 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801D8836 += 0x100;
        if (D_801D8836 > ONE) {
            D_801D8836 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801D8836 -= 0x100;
        if (D_801D8836 < 0) {
            D_801D8836 = 0;
        }
    }
    func_801AC45C(arg0, D_801D8834, D_801D8836);
}

static void func_801AC5A8(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801AF23C, sizeof(D_801AF23C_Struct));
    D_801AF23C->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801AF23C->unk0 = D_800EF2D0[entity->unk02C].pos;
    delta.vx = D_801AF23C->unk8.vx - D_801AF23C->unk0.vx;
    delta.vz = D_801AF23C->unk8.vz - D_801AF23C->unk0.vz;
    D_801AF23C->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

static void func_801AC6C0(EffectEntity *entity) {
    entity->unk04C = &D_801AF34C;
    entity->unk056 = -0x10;
    entity->unk052 = 9;
    entity->pc++;
}

static void func_801AC6EC(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AC734(EffectEntity *entity) {
}

static s32 func_801AC73C(EffectEntity *entity) {
    func_801AC73C_arg0 *arg0 = (func_801AC73C_arg0 *)entity;
    EffectHandler handlers[3] = { func_801AC6C0, func_801AC6EC, func_801AC734 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        entity->pos = arg0->unk6C[i];
        func_801A5AD8(entity);
        arg0->unk8C[i].vy += arg0->unkAC[i];
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 4;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 4;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 4;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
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

static void func_801AC8F0(EffectEntity *entity) {
    entity->unk04C = &D_801AF45C;
    entity->unk056 = -0x10;
    entity->unk052 = 11;
    entity->pc++;
}

static void func_801AC91C(EffectEntity *entity) {
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
}

void func_801AC964(EffectEntity *entity) {
}

static s32 func_801AC96C(EffectEntity *entity) {
    func_801AC73C_arg0 *arg0 = (func_801AC73C_arg0 *)entity;
    EffectHandler handlers[3] = { func_801AC8F0, func_801AC91C, func_801AC964 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < 4; i++) {
        entity->pos = arg0->unk6C[i];
        func_801A5AD8(entity);
        arg0->unk8C[i].vy += arg0->unkAC[i];
        arg0->unk8C[i].vx -= arg0->unk8C[i].vx / 4;
        arg0->unk8C[i].vy -= arg0->unk8C[i].vy / 4;
        arg0->unk8C[i].vz -= arg0->unk8C[i].vz / 4;
        arg0->unk6C[i].vx += arg0->unk8C[i].vx / 16;
        arg0->unk6C[i].vy += arg0->unk8C[i].vy / 16;
        arg0->unk6C[i].vz += arg0->unk8C[i].vz / 16;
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

void func_801ACB20(EffectEntity *entity) {
    func_801AC73C_arg0 *task;
    s16 angle;
    s16 radius;
    s16 speed;
    s32 i;

    task = effectSpawnTask(&D_801DB580, func_801AC96C, sizeof(func_801AC73C_arg0), entity);
    for (i = 0; i < 4; i++) {
        angle = rand() % 4095;
        radius = (rand() & 0xFF) + 0x40;
        speed = (rand() & 0xFFF) + 0x100;
        task->unk6C[i] = entity->pos;
        task->unk6C[i].vx += rsin(angle) * radius / ONE;
        task->unk6C[i].vz += rcos(angle) * radius / ONE;
        task->unk8C[i].vx = rsin(angle) * speed / ONE;
        task->unk8C[i].vz = rcos(angle) * speed / ONE;
        task->unkAC[i] = -(rand() & 0x1F) - 0x30;
    }
    task = effectSpawnTask(&D_801DB580, func_801AC73C, sizeof(func_801AC73C_arg0), entity);
    for (i = 0; i < 4; i++) {
        angle = rand() % 4095;
        radius = (rand() & 0xFF) + 0x80;
        speed = (rand() & 0xFFF) + 0x800;
        task->unk6C[i] = entity->pos;
        task->unk6C[i].vx += rsin(angle) * radius / ONE;
        task->unk6C[i].vz += rcos(angle) * radius / ONE;
        task->unk8C[i].vx = rsin(angle) * speed / ONE;
        task->unk8C[i].vz = rcos(angle) * speed / ONE;
        task->unk8C[i].vy = -(rand() & 0xFFF) - 0x800;
        task->unkAC[i] = (rand() & 0x7F) + 0xF0;
    }
    if (entity->unk024 >= entity->unk0B6 - 1) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ACE7C(EffectEntity *entity) {
}

static s32 func_801ACE84(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801ACB20, func_801ACE7C };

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

static void func_801ACF1C(D_801E2340_Struct *arg0, s32 *arg1, EffectRenderPart *arg2, void *arg3,
                          BattleEffectSlot *arg4, s32 arg5) {
    effectZeroWords(arg0, sizeof(D_801E2340_Struct));
    arg0->unk60 = arg1;
    arg0->unk64 = arg2;
    arg0->unk68 = arg4;
    arg0->unk6C = &g_effectPrimCursor;
    arg0->unk70 = &g_effectPrimCursor;
    arg0->unkAC = arg5;
    arg2->unk004 = arg3;
    arg2->unk014 = 0;
    arg2->unk016 = 0;
    arg2->unk018 = 320;
    arg2->unk01A = 0;
    arg2->r = 128;
    arg2->g = 128;
    arg2->b = 128;
    arg2->unk020 = -1;
    arg2->unk024 = 0;
}

s32 func_801ACFD8(s32 arg0) {
    s32 root;
    s32 last;

    if (arg0 > 0) {
        root = arg0;
        do {
            last = root;
            root = (arg0 / last + last) >> 1;
        } while (root < last);
        return root;
    }
    return 0;
}

static void func_801AD038(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801E2340_Struct *arg3) {
    POLY_FT3 *ft3;
    func_801AD038_vertex *vbuf;
    EffectJoint *joints;
    u32 *parts;
    s32 count;
    BattleEffectSlot *slot;
    func_801AD038_scratch *s;
    s32 part;
    POLY_FT4 *ft4;

    parts = arg0->parts;
    ft3 = *arg3->unk6C;
    joints = arg0->skeleton->joints;
    vbuf = arg3->unk64->unk004;
    count = *parts++;
    slot = arg3->unk68;
    s = func_800B3698(sizeof(func_801AD038_scratch));

    s->unk9E = arg3->unkA4;
    s->unk9C = ONE - s->unk9E;
    s->unk5C = arg3->unk74;
    s->unkA0 = arg3->unkA6;
    s->unkA2 = arg3->unkA8;
    s->unkA4 = arg3->unkAA;
    s->unk98 = slot->unk07C;
    s->unk90 = slot->unk028.word & EFFECT_PRIM_RGB;
    s->unk94 = s->unk90 | EFFECT_PRIM_CODE(0x2C);
    s->unk90 |= EFFECT_PRIM_CODE(0x24);
    s->unk0 = arg3->unk0;
    if (arg3->unk9C.vx != 0) {
        effectMatrixRotX(&s->unk0, arg3->unk9C.vx);
    }
    if (arg3->unk9C.vz != 0) {
        effectMatrixRotZ(&s->unk0, arg3->unk9C.vz);
    }
    if (arg3->unk9C.vy != 0) {
        effectMatrixRotY(&s->unk0, arg3->unk9C.vy);
    }
    gte_SetColorMatrix(&s->unk0);
    gte_SetRotMatrix(&arg3->unk40);
    gte_SetTransMatrix(&arg3->unk40);
    for (part = 0; part < count; part++) {
        func_801AD038_vertex *vb = vbuf;
        s16 *stream = (s16 *)((u8 *)arg0->parts + *parts++);
        s16 *start = stream;
        s32 groups;
        s32 n;
        s32 tris;
        s32 quads;
        s32 g;
        s32 v;
        MATRIX *joint;
        EffectMeshTri *tri;
        EffectMeshQuad *quad;
        POLY_FT3 *ft;
        u32 *screen;

        if (!((s->unk98 >> part) & 1)) {
            continue;
        }
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            joint = &joints[*stream++].mtx;
            gte_SetLightMatrix(joint);
            gte_ldbkdir(joint->t[0], joint->t[1], joint->t[2]);
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->unk4C.vx = *stream++;
                s->unk4C.vy = *stream++;
                s->unk4C.vz = *stream++;
                gte_ldv0(&s->unk4C);
                gte_mvmva(1, 1, 0, 1, 0);
                gte_stsv(&s->unk4C);
                s->unk4C.vx -= s->unk5C.vx;
                s->unk4C.vy -= s->unk5C.vy;
                s->unk4C.vz -= s->unk5C.vz;
                s->unk54 = s->unk4C;
                VectorNormalSS(&s->unk4C, &s->unk4C);
                s->unk4C.vx = s->unk4C.vx * s->unkA0 / ONE;
                s->unk4C.vy = s->unk4C.vy * s->unkA2 / ONE;
                s->unk4C.vz = s->unk4C.vz * s->unkA4 / ONE;
                gte_lddp(s->unk9C);
                gte_ldsv(&s->unk54);
                gte_gpf1();
                gte_lddp(s->unk9E);
                gte_ldsv(&s->unk4C);
                gte_gpl1();
                gte_stsv(&s->unk4C);
                gte_ldv0(&s->unk4C);
                gte_mvmva(1, 2, 0, 3, 0);
                gte_stsv(&s->unk4C);
                s->unk4C.vx += s->unk5C.vx;
                s->unk4C.vy += s->unk5C.vy;
                s->unk4C.vz += s->unk5C.vz;
                vb->unk0 = s->unk4C;
                vb++;
            }
        }
        // the posed points are projected in a second pass over the same list
        stream = start;
        vb = vbuf;
        groups = *stream++;
        for (g = 0; g < groups; g++) {
            stream++;
            n = *stream++;
            for (v = 0; v < n; v++) {
                s->unk34 = vb->unk0;
                stream += 3;
                gte_ldv0(&s->unk34);
                gte_rtps();
                gte_stsxy(&vb->unk8);
                gte_stsz(&vb->unkC);
                vb++;
            }
        }
        // the faces begin on a word boundary after the points
        stream = (s16 *)(((u32)stream + 3) & ~3);
        tris = *stream++;
        quads = *stream++;
        stream += 4;
        tri = (EffectMeshTri *)stream;
        vb = vbuf;
        ft = ft3;
        for (g = 0; g < tris; g++) {
            s->unk80 = tri->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk84 = tri->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk88 = tri->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->unk24;
            s->unk24[0] = vb[s->unk80].unk8;
            screen[1] = vb[s->unk84].unk8;
            screen[2] = vb[s->unk88].unk8;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->unk7C);
            if (s->unk7C > 0) {
                ft->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft->x0 = s->unk24[0];
                *(u32 *)&ft->x1 = screen[1];
                *(u32 *)&ft->x2 = screen[2];
                *(u32 *)&ft->u0 = tri->uv0;
                *(u32 *)&ft->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&ft->u2 = tri->uv2;
                *(u32 *)&ft->r0 = s->unk90;
                if (tri->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft, 1);
                }
                s->unk78 = (vb[s->unk80].unkC + vb[s->unk84].unkC +
                          vb[s->unk88].unkC) / 3 >> arg2;
                addPrim(&arg1[s->unk78], ft);
                ft++;
            }
            tri++;
        }
        quad = (EffectMeshQuad *)tri;
        ft4 = (POLY_FT4 *)ft;
        for (g = 0; g < quads; g++) {
            s->unk80 = quad->idx0 & EFFECT_MESH_INDEX_MASK;
            s->unk84 = quad->idx1 & EFFECT_MESH_INDEX_MASK;
            s->unk88 = quad->idx2 & EFFECT_MESH_INDEX_MASK;
            screen = s->unk24;
            s->unk24[0] = vb[s->unk80].unk8;
            screen[1] = vb[s->unk84].unk8;
            screen[2] = vb[s->unk88].unk8;
            gte_ldsxy3(screen[0], screen[1], screen[2]);
            gte_nclip();
            gte_stopz(&s->unk7C);
            if (s->unk7C > 0) {
                s->unk8C = quad->idx3 & EFFECT_MESH_INDEX_MASK;
                screen[3] = vb[s->unk8C].unk8;
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->x0 = s->unk24[0];
                *(u32 *)&ft4->x1 = screen[1];
                *(u32 *)&ft4->x2 = screen[2];
                *(u32 *)&ft4->x3 = screen[3];
                *(u32 *)&ft4->u0 = quad->uv0;
                *(u32 *)&ft4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&ft4->u2 = quad->uv2;
                *(u16 *)&ft4->u3 = quad->uv3;
                *(u32 *)&ft4->r0 = s->unk94;
                if (quad->tpage & EFFECT_MESH_TPAGE_ABE) {
                    setSemiTrans(ft4, 1);
                }
                s->unk78 = (vb[s->unk80].unkC + vb[s->unk84].unkC +
                          vb[s->unk88].unkC + vb[s->unk8C].unkC) >> (arg2 + 2);
                addPrim(&arg1[s->unk78], ft4);
                ft4++;
            }
            quad++;
        }
        ft3 = (POLY_FT3 *)ft4;
    }
    *arg3->unk6C = ft3;
    func_800B36B8(sizeof(func_801AD038_scratch));
}

static void func_801ADB4C(D_801E2340_Struct *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unkAC];

    arg0->unk20 = slot->mtx;
    func_800BC420(&slot->unk060);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk20, &arg0->unk40);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk20.t);
    gte_rt();
    gte_stlvnl(arg0->unk40.t);
    *arg0->unk6C = (void *)func_800BC060(slot, &D_800FA5E8->ot[4095], 16, (s32)*arg0->unk6C);
    func_801AD038(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    if (slot->unk078 != NULL) {
        func_801AD038(slot->unk078->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(&slot->unk060);
}

void func_801ADDB8(EffectEntity *entity, s16 arg1) {
    D_801E2340_Struct *state = &D_801E2340;
    EffectEntity *task = effectSpawnTask(&D_801DB580, func_801ACE84, 0xB8, entity);

    task->unk0B6 = arg1;
    task->pos = state->unk7C;
    task->pos.vy = 0;
}

void func_801ADE30(EffectEntity *entity, D_801E2340_Struct *arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    SVECTOR pos;
    MATRIX mtx;

    mtx = slot->mtx;
    pos = slot->pos;
    slot->pos.vx = 0;
    slot->pos.vy = 0;
    slot->pos.vz = 0;
    effectMatrixIdentity(&slot->mtx);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &arg1->unk74);
    arg1->unk74.vx -= slot->pos.vx;
    arg1->unk74.vy -= slot->pos.vy;
    arg1->unk74.vz -= slot->pos.vz;
    slot->mtx = mtx;
    slot->pos = pos;
}

static void func_801ADFA4(EffectEntity *entity) {
    D_801E2340_Struct *state = &D_801E2340;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    func_801ACF1C(state, D_801DD500, &D_801DB590, D_801DB5C0, slot, entity->unk02C);
    state->unkB0 = slot->pos;
    state->unkB8 = *(SVECTOR *)&slot->unkC; // the slot's angles, which it has as separate fields
    slot->facing = D_801AF23C->unk4A;
    entity->pc++;
}

void func_801AE094(EffectEntity *entity) {
    if (entity->unk024 >= 0x1C) {
        func_800C4764(D_801AF240, 0, 0x80);
        entity->pc++;
    }
}

static void func_801AE0EC(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];
    D_801E2340_Struct *state = &D_801E2340;
    BattleEffectSlot *target;
    func_801AE0EC_task *task;

    entity->flags |= EFFECT_FLAG_UNK08;
    slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    func_801ADE30(entity, state);
    state->unkA6 = state->unkAA = state->unkA8 = 0x1C0;
    effectMatrixIdentity(&state->unk0);
    state->unk7C = slot->pos;
    state->unk7C.vy += state->unk74.vy;
    target = &D_800EF2D0[entity->unk02D];
    state->unk8C = state->unk7C;
    func_800B3960(target, FUNC_800B3960_UNK_F1, 0, &state->unk84);
    state->unk94.vy = -0x180;
    state->unkC2 = 0;
    func_801ADDB8(entity, 2);
    task = effectSpawnTask(&D_801D8C30, func_801A22A0, sizeof(func_801AE0EC_task), entity);
    task->unk34 = D_801D8838;
    task->unk38 = 9;
    entity->pc++;
}

static void func_801AE260(EffectEntity *entity) {
    D_801E2340_Struct *state = &D_801E2340;

    func_801ADE30(entity, state);
    state->unkA4 += 0x200;
    if (state->unkA4 >= ONE) {
        state->unkA4 = ONE;
    }
    state->unk9C.vx += 0x200;
    state->unk9C.vz &= 0xFFF;
    state->unkC0 += 0x200;
    if (state->unkC0 >= ONE) {
        state->unkC0 = ONE;
        D_801AF23C->unk48 = 1;
        state->unk94.vy = -0x260;
        entity->pc++;
    }
    state->unk7C.vx = state->unk8C.vx + (state->unk84.vx - state->unk8C.vx) * state->unkC0 / ONE;
    state->unk7C.vz = state->unk8C.vz + (state->unk84.vz - state->unk8C.vz) * state->unkC0 / ONE;
    state->unk94.vy += 0x80;
    state->unk7C.vy += state->unk94.vy;
    if (state->unk7C.vy >= state->unk74.vy) {
        state->unk7C.vy = state->unk74.vy;
        if (state->unkC2 == 0) {
            state->unkC2++;
        }
        func_801ADDB8(entity, 1);
    }
}

static void func_801AE3E4(EffectEntity *entity) {
    D_801E2340_Struct *state = &D_801E2340;

    func_801ADE30(entity, state);
    state->unk9C.vx -= 0x200;
    state->unk9C.vz &= 0xFFF;
    state->unkC0 -= 0x100;
    if (state->unkC0 <= 0) {
        state->unkC0 = 0;
        entity->pc++;
    }
    state->unk7C.vx = state->unk8C.vx + (state->unk84.vx - state->unk8C.vx) * state->unkC0 / ONE;
    state->unk7C.vz = state->unk8C.vz + (state->unk84.vz - state->unk8C.vz) * state->unkC0 / ONE;
    state->unk94.vy += 0x80;
    state->unk7C.vy += state->unk94.vy;
    if (state->unk7C.vy >= state->unk74.vy) {
        state->unk7C.vy = state->unk74.vy;
        if (state->unkC2 == 1) {
            state->unkC2++;
            state->unk94.vy = -0x180;
            func_801ADDB8(entity, 4);
        } else {
            if (state->unkC2 == 2) {
                state->unkC2++;
            }
            func_801ADDB8(entity, 1);
        }
    }
}

void func_801AE544(EffectEntity *entity) {
    func_801ADE30(entity, &D_801E2340);
    D_801E2340.unkA4 -= 0x300;
    if (D_801E2340.unkA4 <= 0) {
        D_801E2340.unkA4 = 0;
        entity->pc++;
    }
}

static void func_801AE5B0(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    entity->flags &= ~EFFECT_FLAG_UNK08;
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    slot->pos.vy = slot->unk024;
    slot->pos = D_801E2340.unkB0;
    entity->unk0B4 = 8;
    entity->pc++;
}

static void func_801AE634(EffectEntity *entity) {
    D_801E2340_Struct *state = &D_801E2340;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02C];

    entity->unk0B4--;
    if (entity->unk0B4 <= 0) {
        *(SVECTOR *)&slot->unkC = state->unkB8; // the slot's angles, which it has as separate fields
        entity->pc++;
    }
}

static void func_801AE6B0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE6CC(EffectEntity *entity) {
}

static s32 func_801AE6D4(EffectEntity *entity) {
    EffectHandler handlers[10] = {
        func_801ADFA4, func_801AE094, func_801AE0EC, func_801AE260, func_801AE3E4,
        func_801AE544, func_801AE5B0, func_801AE634, func_801AE6B0, func_801AE6CC
    };
    D_801E2340_Struct *state = &D_801E2340;
    BattleEffectSlot *slots = D_800EF2D0;
    BattleEffectSlot *slot;

    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK08) {
        slot = &slots[entity->unk02C];
        slot->pos.vx = state->unk7C.vx - state->unk74.vx;
        slot->mtx.t[0] = slot->pos.vx;
        slot->pos.vy = state->unk7C.vy - state->unk74.vy;
        slot->mtx.t[1] = slot->pos.vy;
        slot->pos.vz = state->unk7C.vz - state->unk74.vz;
        slot->mtx.t[2] = slot->pos.vz;
        func_801ADB4C(state);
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

static void func_801AE84C(EffectEntity *entity) {
    if (func_801A0224(1) != 0) {
        entity->pc++;
    }
}

static void func_801AE890(EffectEntity *entity) {
    if (func_801A02EC(1) != 0) {
        entity->pc++;
    }
}

static void func_801AE8D4(EffectEntity *entity) {
    if (D_801AF23C->unk46 >= 4) {
        entity->pc++;
    }
}

static void func_801AE90C(EffectEntity *entity) {
    if (D_801AF23C->unk46 >= 46) {
        entity->pc++;
    }
}

static void func_801AE944(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AE960(EffectEntity *entity) {
}

static s32 func_801AE968(EffectEntity *entity) {
    EffectHandler handlers[6] = { func_801AE84C, func_801AE890, func_801AE8D4, func_801AE90C,
                                  func_801AE944, func_801AE960 };

    func_801A0268(entity);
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

void func_801AEA28(EffectEntity *entity) {
}

void func_801AEA30(EffectEntity *entity) {
    BattleEffectSlot *slots;
    BattleEffectSlot *slot;
    EffectEntity *task;
    s32 i;

    if (D_801AF23C->unk40 == 1) {
        effectStartChildScript(entity, func_801AC22C, &D_801E2404, 28, 0, 4);
        slot = &D_800EF2D0[entity->unk02C];
        slots = D_800EF2D0;
        task = effectSpawnTask(&D_801DB580, func_801AE6D4, 0xB8, entity);
        for (i = 0; i < D_800EF2D0_COUNT; i++) {
            if ((slots[i].flags & BATTLE_SLOT_FLAG_UNK02) && slots[i].unk4 == 0x70 &&
                slots[i].pos.vx == slot->pos.vx && slots[i].pos.vy == slot->pos.vy &&
                slots[i].pos.vz == slot->pos.vz) {
                task->unk02C = i;
            }
        }
    }
}

void func_801AEB40(EffectEntity *entity) {
    func_801AC5A8(entity);
    effectSpawnTask(&D_801D89A0, func_801AE968, 0x48, entity);
    entity->pc++;
}

void func_801AEB94(EffectEntity *entity) {
    if (D_801AF23C->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801AEC14(EffectEntity *entity) {
    if (entity->wait == 0 || D_801AF23C->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AEC54(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEC7C(EffectEntity *entity) {
}

static s32 func_801AEC84(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AEB40, func_801AEB94, func_801AEC14,
                                  func_801AEC54, func_801AEC7C };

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

static void func_801AED44(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED58(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AED6C(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801D8850;
        D_801D8850 += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801D8850;
        D_801D8850 += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801AEDDC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D9180, func_801AEC84, 0x58, entity);
    entity->pc++;
}

static void func_801AEE34(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801AEE94(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEA8(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801AEED0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEE4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AEEF8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AEF14(EffectEntity *entity) {
}

s32 func_801AEF1C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AED44, func_801AED58, func_801AED6C, func_801AEDDC, func_801AEE34,
        func_801AEE94, func_801AEEA8, func_801AEED0, func_801AEEE4, func_801AEEF8,
        func_801AEF14
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        D_801D8F20 = D_801D8F28;
        D_801D8F24 = D_801D8F30;
    } else {
        D_801D8F20 = D_801D8F2C;
        D_801D8F24 = D_801D8F34;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801D9180);
    entity->unk05E += func_800B2B68(&D_801D89A0);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DB580);
    entity->unk05E += func_800B2B68(&D_801D8C30);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
