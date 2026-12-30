/**
 * @file effect_137.c
 * @brief Oil Blast
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/effect_137.h"
#include "effect/effect_137_40B4.h"
#include "effect/gte_ldv3_block.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_801A0798_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_801A0994_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A0340_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_801A0340_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801A0BF4_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_801A0BF4_packet;

extern BattleSpriteAnim D_801A4B90;

extern s32 D_801A66B0[];

u8 *func_801A0340(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
u8 *func_801A0798(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
u8 *func_801A0994(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);
u8 *func_801A0BF4(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3);

static func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    return func_801A4AC0(arg0);
}

void func_801A0020(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

s32 func_801A00A8(func_801A00A8_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, arg0->unk14.pad, -(arg0->unk14.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A4B90;
    head = &D_801D6EF0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unkC.pad++;
    return (arg0->unkC.pad > 11) * 2;
}

s32 func_801A01B8(func_801A01B8_arg0 *arg0) {
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    RotMatrix(&arg0->unk1C, &m);
    if (arg0->unkC.pad > 26) {
        scale.vx = scale.vy = scale.vz = (30 - arg0->unkC.pad) << 10;
        ScaleMatrix(&m, &scale);
    }
    m.t[0] = arg0->unkC.vx;
    m.t[1] = arg0->unkC.vy;
    m.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A66B0;
    prim->flags = 0;
    D_801D6EF0 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D6EF0);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk14.vy += 16;
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    if (arg0->unkC.vy >= 0) {
        arg0->unk14.vy = -arg0->unk14.vy;
    }
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk1C.vx += arg0->unk24.vx;
    arg0->unk1C.vy += arg0->unk24.vy;
    arg0->unk1C.vz += arg0->unk24.vz;
    arg0->unkC.pad++;
    return (arg0->unkC.pad > 29) * 2;
}

u8 *func_801A0340(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A0340_rec *rec;
    func_801A0340_packet *p;
    func_801A0340_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 *verts;
    s32 *data;

    data = arg0->unk1C;
    count = *data;
    verts = arg0->unk18;
    arg0->unk1C = data + 1;
    rec = (func_801A0340_rec *)(data + 1);
    p = (func_801A0340_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->unk0;
        p->unkC = rec->unkC;
        p->unk14 = rec->unk10;
        uv = rec->unk14;
        p->unk1C = uv;
        p->unk24 = uv >> 16;
        gte_stflg(&arg0->unk2C);
        if (!(arg0->unk2C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 >= EFFECT_EMIT_CLIP_X) {
                clip = EFFECT_CLIP_X0;
            }
            if (p->unk10 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X1;
            }
            if (p->unk18 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X2;
            }
            if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y0;
            }
            if (p->unk12 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y1;
            }
            if (p->unk1A >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X3;
            }
            if (p->unk22 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y3;
            }
            if ((clip & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (clip & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk28);
                u0 = *(u8 *)&p->unkC + arg0->unk4;
                u1 = *(u8 *)&p->unk14 + arg0->unk4;
                u2 = *(u8 *)&p->unk1C + arg0->unk4;
                u3 = *(u8 *)&p->unk24 + arg0->unk4;
                if ((u0 | u1 | u2 | u3) >= 256) {
                    *(u8 *)&p->unkC = u0 - arg0->unk10.w;
                    *(u8 *)&p->unk14 = u1 - arg0->unk10.w;
                    *(u8 *)&p->unk1C = u2 - arg0->unk10.w;
                    *(u8 *)&p->unk24 = u3 - arg0->unk10.w;
                } else {
                    *(u8 *)&p->unkC = u0;
                    *(u8 *)&p->unk14 = u1;
                    *(u8 *)&p->unk1C = u2;
                    *(u8 *)&p->unk24 = u3;
                }
                poly = p;
                p++;
                window = (DR_TWIN *)p;
                p = (func_801A0340_packet *)(window + 1);
                ot = &arg1[arg0->unk28 >> arg2];
                setTexWindow(window, &arg0->unk8);
                addPrim(ot, window);
                addPrim(ot, poly);
                window = (DR_TWIN *)p;
                p = (func_801A0340_packet *)(window + 1);
                setTexWindow(window, &arg0->unk10);
                addPrim(ot, window);
            }
        }
    }
    arg0->unk1C = (s32 *)rec;
    return (u8 *)p;
}

u8 *func_801A0798(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    EffectEmitGouraudTri *rec;
    func_801A0798_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    s32 *verts;
    s32 *data;

    data = arg0->unk1C;
    count = *data;
    verts = arg0->unk18;
    arg0->unk1C = data + 1;
    rec = (EffectEmitGouraudTri *)(data + 1);
    p = (func_801A0798_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3_block(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 6);
        p->unk4 = rec->colour0;
        gte_stflg(&arg0->unk2C);
        if (arg0->unk2C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
        gte_avsz3();
        clip = p->unk8 >= EFFECT_EMIT_CLIP_X;
        if (p->unk10 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y2;
        }
        if ((clip & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X || (clip & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        gte_stotz(&arg0->unk28);
        p->unkC = rec->colour1;
        p->unk14 = rec->colour2;
        addPrim(&arg1[arg0->unk28 >> arg2], p);
        p++;
    }
    arg0->unk1C = (s32 *)rec;
    return (u8 *)p;
}

u8 *func_801A0994(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    EffectEmitGouraudQuad *rec;
    func_801A0994_packet *p;
    s32 count;
    s32 i;
    s32 clip;
    s32 *verts;
    s32 *data;

    data = arg0->unk1C;
    count = *data;
    verts = arg0->unk18;
    arg0->unk1C = data + 1;
    rec = (EffectEmitGouraudQuad *)(data + 1);
    p = (func_801A0994_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->idx0], &verts[rec->idx1], &verts[rec->idx2]);
        gte_rtpt();
        setlen(p, 8);
        p->unk4 = rec->colour0;
        gte_stflg(&arg0->unk2C);
        if (arg0->unk2C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
        gte_ldv0(&verts[rec->idx3]);
        gte_rtps();
        clip = p->unk8 >= EFFECT_EMIT_CLIP_X;
        if (p->unk10 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk18 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk12 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk1A >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y2;
        }
        gte_stsxy(&p->unk20);
        gte_avsz4();
        if (p->unk20 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X3;
        }
        if (p->unk22 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y3;
        }
        if ((clip & EFFECT_CLIP_QUAD_X) == EFFECT_CLIP_QUAD_X || (clip & EFFECT_CLIP_QUAD_Y) == EFFECT_CLIP_QUAD_Y) {
            continue;
        }
        gte_stotz(&arg0->unk28);
        p->unkC = rec->colour1;
        p->unk14 = rec->colour2;
        p->unk1C = rec->colour3;
        addPrim(&arg1[arg0->unk28 >> arg2], p);
        p++;
    }
    arg0->unk1C = (s32 *)rec;
    return (u8 *)p;
}

u8 *func_801A0BF4(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A0BF4_rec *rec;
    func_801A0BF4_packet *p;
    func_801A0BF4_packet *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 *verts;
    s32 *data;

    data = arg0->unk1C;
    count = *data;
    verts = arg0->unk18;
    arg0->unk1C = data + 1;
    rec = (func_801A0BF4_rec *)(data + 1);
    p = (func_801A0BF4_packet *)arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 12);
        p->unk4 = rec->unk0;
        p->unkC = rec->unkC;
        p->unk18 = rec->unk10;
        uv = rec->unk14;
        p->unk24 = uv;
        p->unk30 = uv >> 16;
        gte_stflg(&arg0->unk2C);
        if (!(arg0->unk2C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 >= EFFECT_EMIT_CLIP_X) {
                clip = EFFECT_CLIP_X0;
            }
            if (p->unk14 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X1;
            }
            if (p->unk20 >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X2;
            }
            if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y0;
            }
            if (p->unk16 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y1;
            }
            if (p->unk22 >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&p->unk2C);
            gte_avsz4();
            if (p->unk2C >= EFFECT_EMIT_CLIP_X) {
                clip |= EFFECT_CLIP_X3;
            }
            if (p->unk2E >= EFFECT_EMIT_CLIP_Y) {
                clip |= EFFECT_CLIP_Y3;
            }
            if ((clip & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (clip & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk28);
                p->unk10 = rec->unk18;
                p->unk1C = rec->unk1C;
                p->unk28 = rec->unk20;
                u0 = *(u8 *)&p->unkC + arg0->unk4;
                u1 = *(u8 *)&p->unk18 + arg0->unk4;
                u2 = *(u8 *)&p->unk24 + arg0->unk4;
                u3 = *(u8 *)&p->unk30 + arg0->unk4;
                if ((u0 | u1 | u2 | u3) >= 256) {
                    *(u8 *)&p->unkC = u0 - arg0->unk10.w;
                    *(u8 *)&p->unk18 = u1 - arg0->unk10.w;
                    *(u8 *)&p->unk24 = u2 - arg0->unk10.w;
                    *(u8 *)&p->unk30 = u3 - arg0->unk10.w;
                } else {
                    *(u8 *)&p->unkC = u0;
                    *(u8 *)&p->unk18 = u1;
                    *(u8 *)&p->unk24 = u2;
                    *(u8 *)&p->unk30 = u3;
                }
                poly = p;
                p++;
                window = (DR_TWIN *)p;
                p = (func_801A0BF4_packet *)(window + 1);
                ot = &arg1[arg0->unk28 >> arg2];
                setTexWindow(window, &arg0->unk8);
                addPrim(ot, window);
                addPrim(ot, poly);
                window = (DR_TWIN *)p;
                p = (func_801A0BF4_packet *)(window + 1);
                setTexWindow(window, &arg0->unk10);
                addPrim(ot, window);
            }
        }
    }
    arg0->unk1C = (s32 *)rec;
    return (u8 *)p;
}

u8 *func_801A106C(func_801A106C_arg0 *arg0, u32 *arg1, s32 arg2, u8 *arg3) {
    func_801A106C_arg0_unk0 *header;
    u8 *result;

    arg0->unk18 = arg0->unk0->unk8;
    header = arg0->unk0;
    // adding the size to the header before taking the field's address is needed for the match
    header = (func_801A106C_arg0_unk0 *)((u8 *)header + header->unk0);
    arg0->unk1C = &header->unk8[1];
    result = func_801A0340(arg0, arg1, arg2, arg3);
    result = func_801A0798(arg0, arg1, arg2, result);
    result = func_801A0994(arg0, arg1, arg2, result);
    arg0->unk1C++;
    return func_801A0BF4(arg0, arg1, arg2, result);
}
