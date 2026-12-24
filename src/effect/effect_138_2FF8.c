/**
 * @file effect_138_2FF8.c
 * @brief Saliva
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object10.h"
#include "effect/effect_138_20E0.h"
#include "effect/lib/pose.h"
#include "psxsdk/libgpu.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/rot.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libc.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_138_2FF8.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_801A31B4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A32DC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A3380_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A4B48_arg0;

typedef struct {
    /** 0x00 */ func_801A31B4_arg0 *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ u8 pad8[0x8];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ RECT unk14;
    /** 0x1C */ RECT unk1C;
    /** 0x24 */ u8 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ u8 pad38[0x24];
} func_801A3D4C_arg0;

typedef struct func_801A3E40_arg0 {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ u8 pad14[0x4];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ struct func_801A3E40_arg0 *unk1C;
} func_801A3E40_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u8 pad26[0x2];
    /** 0x28 */ func_801A3E40_arg0 *unk28;
    /** 0x2C */ func_801A3E40_arg0 *unk2C;
} func_801A4240_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ u8 pad14[0x8];
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ u8 pad24[0x8];
    /** 0x02C */ s32 unk2C[42];
    /** 0x0D4 */ s32 unkD4[101];
    /** 0x268 */ s32 unk268[70];
} func_801A46D0_arg0;

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A46D0_rot;

typedef struct {
    /** 0x0000 */ func_801A32DC_arg0 unk0[8];
    /** 0x00A0 */ func_801A3380_arg0 unkA0[8];
    /** 0x01A0 */ func_801A4240_arg0 unk1A0[3];
    /** 0x0230 */ func_801A46D0_arg0 unk230;
    /** 0x05B0 */ func_801A3E40_arg0 unk5B0[96];
    /** 0x11B0 */ SVECTOR unk11B0[108];
    /** 0x1510 */ u8 unk1510[2][0x10000];
} D_801AECB0_Struct;

extern BattleSpriteAnim D_801A4E68;
extern BattleSpriteAnim D_801A4F8C;
extern func_801A31B4_arg0 D_801A50EC;
extern EffectPoseModel D_801A5DBC;
extern EffectPoseModel D_801A69BC;
extern EffectPoseModel D_801A7B54;
extern u8 D_801A89AC[];
extern u8 D_801A8ABC[];
extern func_800B2A84_List D_801A8C04;
extern func_800B2A84_List D_801A8C14;
extern func_800B2A84_List D_801A8C24;
extern func_800B2A84_List D_801A8C34;
extern func_800B2A84_List D_801A8C44;
extern MATRIX D_801A8C54;
extern s16 D_801A8C74[];
extern SVECTOR D_801A8CA4;
extern s32 D_801A8CAC[];
extern u8 D_801AACB0[128][128];
extern D_801AECB0_Struct D_801AECB0;
extern EffectAnimSet *D_801D76D0;
extern BattleEffectSlot *D_801D76D4;
extern func_801A4B48_arg0 D_801D76E0;
extern D_801AECB0_Struct *D_801D76F8;

void func_801A30CC(s16 arg0, s16 arg1, MATRIX *arg2);
void func_801A3130(s32 arg0, s32 arg1, SVECTOR *arg2);
void func_801A31B4(func_801A31B4_arg0 *arg0);
void *func_801A347C(func_801A3D4C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A38D4(func_801A3D4C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3D4C(func_801A3D4C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A3238(s32 *arg0, s32 arg1);
func_801A3E40_arg0 *func_801A3DC8(s32 arg0, SVECTOR *arg1);
void func_801A3E40(func_801A3E40_arg0 *arg0, func_801A3E40_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3);
void func_801A4054(func_801A3E40_arg0 *arg0, s32 arg1);
s32 func_801A4240(func_801A4240_arg0 *arg0);
s32 func_801A46D0(func_801A46D0_arg0 *arg0);
s32 func_801A32DC(func_801A32DC_arg0 *arg0);
s32 func_801A3380(func_801A3380_arg0 *arg0);
s32 func_801A4B48(func_801A4B48_arg0 *arg0);

#define FUNC_801A347C_SCREEN_HEIGHT 216

#define FUNC_801A347C_SCREEN_WIDTH 320

#define FUNC_801A347C_GTE_FLAG_40000 0x40000

#define FUNC_801A347C_GTE_FLAG_20000 0x20000

#define FUNC_801A347C_FLAG_80 0x80

#define FUNC_801A347C_FLAG_40 0x40

#define FUNC_801A347C_FLAG_20 0x20

#define FUNC_801A347C_FLAG_10 0x10

#define FUNC_801A347C_FLAG_8 0x8

#define FUNC_801A347C_FLAG_4 0x4

#define FUNC_801A347C_FLAG_2 0x2

#define FUNC_801A347C_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A347C_rec;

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
} func_801A347C_packet;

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
} func_801A38D4_rec;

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
} func_801A38D4_packet;

