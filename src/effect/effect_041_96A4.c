/**
 * @file effect_041_96A4.c
 * @brief Dribble
 */
#include "common.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_041_96A4.h"
#include "effect/lib/common.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object12.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "effect/lib/rotz.h"
#include "effect/lib/step.h"
#include "effect/lib/sprite.h"
#include "effect/effect_041_0AE8.h"
#include "effect/effect_041_8E60.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

void func_801ABCD4(EffectEntity *entity);

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A97C0_vertex; /* 0x14 */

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
} func_801A97C0_scratch; /* 0xA8 */

// This task keeps eight points from 0x58 on, where EffectEntity has separate fields.
typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ u8 pad24[0x58 - 0x24];
    /** 0x58 */ SVECTOR unk58[8];
    /** 0x98 */ SVECTOR unk98[8];
    /** 0xD8 */ s16 unkD8;
    /** 0xDA */ u8 padDA[0xDC - 0xDA];
} func_801AA6BC_task; /* 0xDC */

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

void func_801ABA20(EffectEntity *entity);

static void func_801AB998(EffectEntity *entity);

static void func_801AB964(EffectEntity *entity);

void func_801AB8F0(EffectEntity *entity);

void func_801AB848(EffectEntity *entity);

static void func_801AB82C(EffectEntity *entity);

static void func_801AB7CC(EffectEntity *entity);

void func_801AA9A4(EffectEntity *entity);

static void func_801AA988(EffectEntity *entity);

void func_801AA7BC(EffectEntity *entity);

static s32 func_801AB850(EffectEntity *entity);

s32 func_801AB64C(EffectEntity *entity);

s32 func_801ABA28(EffectEntity *entity);