void func_801A2FF8(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801D76D4->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801D76D4->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

void func_801A30CC(s16 arg0, s16 arg1, MATRIX *arg2) {
    MATRIX rotX;
    MATRIX rotY;

    effectMatrixSetRotX(arg1, &rotX);
    effectMatrixSetRotY(arg0, &rotY);
    MulMatrix0(&rotX, &rotY, arg2);
}

void func_801A3130(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 radius;

    arg2->vz = rcos(arg0);
    radius = -rsin(arg0);
    arg2->vx = (rsin(arg1) * radius) >> 12;
    arg2->vy = (-rcos(arg1) * radius) >> 12;
}

void func_801A31B4(func_801A31B4_arg0 *arg0) {
    SVECTOR *v = &arg0->unk8[2];
    s32 max = v->vz;
    s32 min = max;
    s32 i = arg0->unk4 - 1;

    do {
        if (v->vz < min) {
            min = v->vz;
        } else if (v->vz > max) {
            max = v->vz;
        }
        i--;
        v++;
    } while (i != 0);
    max -= min;
    i = arg0->unk4;
    v = arg0->unk8;
    do {
        v->pad = ((v->vz - min) << 12) / max;
        i--;
        v++;
    } while (i != 0);
}

void func_801A3238(s32 *arg0, s32 arg1) {
    SVECTOR *in;
    SVECTOR *out;
    s32 i;

    arg0++;
    in = (SVECTOR *)(arg0 + 1);
    out = D_801D76F8->unk11B0;
    i = *arg0;
    do {
        gte_ldv0(in);
        gte_rt();
        gte_stsv(out);
        out->vy -= (arg1 * D_801A8CAC[in->pad >> 1]) >> 16;
        out++;
        in++;
        i--;
    } while (i != 0);
}

s32 func_801A32DC(func_801A32DC_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 3072, -768);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D76F4;
    prim->anim = &D_801A4F8C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 13 ? 2 : 0;
}

s32 func_801A3380(func_801A3380_arg0 *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A4E68;
    prim->frame = arg0->unk18.pad;
    prim->angle = arg0->unkC;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    D_801D76F4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D76F4);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC += arg0->unkE;
    arg0->unk18.pad++;
    return arg0->unk18.pad >= 10 ? 2 : 0;
}

void *func_801A347C(func_801A3D4C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A347C_rec *rec;
    func_801A347C_packet *p;
    func_801A347C_packet *poly;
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

    data = (s32 *)arg0->unk24;
    count = *data;
    verts = (s32 *)arg0->unk4;
    arg0->unk24 = (u8 *)(data + 1);
    rec = (func_801A347C_rec *)(data + 1);
    p = arg3;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (FUNC_801A347C_GTE_FLAG_20000 | FUNC_801A347C_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A347C_SCREEN_WIDTH) {
                clip = FUNC_801A347C_FLAG_1;
            }
            if (p->unk10 > FUNC_801A347C_SCREEN_WIDTH) {
                clip |= FUNC_801A347C_FLAG_2;
            }
            if (p->unk18 > FUNC_801A347C_SCREEN_WIDTH) {
                clip |= FUNC_801A347C_FLAG_4;
            }
            if (p->unkA > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_10;
            }
            if (p->unk12 > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_20;
            }
            if (p->unk1A > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_40;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 > FUNC_801A347C_SCREEN_WIDTH) {
                clip |= FUNC_801A347C_FLAG_8;
            }
            if (p->unk22 > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_80;
            }
            if ((clip & (FUNC_801A347C_FLAG_1 | FUNC_801A347C_FLAG_2 | FUNC_801A347C_FLAG_4 | FUNC_801A347C_FLAG_8)) != (FUNC_801A347C_FLAG_1 | FUNC_801A347C_FLAG_2 | FUNC_801A347C_FLAG_4 | FUNC_801A347C_FLAG_8) &&
                (clip & (FUNC_801A347C_FLAG_10 | FUNC_801A347C_FLAG_20 | FUNC_801A347C_FLAG_40 | FUNC_801A347C_FLAG_80)) != (FUNC_801A347C_FLAG_10 | FUNC_801A347C_FLAG_20 | FUNC_801A347C_FLAG_40 | FUNC_801A347C_FLAG_80)) {
                gte_stotz(&arg0->unk30);
                u0 = *(u8 *)&p->unkC + arg0->unk10;
                u1 = *(u8 *)&p->unk14 + arg0->unk10;
                u2 = *(u8 *)&p->unk1C + arg0->unk10;
                u3 = *(u8 *)&p->unk24 + arg0->unk10;
                if ((u0 | u1 | u2 | u3) >= 256) {
                    *(u8 *)&p->unkC = u0 - arg0->unk1C.w;
                    *(u8 *)&p->unk14 = u1 - arg0->unk1C.w;
                    *(u8 *)&p->unk1C = u2 - arg0->unk1C.w;
                    *(u8 *)&p->unk24 = u3 - arg0->unk1C.w;
                } else {
                    *(u8 *)&p->unkC = u0;
                    *(u8 *)&p->unk14 = u1;
                    *(u8 *)&p->unk1C = u2;
                    *(u8 *)&p->unk24 = u3;
                }
                poly = p;
                p++;
                window = (DR_TWIN *)p;
                p = (func_801A347C_packet *)(window + 1);
                ot = &arg1[arg0->unk30 >> arg2];
                setTexWindow(window, &arg0->unk14);
                addPrim(ot, window);
                addPrim(ot, poly);
                window = (DR_TWIN *)p;
                p = (func_801A347C_packet *)(window + 1);
                setTexWindow(window, &arg0->unk1C);
                addPrim(ot, window);
            }
        }
    }
    arg0->unk24 = (u8 *)rec;
    return p;
}