static void func_801A96A4(D_801E2BCC_Struct *arg0, s32 *arg1, EffectRenderPart *arg2, void *arg3, BattleEffectSlot *arg4,
                          s32 arg5) {
    effectZeroWords(arg0, sizeof(D_801E2BCC_Struct));
    arg0->unk60 = arg1;
    arg0->unk64 = arg2;
    arg0->unk68 = arg4;
    arg0->unk6C = &D_800FA5F0;
    arg0->unk70 = &D_800FA5F0;
    arg0->unkB0 = arg5;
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

static void func_801A96A4(D_801E2BCC_Struct *arg0, s32 *arg1, EffectRenderPart *arg2, void *arg3, BattleEffectSlot *arg4, s32 arg5);

static void func_801A97C0(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801E2BCC_Struct *arg3);

static void func_801AA2D4(D_801E2BCC_Struct *arg0);

static void func_801AA564(EffectEntity *entity);

static s32 func_801AA6BC(EffectEntity *entity);

static void func_801AAA4C(EffectEntity *entity, D_801E2BCC_Struct *arg1);

static void func_801AAA9C(EffectEntity *entity, D_801E2BCC_Struct *arg1);

static void func_801AAC24(EffectEntity *entity, D_801E2BCC_Struct *arg1);

static void func_801AAE50(EffectEntity *entity);

static void func_801AAF70(EffectEntity *entity);

static void func_801AAFE4(EffectEntity *entity);

static void func_801AB070(EffectEntity *entity);

static void func_801AB0D4(EffectEntity *entity);

static void func_801AB1D0(EffectEntity *entity);

static void func_801AB37C(EffectEntity *entity);

static void func_801AB3D4(EffectEntity *entity);

static void func_801AB4E0(EffectEntity *entity);

static void func_801AB5DC(EffectEntity *entity);

s32 func_801A9760(s32 arg0) {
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

static void func_801A97C0(EffectMesh *arg0, u32 *arg1, s32 arg2, D_801E2BCC_Struct *arg3) {
    POLY_FT3 *ft3;
    func_801A97C0_vertex *vbuf;
    EffectJoint *joints;
    u32 *parts;
    s32 count;
    BattleEffectSlot *slot;
    func_801A97C0_scratch *s;
    s32 part;
    POLY_FT4 *ft4;

    parts = arg0->parts;
    ft3 = *(POLY_FT3 **)arg3->unk6C;
    joints = arg0->skeleton->joints;
    vbuf = (func_801A97C0_vertex *)arg3->unk64->unk004;
    count = *parts++;
    slot = arg3->unk68;
    s = func_800B3698(sizeof(func_801A97C0_scratch));

    s->unk9E = arg3->unkA8;
    s->unk9C = ONE - s->unk9E;
    s->unk5C = arg3->unk74;
    s->unkA0 = arg3->unkAA;
    s->unkA2 = arg3->unkAC;
    s->unkA4 = arg3->unkAE;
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
        func_801A97C0_vertex *vb = vbuf;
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
        // Read the same vertices again and project them.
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
        // The address is rounded up as an integer; pointers are 32 bits wide here.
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
    *(POLY_FT3 **)arg3->unk6C = ft3;
    func_800B36B8(sizeof(func_801A97C0_scratch));
}

static void func_801AA2D4(D_801E2BCC_Struct *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unkB0];

    arg0->unk20 = slot->mtx;
    func_800BC420(&slot->unk060);
    gte_MulMatrix0(&D_800F02C8, &arg0->unk20, &arg0->unk40);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldlv0(arg0->unk20.t);
    gte_rt();
    gte_stlvnl(arg0->unk40.t);
    *arg0->unk6C = func_800BC060(slot, &D_800FA5E8->ot[4095], 16, *arg0->unk6C);
    func_801A97C0(slot->unk060.mesh, D_800FA5E8->ot, 4, arg0);
    if (slot->unk078 != NULL) {
        func_801A97C0(slot->unk078->mesh, D_800FA5E8->ot, 4, arg0);
    }
    func_800BC420(&slot->unk060);
}

static void func_801AA540(EffectEntity *entity) {
    entity->unk04C = &D_801AC350;
    entity->unk052 = 15;
    entity->pc++;
}

static void func_801AA564(EffectEntity *entity) {
    s32 i;

    for (i = 0; i < ((func_801AA6BC_task *)entity)->unkD8; i++) {
        ((func_801AA6BC_task *)entity)->unk98[i].vx -= ((func_801AA6BC_task *)entity)->unk98[i].vx * 0x300 / ONE;
        ((func_801AA6BC_task *)entity)->unk98[i].vy -= ((func_801AA6BC_task *)entity)->unk98[i].vy * 0x300 / ONE;
        ((func_801AA6BC_task *)entity)->unk98[i].vz -= ((func_801AA6BC_task *)entity)->unk98[i].vz * 0x300 / ONE;
        ((func_801AA6BC_task *)entity)->unk58[i].vx += ((func_801AA6BC_task *)entity)->unk98[i].vx / 16;
        ((func_801AA6BC_task *)entity)->unk58[i].vy += ((func_801AA6BC_task *)entity)->unk98[i].vy / 16;
        ((func_801AA6BC_task *)entity)->unk58[i].vz += ((func_801AA6BC_task *)entity)->unk98[i].vz / 16;
    }
    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801AA6B4(EffectEntity *entity) {
}

static s32 func_801AA6BC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AA540, func_801AA564, func_801AA6B4 };
    s32 i;

    handlers[entity->pc](entity);
    for (i = 0; i < ((func_801AA6BC_task *)entity)->unkD8; i++) {
        entity->pos = ((func_801AA6BC_task *)entity)->unk58[i];
        effectDrawSprite(entity);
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

void func_801AA7BC(EffectEntity *entity) {
    func_801AA6BC_task *task = effectSpawnTask(&D_801DBE0C, func_801AA6BC, sizeof(func_801AA6BC_task), entity);
    s16 angle;
    s32 distance;
    s16 speed;
    s32 i;

    task->unkD8 = 8;
    for (i = 0; i < task->unkD8; i++) {
        task->unk58[i] = entity->pos;
        if (entity->unk024 == 0) {
            angle = i * 0x200;
        } else {
            angle = i * 0x200 + 0x100;
        }
        distance = rand() & 0x1FF;
        task->unk1C.vx += rsin(angle) * distance / ONE;
        task->unk1C.vz += rcos(angle) * distance / ONE;
        speed = rand() & 0x7FF;
        speed += 0x400;
        task->unk98[i].vx = rsin(angle) * speed / ONE;
        task->unk98[i].vz = rcos(angle) * speed / ONE;
        task->unk98[i].vy = -(rand() & 0x3FF) - 0x80;
    }
    if (entity->unk024 > 0) {
        entity->pc++;
    }
}

static void func_801AA988(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AA9A4(EffectEntity *entity) {
}

static s32 func_801AA9AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AA7BC, func_801AA988, func_801AA9A4 };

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

static void func_801AAA4C(EffectEntity *entity, D_801E2BCC_Struct *arg1) {
    D_801DA0E4_Struct *entry;

    if (entity->unk024 < D_801DA0E4_COUNT) {
        entry = &D_801DA0E4[entity->unk024];
        arg1->unkAA = arg1->unkAE = 0x200 - entry->unk0;
        arg1->unkAC = entry->unk0;
    }
}

static void func_801AAA9C(EffectEntity *entity, D_801E2BCC_Struct *arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    SVECTOR pos;
    MATRIX mtx;

    mtx = slot->mtx;
    pos = slot->pos;
    slot->pos.vx = 0;
    slot->pos.vy = 0;
    slot->pos.vz = 0;
    effectMatrixIdentity(&slot->mtx);
    if (arg1->unkB4 == 1) {
        func_800B3960(slot, 240, 0, &arg1->unk74);
    } else {
        func_800B3960(slot, 241, 0, &arg1->unk74);
    }
    arg1->unk74.vx -= slot->pos.vx;
    arg1->unk74.vy -= slot->pos.vy;
    arg1->unk74.vz -= slot->pos.vz;
    slot->mtx = mtx;
    slot->pos = pos;
}

static void func_801AAC24(EffectEntity *entity, D_801E2BCC_Struct *arg1) {
    MATRIX m;
    SVECTOR offset;
    SVECTOR from;
    SVECTOR to;
    SVECTOR up;
    SVECTOR dir;
    BattleEffectSlot *slot = &D_800EF2D0[entity->animSet->slot];
    s16 y;

    if (entity->unk024 < 31) {
        func_800B3960(slot, 24, 0, &from);
        func_800B3960(slot, 21, 0, &to);
        up.vx = 0;
        up.vy = 0;
        up.vz = ONE;
        dir.vx = to.vx - from.vx;
        dir.vy = to.vy - from.vy;
        dir.vz = to.vz - from.vz;
        VectorNormalSS(&dir, &dir);
        func_801A0AE8(&arg1->unk0, &dir, &up);
    } else {
        effectMatrixIdentity(&arg1->unk0);
    }
    m = arg1->unk0;
    func_800B3960(slot, 24, 0, &arg1->unk7C);
    y = arg1->unk74.vy + 0x400;
    offset.vy = y + (arg1->unkAC - y) * arg1->unkA8 / ONE;
    offset.vx = 0;
    offset.vz = 0;
    if (arg1->unk9C.vz != 0) {
        effectMatrixRotZ(&m, arg1->unk9C.vz);
    }
    if (arg1->unk9C.vx != 0) {
        effectMatrixRotX(&m, arg1->unk9C.vx);
    }
    if (arg1->unk9C.vy != 0) {
        effectMatrixRotY(&m, arg1->unk9C.vy);
    }
    ApplyMatrixSV(&m, &offset, &offset);
    arg1->unk7C.vx += offset.vx;
    arg1->unk7C.vy += offset.vy;
    arg1->unk7C.vz += offset.vz;
}

static void func_801AAE50(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    func_801A96A4(state, D_801DDD8C, &D_801DBE1C, D_801DBE4C, slot, entity->unk02D);
    entity->flags |= EFFECT_FLAG_UNK08;
    slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    state->unk8C = slot->pos;
    if ((rand() & 0xFF) == 0) {
        state->unkB4 = 1;
        state->unk9C.vy = 0x800;
    }
    func_801AAA9C(entity, state);
    func_801AAA4C(entity, state);
    func_801AAC24(entity, state);
    entity->pc++;
}

static void func_801AAF70(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;

    func_801AAA9C(entity, state);
    if (entity->unk024 >= 19) {
        entity->pc++;
    }
    func_801AAA4C(entity, state);
    func_801AAC24(entity, state);
}

static void func_801AAFE4(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;

    func_801AAA9C(entity, state);
    state->unkA8 += 0x200;
    if (state->unkA8 >= ONE) {
        state->unkA8 = ONE;
        entity->pc++;
    }
    func_801AAA4C(entity, state);
    func_801AAC24(entity, state);
}

static void func_801AB070(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;

    func_801AAA9C(entity, state);
    func_801AAA4C(entity, state);
    func_801AAC24(entity, state);
    entity->pc++;
}

static void func_801AB0D4(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    func_801AAA9C(entity, state);
    if (entity->unk024 >= 51) {
        func_800C2AB0(slot, 6);
        state->unk94.vy = -0x200;
        state->unk94.vx = rsin(slot->facing) / 32;
        state->unk94.vz = rcos(slot->facing) / 32;
        state->unkB2 = 0;
        entity->pc++;
    }
    func_801AAA4C(entity, state);
    func_801AAC24(entity, state);
}

static void func_801AB1D0(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];
    EffectEntity *task;
    s32 step;

    func_801AAA9C(entity, state);
    step = state->unkB2;
    if (step <= 16) {
        state->unk9C.vx = -(step << 8) & 0xFFF;
        if (state->unkB4 == 1) {
            state->unk9C.vy = 0x800 - (step << 7);
        }
    }
    state->unkA8 -= 0x100;
    if (state->unkA8 <= 0) {
        state->unkA8 = 0;
    }
    state->unk7C.vx += state->unk94.vx;
    state->unk7C.vz += state->unk94.vz;
    state->unk94.vy += 48;
    state->unk7C.vy += state->unk94.vy;
    if (state->unk94.vy > 0 && state->unk7C.vy >= state->unk74.vy) {
        func_800C2AB0(slot, 6);
        state->unk7C.vy = state->unk74.vy;
        task = effectSpawnTask(&D_801DBE0C, func_801AA9AC, 0xDC, entity);
        task->pos = slot->pos;
        task->pos.vy = 0;
        func_800C4764(D_801AC2C4, 1, 0x80);
        entity->pc++;
    }
    state->unkB2++;
    func_801AAA4C(entity, state);
}

static void func_801AB37C(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    entity->flags &= ~EFFECT_FLAG_UNK08;
    slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    slot->pos.vy = slot->unk024;
    entity->pc++;
}

static void func_801AB3D4(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    state->unkA4 = slot->flags;
    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    if (slot->unk074->unk0 != 6) {
        func_800C2AB0(slot, 26);
        slot->facing = (slot->facing + 0x800) & 0xFFF;
        state->unk94.vx = (state->unk8C.vx - slot->pos.vx) / 10;
        state->unk94.vz = (state->unk8C.vz - slot->pos.vz) / 10;
        state->unkB2 = 10;
        entity->pc++;
    }
}

static void func_801AB4E0(EffectEntity *entity) {
    D_801E2BCC_Struct *state = &D_801E2BCC;
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    slot->pos.vx += state->unk94.vx;
    slot->pos.vz += state->unk94.vz;
    state->unkB2--;
    if (state->unkB2 <= 0) {
        func_800C2AB0(slot, slot->unk074->unk2);
        slot->pos = state->unk8C;
        slot->facing = (slot->facing + 0x800) & 0xFFF;
        entity->pc++;
    }
}

static void func_801AB5DC(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    slot->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
    slot->flags |= D_801E2BCC.unkA4 & BATTLE_SLOT_FLAG_UNK1000;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AB644(EffectEntity *entity) {
}

s32 func_801AB64C(EffectEntity *entity) {
    EffectHandler handlers[11] = { 
        func_801AAE50, func_801AAF70, func_801AAFE4, func_801AB070, func_801AB0D4, func_801AB1D0, func_801AB37C,
        func_801AB3D4, func_801AB4E0, func_801AB5DC, func_801AB644
     };
    D_801E2BCC_Struct *state = &D_801E2BCC;
    BattleEffectSlot *slots = D_800EF2D0;
    BattleEffectSlot *slot;

    handlers[entity->pc](entity);
    if (entity->flags & EFFECT_FLAG_UNK08) {
        slot = &slots[entity->unk02D];
        slot->pos.vx = state->unk7C.vx - state->unk74.vx;
        slot->mtx.t[0] = slot->pos.vx;
        slot->pos.vy = state->unk7C.vy - state->unk74.vy;
        slot->mtx.t[1] = slot->pos.vy;
        slot->pos.vz = state->unk7C.vz - state->unk74.vz;
        slot->mtx.t[2] = slot->pos.vz;
        func_801AA2D4(state);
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

static void func_801AB7CC(EffectEntity *entity) {
    if (entity->unk024 >= 0x8) {
        effectSpawnTask(&D_801DBE0C, func_801AB64C, 0xDC, entity);
        entity->pc++;
    }
}

static void func_801AB82C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AB848(EffectEntity *entity) {
}

static s32 func_801AB850(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AB7CC, func_801AB82C, func_801AB848 };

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

void func_801AB8F0(EffectEntity *entity) {
    effectStartChildScript(entity, func_801A9520, D_801ADFF0, 0xF, 0x2D, 0);
    effectSpawnTask(&D_801DBE0C, func_801AB850, 0xDC, entity);
    entity->pc++;
}

static void func_801AB964(EffectEntity *entity) {
    if (entity->unk024 == 116) {
        entity->unk010->unk063 = 0;
        entity->pc++;
    }
}

static void func_801AB998(EffectEntity *entity) {
    if (entity->unk024 >= 116) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801ABA20(EffectEntity *entity) {
}

s32 func_801ABA28(EffectEntity *entity) {
    EffectHandler handlers[4] = { func_801AB8F0, func_801AB964, func_801AB998,
                                  func_801ABA20 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    if (entity->unk024 == 17) {
        func_800C4764(D_801ABFA8, 0, 0x80);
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

static void func_801ABB04(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABB18(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABB2C(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801DA24C;
        D_801DA24C += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801DA24C;
        D_801DA24C += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801ABB9C(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801DACCC, func_801ABA28, 0x58, entity);
    entity->pc++;
}

static void func_801ABBF4(EffectEntity *entity) {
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

static void func_801ABC54(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABC68(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801ABC90(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABCA4(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ABCB8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ABCD4(EffectEntity *entity) {
}

s32 func_801ABCDC(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801ABB04, func_801ABB18, func_801ABB2C, func_801ABB9C, func_801ABBF4,
        func_801ABC54, func_801ABC68, func_801ABC90, func_801ABCA4, func_801ABCB8,
        func_801ABCD4
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801DAA74;
        D_801DAA70 = (s32)D_801DAA7C;
    } else {
        g_effectPrimCursor = D_801DAA78;
        D_801DAA70 = (s32)D_801DAA80;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    D_801DA260 = 0;
    entity->unk05E = 0;
    D_801DA262 = 0;
    entity->unk05E += func_800B2B68(&D_801DACCC);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801DBE0C);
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