void *func_801A38D4(func_801A3D4C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A38D4_rec *rec;
    func_801A38D4_packet *p;
    func_801A38D4_packet *poly;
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

    data = (s32 *)arg0->unk24;
    count = *data;
    verts = (s32 *)arg0->unk4;
    arg0->unk24 = (u8 *)(data + 1);
    rec = (func_801A38D4_rec *)(data + 1);
    p = arg3;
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
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (FUNC_801A347C_GTE_FLAG_20000 | FUNC_801A347C_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A347C_SCREEN_WIDTH) {
                clip = FUNC_801A347C_FLAG_1;
            }
            if (p->unk14 > FUNC_801A347C_SCREEN_WIDTH) {
                clip |= FUNC_801A347C_FLAG_2;
            }
            if (p->unk20 > FUNC_801A347C_SCREEN_WIDTH) {
                clip |= FUNC_801A347C_FLAG_4;
            }
            if (p->unkA > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_10;
            }
            if (p->unk16 > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_20;
            }
            if (p->unk22 > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_40;
            }
            gte_stsxy(&p->unk2C);
            gte_avsz4();
            if (p->unk2C > FUNC_801A347C_SCREEN_WIDTH) {
                clip |= FUNC_801A347C_FLAG_8;
            }
            if (p->unk2E > FUNC_801A347C_SCREEN_HEIGHT) {
                clip |= FUNC_801A347C_FLAG_80;
            }
            if ((clip & (FUNC_801A347C_FLAG_1 | FUNC_801A347C_FLAG_2 | FUNC_801A347C_FLAG_4 | FUNC_801A347C_FLAG_8)) != (FUNC_801A347C_FLAG_1 | FUNC_801A347C_FLAG_2 | FUNC_801A347C_FLAG_4 | FUNC_801A347C_FLAG_8) &&
                (clip & (FUNC_801A347C_FLAG_10 | FUNC_801A347C_FLAG_20 | FUNC_801A347C_FLAG_40 | FUNC_801A347C_FLAG_80)) != (FUNC_801A347C_FLAG_10 | FUNC_801A347C_FLAG_20 | FUNC_801A347C_FLAG_40 | FUNC_801A347C_FLAG_80)) {
                gte_stotz(&arg0->unk30);
                p->unk10 = rec->unk18;
                p->unk1C = rec->unk1C;
                p->unk28 = rec->unk20;
                u0 = *(u8 *)&p->unkC + arg0->unk10;
                u1 = *(u8 *)&p->unk18 + arg0->unk10;
                u2 = *(u8 *)&p->unk24 + arg0->unk10;
                u3 = *(u8 *)&p->unk30 + arg0->unk10;
                if ((u0 | u1 | u2 | u3) >= 256) {
                    *(u8 *)&p->unkC = u0 - arg0->unk1C.w;
                    *(u8 *)&p->unk18 = u1 - arg0->unk1C.w;
                    *(u8 *)&p->unk24 = u2 - arg0->unk1C.w;
                    *(u8 *)&p->unk30 = u3 - arg0->unk1C.w;
                } else {
                    *(u8 *)&p->unkC = u0;
                    *(u8 *)&p->unk18 = u1;
                    *(u8 *)&p->unk24 = u2;
                    *(u8 *)&p->unk30 = u3;
                }
                poly = p;
                p++;
                window = (DR_TWIN *)p;
                p = (func_801A38D4_packet *)(window + 1);
                ot = &arg1[arg0->unk30 >> arg2];
                setTexWindow(window, &arg0->unk14);
                addPrim(ot, window);
                addPrim(ot, poly);
                window = (DR_TWIN *)p;
                p = (func_801A38D4_packet *)(window + 1);
                setTexWindow(window, &arg0->unk1C);
                addPrim(ot, window);
            }
        }
    }
    arg0->unk24 = (u8 *)rec;
    return p;
}

void *func_801A3D4C(func_801A3D4C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unk24 = (u8 *)arg0->unk0 + arg0->unk0->unk0 + 0xC;
    arg3 = func_801A347C(arg0, arg1, arg2, arg3);
    arg0->unk24 += 0xC;
    return func_801A38D4(arg0, arg1, arg2, arg3);
}

func_801A3E40_arg0 *func_801A3DC8(s32 arg0, SVECTOR *arg1) {
    func_801A3E40_arg0 *point = D_801D76F8->unk5B0;
    func_801A3E40_arg0 *result;
    s32 i = 96;

    // The match needs the count to go down, and the goto.
    do {
        i--;
        if (point->unk0.pad == -1) {
            goto found;
        }
        point++;
    } while (i != 0);
    return NULL;

found:
    point->unk0 = *arg1;
    result = point;
    result->unk0.pad = arg0;
    result->unk18 = 0x80;
    result->unk1A = 0;
    result->unk1C = NULL;
    return result;
}

void func_801A3E40(func_801A3E40_arg0 *arg0, func_801A3E40_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unkC < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unkC < 0) {
            return;
        }
        dy = arg1->unk8.vx - arg0->unk8.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk8.vy - arg1->unk8.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801AACB0[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unkC = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = (arg1->unk0.pad << 5) / (arg0->unkC + ONE);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk10.vx = arg0->unk8.vx + dx;
    arg0->unk8.vx -= dx;
    arg0->unk10.vy = arg0->unk8.vy + dy;
    arg0->unk8.vy -= dy;
}

void func_801A4054(func_801A3E40_arg0 *arg0, s32 arg1) {
    DVECTOR dir;
    func_801A3E40_arg0 *point;
    func_801A3E40_arg0 *next;
    POLY_GT4 *poly;
    s32 *ot;
    s32 count;

    point = arg0;
    func_801A3E40(point, point->unk1C, NULL, &dir);
    point = point->unk1C;
    count = arg1 - 2;
    while (--count != -1) {
        func_801A3E40(point, point->unk1C, &dir, &dir);
        point = point->unk1C;
    }
    func_801A3E40(point, NULL, &dir, NULL);
    point = arg0;
    count = arg1 - 1;
    while (--count != -1) {
        next = point->unk1C;
        if (point->unkC > 0 && next->unkC > 0) {
            poly = D_801D76F4;
            D_801D76F4 = poly + 1;
            *(s32 *)&poly->x0 = *(s32 *)&point->unk8;
            *(s32 *)&poly->x1 = *(s32 *)&point->unk10;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk8;
            *(s32 *)&poly->x3 = *(s32 *)&next->unk10;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (point->unk18 << 16) | (point->unk18 << 8) | point->unk18;
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (next->unk18 << 16) | (next->unk18 << 8) | next->unk18;
            *(s32 *)&poly->u0 = 0x3C14C008; // u, v and CLUT in one store
            *(s32 *)&poly->u1 = 0x00BAC038; // u, v and tpage in one store
            *(s16 *)&poly->u2 = 0xC008;
            *(s16 *)&poly->u3 = 0xC038;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            ot = &D_800FA5E8->ot[(point->unkC + next->unkC) >> 3];
            addPrim(ot, poly);
        }
        point = next;
    }
}

#ifdef NON_MATCHING
s32 func_801A4240(func_801A4240_arg0 *arg0) {
    SVECTOR pos;
    MATRIX m;
    VECTOR dir;
    func_801A3E40_arg0 *point;
    func_801A3D4C_arg0 *prim;
    s32 i;
    s32 weight;
    s32 wave;
    s32 height;
    s32 otz;

    if (arg0->unkC.pad == 0) {
        func_801A2FF8(&D_801A8CA4, &arg0->unkC);
        arg0->unk1C = arg0->unkC;
    } else {
        if (arg0->unkC.pad < 10) {
            for (i = 0; i < 2; i++) {
                weight = ((arg0->unkC.pad * 2 + i) << 11) / 10;
                wave = rsin(weight >> 1);
                effectMatrixSetRotZ(arg0->unkC.pad << 8, &m);
                SetRotMatrix(&m);
                gte_ldtr(0, 0, 0);
                height = wave * arg0->unk14.pad;
                func_801A3238((s32 *)&D_801A50EC, height >> 13);
                LoadAverageShort12(&arg0->unkC, &arg0->unk14, ONE - weight, weight, &pos);
                pos.vy -= height >> 14;
                dir.vx = pos.vx - arg0->unk1C.vx;
                dir.vy = arg0->unk1C.vy - pos.vy;
                dir.vz = arg0->unk1C.vz - pos.vz;
                func_800B51F8(&dir, &m);
                D_801A8C54.m[2][2] = wave + 0x800;
                MulMatrix(&m, &D_801A8C54);
                m.t[0] = pos.vx;
                m.t[1] = pos.vy;
                m.t[2] = pos.vz;
                if (i == 1) {
                    CompMatrix(&D_800F02C8, &m, &m);
                    SetRotMatrix(&m);
                    SetTransMatrix(&m);
                    prim = func_800B3698(sizeof(func_801A3D4C_arg0));
                    prim->unk1C.w = 0x80;
                    prim->unk1C.h = prim->unk14.w = prim->unk14.h = 0x100;
                    prim->unk0 = &D_801A50EC;
                    prim->unk1C.x = prim->unk1C.y = prim->unk14.x = prim->unk14.y = 0;
                    prim->unk4 = D_801D76F8->unk11B0;
                    prim->unk10 = (arg0->unkC.pad * 16) & 0x7F;
                    D_801D76F4 = func_801A3D4C(prim, D_800FA5E8->ot, 2, D_801D76F4);
                    func_800B36B8(sizeof(func_801A3D4C_arg0));
                }
                arg0->unk1C = pos;
                point = func_801A3DC8(200, &pos);
                if (arg0->unk24 == 0) {
                    arg0->unk28 = arg0->unk2C = point;
                } else {
                    arg0->unk2C->unk1C = point;
                    arg0->unk2C = point;
                }
                point->unkE = arg0->unk24++;
            }
        } else {
            point = arg0->unk28;
            do {
                point->unk0.vy += D_801A8C74[point->unkE];
                point = point->unk1C;
            } while (point != NULL);
        }
        if (arg0->unk24 >= 2) {
            point = arg0->unk28;
            do {
                point->unk18 -= 4;
                if (point->unk18 < 0) {
                    point->unk18 = 0;
                }
                point = point->unk1C;
            } while (point != NULL);
            while (1) {
                point = arg0->unk28;
                if (point->unk18 > 32 || point->unk1C->unk18 > 32) {
                    break;
                }
                point->unk0.pad = -1;
                arg0->unk28 = point->unk1C;
                if (--arg0->unk24 < 2) {
                    return 2;
                }
            }
        }
        if (arg0->unk24 >= 3) {
            SetRotMatrix(&D_800F02C8);
            SetTransMatrix(&D_800F02C8);
            point = arg0->unk28;
            do {
                gte_ldv0(&point->unk0);
                gte_rtps();
                gte_stsxy(&point->unk8);
                gte_stsz(&otz);
                point->unkC = otz >> 2;
                point = point->unk1C;
            } while (point != NULL);
            func_801A4054(arg0->unk28, arg0->unk24);
        }
    }
    arg0->unkC.pad++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_138/nonmatchings/effect_138_2FF8", func_801A4240);
#endif

s32 func_801A46D0(func_801A46D0_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR pos;
    func_801A2274_arg2 burst;
    func_801A3380_arg0 *drop;
    func_801A4240_arg0 *trail;
    func_801A32DC_arg0 *splash;
    s32 angle;
    s32 time;
    s32 i;

    time = arg0->unkC - 23;
    if ((u32)time < 14) {
        func_801A2FF8(&D_801A8CA4, &pos);
        effectMatrixSetRotY(-D_801D76D4->facing, &req.unk0);
        if ((u32)time < 7) {
            for (i = 2; i != 0; i--) { // the match needs the count to go down
                drop = func_800B2A84(&D_801A8C14, func_801A3380);
                if (drop != NULL) {
                    drop->unkC = rand();
                    drop->unkE = (rand() & 0x1FF) - 0x100;
                    drop->unk10 = pos;
                    drop->unk10.pad = (rand() & 0x3FF) + 0x400;
                    angle = (rand() & 0x3FF) - 0x200;
                    func_801A3130(angle, rand(), &drop->unk18);
                    drop->unk18.vz = -drop->unk18.vz;
                    ApplyMatrixSV(&req.unk0, &drop->unk18, &drop->unk18);
                    gte_lddp((rand() & 0x7F) + 0x80);
                    gte_ldsv(&drop->unk18);
                    gte_gpf1();
                    gte_stsv(&drop->unk18);
                    drop->unk18.pad = 0;
                }
            }
        }
        req.unk0.t[0] = pos.vx;
        req.unk0.t[1] = pos.vy;
        req.unk0.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801D76F8->unk11B0;
        effectPoseWalk(arg0->unk2C, func_801A2274, (EffectDrawRequest *)&req);
        effectPoseWalk(arg0->unkD4, func_801A2274, (EffectDrawRequest *)&req);
        if ((u32)time < 3) {
            trail = func_800B2A84(&D_801A8C24, func_801A4240);
            trail->unkC.pad = 0;
            trail->unk14 = arg0->unk1C;
            trail->unk14.pad = (rand() & 0x7FF) + 0x800;
            trail->unk24 = 0;
        }
    }
    time = arg0->unkC - 29;
    if ((u32)time < 26) {
        ((func_801A46D0_rot *)&burst.unk0)->words[0] = ((func_801A46D0_rot *)&D_800F02C8)->words[0];
        ((func_801A46D0_rot *)&burst.unk0)->words[1] = ((func_801A46D0_rot *)&D_800F02C8)->words[1];
        ((func_801A46D0_rot *)&burst.unk0)->words[2] = ((func_801A46D0_rot *)&D_800F02C8)->words[2];
        ((func_801A46D0_rot *)&burst.unk0)->words[3] = ((func_801A46D0_rot *)&D_800F02C8)->words[3];
        burst.unk0.m[2][2] = D_800F02C8.m[2][2];
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk1C);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(burst.unk0.t);
        burst.unk0.t[0] += D_800F02C8.t[0];
        burst.unk0.t[1] += D_800F02C8.t[1];
        burst.unk0.t[2] += D_800F02C8.t[2];
        burst.unk20 = 0;
        burst.unk24 = D_801D76F8->unk11B0;
        effectPoseWalk(arg0->unk268, func_801A2274, (EffectDrawRequest *)&burst);
        if ((u32)(time - 4) < 8 && !(time & 1)) {
            splash = func_800B2A84(&D_801A8C04, func_801A32DC);
            if (splash != NULL) {
                splash->unkC = arg0->unk1C;
                splash->unkC.vx += (rand() & 0x1FF) - 0x100;
                splash->unkC.vy += (rand() & 0x1FF) - 300;
                splash->unkC.vz += (rand() & 0x1FF) - 0x100;
                splash->unkC.pad = 0;
            }
        }
    }
    if (arg0->unkC == 25) {
        func_800C4764(D_801A8ABC, 0, 0x80);
    }
    if (arg0->unkC == 40) {
        func_800BFE1C(D_801D76D0->anims->parts);
    }
    if (arg0->unkC >= 55) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A4B48(func_801A4B48_arg0 *arg0) {
    BattleEffectSlot *slot;
    func_801A46D0_arg0 *task;
    func_801A3E40_arg0 *point;
    s32 running;
    s32 splashes;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D76F4 = D_801D76F8->unk1510[0];
    } else {
        arg0->unk10 = 1;
        D_801D76F4 = D_801D76F8->unk1510[1];
    }
    if (arg0->unkC == 1) {
        slot = &D_800EF2D0[D_801D76D0->anims->parts[0].half[0].unk0];
        arg0->unkE = 1;
        func_800B2A00(&D_801A8C34, &D_801D76F8->unk230, sizeof(D_801D76F8->unk230), 1);
        func_800B2A00(&D_801A8C24, D_801D76F8->unk1A0, sizeof(D_801D76F8->unk1A0[0]), 3);
        func_800B2A00(&D_801A8C14, D_801D76F8->unkA0, sizeof(D_801D76F8->unkA0[0]), 8);
        func_800B2A00(&D_801A8C04, D_801D76F8->unk0, sizeof(D_801D76F8->unk0[0]), 8);
        task = func_800B2A84(&D_801A8C34, func_801A46D0);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A46D0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        task->unk10 = slot;
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk1C);
        effectPoseInit(&D_801A69BC, task->unk2C, sizeof(task->unk2C));
        effectPoseInit(&D_801A5DBC, task->unkD4, sizeof(task->unkD4));
        effectPoseInit(&D_801A7B54, task->unk268, sizeof(task->unk268));
        func_801A31B4(&D_801A50EC);
        point = D_801D76F8->unk5B0;
        i = 96;
        do {
            point->unk0.pad = -1;
            i--;
            point++;
        } while (i != 0);
    }
    if (arg0->unkE != 0) {
        running = func_800B2B68(&D_801A8C34);
        func_800B2B68(&D_801A8C24);
        func_800B2B68(&D_801A8C14);
        splashes = func_800B2B68(&D_801A8C04);
        if (arg0->unkE != 0 && running == 0 && splashes == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4D98(EffectAnimSet *arg0) {
    func_801A4B48_arg0 *task;

    func_800BB084(&D_801AECB0);
    D_801D76F8 = &D_801AECB0;
    D_801D76D0 = arg0;
    D_801D76D4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8C44, &D_801D76E0, sizeof(D_801D76E0), 1);
    task = func_800B2A84(&D_801A8C44, func_801A4B48);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A89AC);
    return &D_801A8C44;
}
