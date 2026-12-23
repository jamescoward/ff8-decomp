/**
 * @file effect_136_31F8.c
 * @brief Oil Shot
 */
#include "common.h"
#include "battle.h"
#include "effect/lib/pose.h"
#include "effect/effect_136_20E0.h"
#include "battle/bc_object10.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/rot.h"
#include "psxsdk/libc.h"
#include "effect/lib/fill.h"
#include "effect/effect_136_31F8.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect.h"

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_801A32E0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A35AC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
} func_801A3794_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
} func_801A4F38_arg0;

typedef struct {
    /** 0x00 */ func_801A32E0_arg0 *unk0;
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
} func_801A4480_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[168];
} func_801A3408_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[42];
} func_801A3650_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ BattleEffectSlot *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ SVECTOR unk24;
    /** 0x02C */ s32 unk2C[50];
    /** 0x0F4 */ s32 unkF4[125];
    /** 0x2E8 */ s32 unk2E8[97];
} func_801A45AC_arg0;

typedef struct {
    /** 0x0000 */ func_801A3408_arg0 unk0[16];
    /** 0x2BC0 */ func_801A35AC_arg0 unk2BC0[8];
    /** 0x2C60 */ func_801A3650_arg0 unk2C60[16];
    /** 0x38A0 */ func_801A3794_arg0 unk38A0[8];
    /** 0x39A0 */ func_801A45AC_arg0 unk39A0;
    /** 0x3E0C */ SVECTOR unk3E0C[108];
    /** 0x416C */ u8 unk416C[2][0x18000];
} D_801AD228_Struct;

// A matrix whose rotation is copied as words, the last one a halfword.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_801A3408_rot;

extern BattleSpriteAnim D_801A5250;
extern BattleSpriteAnim D_801A5398;
extern func_801A32E0_arg0 D_801A5544;
extern EffectPoseModel D_801A62EC;
extern EffectPoseModel D_801A6FB4;
extern EffectPoseModel D_801A7CDC;
extern EffectPoseModel D_801A8950;
extern EffectPoseModel D_801AA3BC;
extern EffectPoseModel D_801AAC44;
extern u8 D_801AAD9C[];
extern u8 D_801AB08C[];
extern func_800B2A84_List D_801AB17C;
extern func_800B2A84_List D_801AB18C;
extern func_800B2A84_List D_801AB19C;
extern func_800B2A84_List D_801AB1AC;
extern func_800B2A84_List D_801AB1BC;
extern func_800B2A84_List D_801AB1CC;
extern MATRIX D_801AB1DC;
extern SVECTOR D_801AB1FC;
extern s32 D_801AB224[];
extern D_801AD228_Struct D_801AD228;
extern EffectAnimSet *D_801E1394;
extern BattleEffectSlot *D_801E1398;
extern func_801A4F38_arg0 D_801E13A4;
extern void *D_801E13B8;
extern D_801AD228_Struct *D_801E13BC;

void func_801A31F8(s16 arg0, s16 arg1, MATRIX *arg2);
void func_801A325C(s32 arg0, s32 arg1, SVECTOR *arg2);
void func_801A32E0(func_801A32E0_arg0 *arg0);
void func_801A3364(s32 *arg0, s32 arg1);
s32 func_801A3408(func_801A3408_arg0 *arg0);
s32 func_801A3650(func_801A3650_arg0 *arg0);
void *func_801A3BD0(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3EFC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3FB4(func_801A4480_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A4480(func_801A4480_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
s32 func_801A45AC(func_801A45AC_arg0 *arg0);
s32 func_801A35AC(func_801A35AC_arg0 *arg0);
s32 func_801A3794(func_801A3794_arg0 *arg0);
s32 func_801A4F38(func_801A4F38_arg0 *arg0);

#define FUNC_801A3890_SCREEN_HEIGHT 216

#define FUNC_801A3890_SCREEN_WIDTH 320

#define FUNC_801A3890_GTE_FLAG_40000 0x40000

#define FUNC_801A3890_GTE_FLAG_20000 0x20000

#define FUNC_801A3890_FLAG_80 0x80

#define FUNC_801A3890_FLAG_40 0x40

#define FUNC_801A3890_FLAG_20 0x20

#define FUNC_801A3890_FLAG_10 0x10

#define FUNC_801A3890_FLAG_8 0x8

#define FUNC_801A3890_FLAG_4 0x4

#define FUNC_801A3890_FLAG_2 0x2

#define FUNC_801A3890_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A3890_rec;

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
} func_801A3890_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A3BD0_rec;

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
} func_801A3BD0_packet;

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
} func_801A3FB4_rec;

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
} func_801A3FB4_packet;

void func_801A31F8(s16 arg0, s16 arg1, MATRIX *arg2) {
    MATRIX rotX;
    MATRIX rotY;

    effectMatrixSetRotX(arg1, &rotX);
    effectMatrixSetRotY(arg0, &rotY);
    MulMatrix0(&rotX, &rotY, arg2);
}

void func_801A325C(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 radius;

    arg2->vz = rcos(arg0);
    radius = -rsin(arg0);
    arg2->vx = (rsin(arg1) * radius) >> 12;
    arg2->vy = (-rcos(arg1) * radius) >> 12;
}

void func_801A32E0(func_801A32E0_arg0 *arg0) {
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

void func_801A3364(s32 *arg0, s32 arg1) {
    SVECTOR *in;
    SVECTOR *out;
    s32 i;

    arg0++;
    in = (SVECTOR *)(arg0 + 1);
    out = D_801E13BC->unk3E0C;
    i = *arg0;
    do {
        gte_ldv0(in);
        gte_rt();
        gte_stsv(out);
        out->vy -= (arg1 * D_801AB224[in->pad >> 1]) >> 17;
        out++;
        in++;
        i--;
    } while (i != 0);
}

s32 func_801A3408(func_801A3408_arg0 *arg0) {
    func_801A2398_arg2 req;

    ((func_801A3408_rot *)&req.unk0)->words[0] = ((func_801A3408_rot *)&D_800F02C8)->words[0];
    ((func_801A3408_rot *)&req.unk0)->words[1] = ((func_801A3408_rot *)&D_800F02C8)->words[1];
    ((func_801A3408_rot *)&req.unk0)->words[2] = ((func_801A3408_rot *)&D_800F02C8)->words[2];
    ((func_801A3408_rot *)&req.unk0)->words[3] = ((func_801A3408_rot *)&D_800F02C8)->words[3];
    req.unk0.m[2][2] = D_800F02C8.m[2][2];
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unkC);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(req.unk0.t);
    req.unk0.t[0] += D_800F02C8.t[0];
    req.unk0.t[1] += D_800F02C8.t[1];
    req.unk0.t[2] += D_800F02C8.t[2];
    req.unk20 = 0;
    req.unk28 = D_801E13BC->unk3E0C;
    req.unk24 = arg0->unkC.pad == 0 ? 2 : 1;
    if (effectPoseWalk(arg0->unk1C, func_801A2398, (EffectDrawRequest *)&req) == 0 && arg0->unkC.pad == 1) {
        return 2;
    }
    if (arg0->unkC.pad == 0) {
        arg0->unk14.vy += 16;
        arg0->unkC.vx += arg0->unk14.vx;
        arg0->unkC.vy += arg0->unk14.vy;
        arg0->unkC.vz += arg0->unk14.vz;
        if (arg0->unkC.vy >= 0) {
            arg0->unkC.vy = 0;
            arg0->unkC.pad = 1;
            effectPoseInit(&D_801AA3BC, arg0->unk1C, 0xA8);
        }
    }
    return 0;
}

s32 func_801A35AC(func_801A35AC_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 4096, -1024);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801E13B8;
    prim->anim = &D_801A5398;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

s32 func_801A3650(func_801A3650_arg0 *arg0) {
    func_801A2398_arg2 req;

    ((func_801A3408_rot *)&req.unk0)->words[0] = ((func_801A3408_rot *)&D_800F02C8)->words[0];
    ((func_801A3408_rot *)&req.unk0)->words[1] = ((func_801A3408_rot *)&D_800F02C8)->words[1];
    ((func_801A3408_rot *)&req.unk0)->words[2] = ((func_801A3408_rot *)&D_800F02C8)->words[2];
    ((func_801A3408_rot *)&req.unk0)->words[3] = ((func_801A3408_rot *)&D_800F02C8)->words[3];
    req.unk0.m[2][2] = D_800F02C8.m[2][2];
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(&arg0->unkC);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvnl(req.unk0.t);
    req.unk0.t[0] += D_800F02C8.t[0];
    req.unk0.t[1] += D_800F02C8.t[1];
    req.unk0.t[2] += D_800F02C8.t[2];
    req.unk20 = 0;
    req.unk28 = D_801E13BC->unk3E0C;
    req.unk24 = 2;
    if (effectPoseWalk(arg0->unk1C, func_801A2398, (EffectDrawRequest *)&req) == 0) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    return 0;
}

s32 func_801A3794(func_801A3794_arg0 *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801A5250;
    prim->frame = arg0->unk18.pad;
    prim->angle = arg0->unkC;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE;
    D_801E13B8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E13B8);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC += arg0->unkE;
    arg0->unk18.pad++;
    return arg0->unk18.pad >= 9 ? 2 : 0;
}

static void *func_801A3890(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A3890_rec *rec;
    func_801A3890_packet *p;
    func_801A3890_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_801A3890_rec *)(data + 1);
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
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801A3890_GTE_FLAG_20000 | FUNC_801A3890_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A3890_SCREEN_WIDTH) {
                clip = FUNC_801A3890_FLAG_1;
            }
            if (p->unk10 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_2;
            }
            if (p->unk18 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_4;
            }
            if (p->unkA > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_10;
            }
            if (p->unk12 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_20;
            }
            if (p->unk1A > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_40;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_8;
            }
            if (p->unk22 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_80;
            }
            if ((clip & (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8)) !=
                    (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8) &&
                (clip & (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) !=
                    (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) {
                gte_stotz(&arg0->unk2C);
                if (arg0->depth != 0) {
                    gte_ldfcb(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
                    gte_ldrgb(&p->unk4);
                    gte_lddp(arg0->depth);
                    gte_dpcs();
                    gte_strgb(&p->unk4);
                }
                poly = p;
                p++;
                tpage = (DR_TPAGE *)p;
                p = (func_801A3890_packet *)(tpage + 1);
                ot = &arg1[arg0->unk2C >> arg2];
                setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                addPrim(ot, tpage);
                addPrim(ot, poly);
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return p;
}

#ifdef NON_MATCHING
void *func_801A3BD0(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A3BD0_rec *rec;
    func_801A3BD0_packet *p;
    func_801A3BD0_packet *poly;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    s32 otz;
    s32 *verts;
    s32 *data;

    data = arg0->unk20;
    count = *data;
    verts = arg0->unk04;
    arg0->unk20 = data + 1;
    rec = (func_801A3BD0_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 8);
        p->unk4 = rec->unk0;
        gte_stflg(&arg0->unk30);
        if (!(arg0->unk30 & (FUNC_801A3890_GTE_FLAG_20000 | FUNC_801A3890_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A3890_SCREEN_WIDTH) {
                clip = FUNC_801A3890_FLAG_1;
            }
            if (p->unk10 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_2;
            }
            if (p->unk18 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_4;
            }
            if (p->unkA > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_10;
            }
            if (p->unk12 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_20;
            }
            if (p->unk1A > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_40;
            }
            gte_stsxy(&p->unk20);
            gte_avsz4();
            if (p->unk20 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_8;
            }
            if (p->unk22 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_80;
            }
            if ((clip & (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8)) != (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8) &&
                (clip & (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) != (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) {
                gte_stotz(&arg0->unk2C);
                p->unkC = rec->unkC;
                p->unk14 = rec->unk10;
                p->unk1C = rec->unk14;
                otz = arg0->unk2C + arg0->depth;
                arg0->unk2C = otz;
                if (otz >= 0) {
                    poly = p;
                    p++;
                    tpage = (DR_TPAGE *)p;
                    p = (func_801A3BD0_packet *)(tpage + 1);
                    ot = &arg1[otz >> arg2];
                    setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                    addPrim(ot, tpage);
                    addPrim(ot, poly);
                    tpage = (DR_TPAGE *)p;
                    p = (func_801A3BD0_packet *)(tpage + 1);
                    setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
                    addPrim(ot, tpage);
                }
            }
        }
    }
    arg0->unk20 = (s32 *)rec;
    return p;
}
#else
INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A3BD0);
#endif

void *func_801A3EFC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *data = arg0->dispatch;

    data = (s32 *)((u8 *)data + *data);
    arg0->unk20 = data + 3;
    if (data[3] != 0) {
        arg3 = func_801A3890(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20 = data + 4;
    }
    data = arg0->unk20;
    arg0->unk20 = data + 1;
    if (data[1] != 0) {
        arg3 = func_801A3BD0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20 = data + 2;
    }
    return arg3;
}

void *func_801A3FB4(func_801A4480_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A3FB4_rec *rec;
    func_801A3FB4_packet *p;
    func_801A3FB4_packet *poly;
    DR_TWIN *window;
    DR_TPAGE *tpage;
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
    rec = (func_801A3FB4_rec *)(data + 1);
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
        if (!(arg0->unk34 & (FUNC_801A3890_GTE_FLAG_20000 | FUNC_801A3890_GTE_FLAG_40000))) {
            clip = 0;
            gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
            gte_ldv0(&verts[rec->unkA]);
            gte_rtps();
            if (p->unk8 > FUNC_801A3890_SCREEN_WIDTH) {
                clip = FUNC_801A3890_FLAG_1;
            }
            if (p->unk14 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_2;
            }
            if (p->unk20 > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_4;
            }
            if (p->unkA > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_10;
            }
            if (p->unk16 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_20;
            }
            if (p->unk22 > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_40;
            }
            gte_stsxy(&p->unk2C);
            gte_avsz4();
            if (p->unk2C > FUNC_801A3890_SCREEN_WIDTH) {
                clip |= FUNC_801A3890_FLAG_8;
            }
            if (p->unk2E > FUNC_801A3890_SCREEN_HEIGHT) {
                clip |= FUNC_801A3890_FLAG_80;
            }
            if ((clip & (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8)) != (FUNC_801A3890_FLAG_1 | FUNC_801A3890_FLAG_2 | FUNC_801A3890_FLAG_4 | FUNC_801A3890_FLAG_8) &&
                (clip & (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) != (FUNC_801A3890_FLAG_10 | FUNC_801A3890_FLAG_20 | FUNC_801A3890_FLAG_40 | FUNC_801A3890_FLAG_80)) {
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
                p = (func_801A3FB4_packet *)(window + 1);
                ot = &arg1[arg0->unk30 >> arg2];
                setTexWindow(window, &arg0->unk14);
                addPrim(ot, window);
                tpage = (DR_TPAGE *)p;
                p = (func_801A3FB4_packet *)(tpage + 1);
                setDrawTPage(tpage, 0, 1, getTPage(0, 1, 0, 0));
                addPrim(ot, tpage);
                addPrim(ot, poly);
                window = (DR_TWIN *)p;
                p = (func_801A3FB4_packet *)(window + 1);
                setTexWindow(window, &arg0->unk1C);
                addPrim(ot, window);
            }
        }
    }
    arg0->unk24 = (u8 *)rec;
    return p;
}

void *func_801A4480(func_801A4480_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unk24 = (u8 *)arg0->unk0 + arg0->unk0->unk0 + 0x1C;
    return func_801A3FB4(arg0, arg1, arg2, arg3);
}

void func_801A44B8(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801E1398->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801E1398->unk060);
    CompMatrix(&D_801E1398->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

#ifdef NON_MATCHING
s32 func_801A45AC(func_801A45AC_arg0 *arg0) {
    func_801A2398_arg2 req;
    SVECTOR mouth;
    func_801A2398_arg2 burst;
    SVECTOR ground;
    SVECTOR unused; // the original reserves this stack space
    SVECTOR pos;
    VECTOR dir;
    func_801A2398_arg2 pool;
    func_801A3794_arg0 *drop;
    func_801A3650_arg0 *ring;
    func_801A3408_arg0 *splash;
    func_801A35AC_arg0 *spark;
    func_801A4480_arg0 *prim;
    s32 fade;
    u32 time;
    u32 weight;
    s32 wave;
    s32 stretch;
    s32 angle;
    s32 turn;
    s32 radius;

    if (arg0->unkC >= 30) {
        if (arg0->unkC < 34) {
            fade = (arg0->unkC - 30) * 450;
        } else {
            fade = 1800;
            if (arg0->unkC >= 70) {
                fade = (82 - arg0->unkC) * 150;
            }
        }
        func_800C6DB4(fade, 0xF0F0F0);
    }
    time = arg0->unkC - 30;
    if (time < 8) {
        func_801A44B8(&D_801AB1FC, &mouth);
        func_801A31F8(D_801E1398->facing, -0x200, &req.unk0);
        drop = func_800B2A84(&D_801AB1AC, func_801A3794);
        if (drop != NULL) {
            drop->unkC = rand();
            drop->unkE = (rand() & 0x1FF) - 0x100;
            drop->unk10 = mouth;
            drop->unk10.pad = (rand() & 0x7FF) + 0x800;
            func_801A325C((rand() & 0x3FF) - 0x200, rand(), &drop->unk18);
            drop->unk18.vz = -drop->unk18.vz;
            ApplyMatrixSV(&req.unk0, &drop->unk18, &drop->unk18);
            gte_lddp((rand() & 0x7F) + 0x80);
            gte_ldsv(&drop->unk18);
            gte_gpf1();
            gte_stsv(&drop->unk18);
            drop->unk18.pad = 0;
        }
        req.unk0.t[0] = mouth.vx;
        req.unk0.t[1] = mouth.vy;
        req.unk0.t[2] = mouth.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = 0;
        req.unk28 = D_801E13BC->unk3E0C;
        effectPoseWalk(arg0->unk2C, func_801A2398, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 30;
    if (time < 13) {
        weight = (time << 12) / 12;
        wave = rsin(weight / 2);
        if (time == 0) {
            func_801A44B8(&D_801AB1FC, &arg0->unk14);
            arg0->unk24 = arg0->unk14;
        } else {
            effectMatrixSetRotZ(time << 8, &burst.unk0);
            SetRotMatrix(&burst.unk0);
            gte_ldtr(0, 0, 0);
            func_801A3364((s32 *)&D_801A5544, wave);
            LoadAverageShort12(&arg0->unk14, &arg0->unk1C, ONE - weight, weight, &pos);
            pos.vy -= wave >> 3;
            dir.vx = pos.vx - arg0->unk24.vx;
            dir.vy = arg0->unk24.vy - pos.vy;
            dir.vz = arg0->unk24.vz - pos.vz - 100;
            func_800B51F8(&dir, &burst.unk0);
            ring = func_800B2A84(&D_801AB19C, func_801A3650);
            arg0->unk24 = pos;
            if (ring != NULL) {
                angle = rand();
                ring->unkC.vx = rcos(angle) >> 6;
                ring->unkC.vy = rsin(angle) >> 6;
                ring->unkC.vz = 0xFF;
                ApplyMatrixSV(&burst.unk0, &ring->unkC, &ring->unkC);
                ring->unkC.pad = 0;
                ring->unkC.vx += pos.vx;
                ring->unkC.vy += pos.vy;
                ring->unkC.vz += pos.vz;
                ring->unk14.vx = rcos(angle) >> 8;
                ring->unk14.vy = rsin(angle) >> 8;
                ring->unk14.vz = 50;
                ApplyMatrixSV(&burst.unk0, &ring->unk14, &ring->unk14);
                effectPoseInit(&D_801A62EC, ring->unk1C, sizeof(ring->unk1C));
            }
            stretch = rsin(0x400 - (s32)weight / 4) / 2 - 0x800;
            D_801AB1DC.m[2][2] = wave - stretch;
            MulMatrix(&burst.unk0, &D_801AB1DC);
            burst.unk0.t[0] = pos.vx;
            burst.unk0.t[1] = pos.vy;
            burst.unk0.t[2] = pos.vz;
            CompMatrix(&D_800F02C8, &burst.unk0, &burst.unk0);
            SetTransMatrix(&burst.unk0);
            SetRotMatrix(&burst.unk0);
            SetTransMatrix(&burst.unk0);
            prim = func_800B3698(sizeof(func_801A4480_arg0));
            prim->unk1C.w = 0x80;
            prim->unk1C.h = prim->unk14.w = prim->unk14.h = 0x100;
            prim->unk10 = (time * 16) & 0x7F;
            prim->unk0 = &D_801A5544;
            prim->unk1C.x = prim->unk1C.y = prim->unk14.x = prim->unk14.y = 0;
            prim->unk4 = D_801E13BC->unk3E0C;
            D_801E13B8 = func_801A4480(prim, D_800FA5E8->ot, 2, D_801E13B8);
            func_800B36B8(sizeof(func_801A4480_arg0));
        }
    }
    time = arg0->unkC - 38;
    if (time < 26) {
        ((func_801A3408_rot *)&burst.unk0)->words[0] = ((func_801A3408_rot *)&D_800F02C8)->words[0];
        ((func_801A3408_rot *)&burst.unk0)->words[1] = ((func_801A3408_rot *)&D_800F02C8)->words[1];
        ((func_801A3408_rot *)&burst.unk0)->words[2] = ((func_801A3408_rot *)&D_800F02C8)->words[2];
        ((func_801A3408_rot *)&burst.unk0)->words[3] = ((func_801A3408_rot *)&D_800F02C8)->words[3];
        burst.unk0.m[2][2] = D_800F02C8.m[2][2];
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk1C);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(burst.unk0.t);
        burst.unk0.t[0] += D_800F02C8.t[0];
        burst.unk0.t[1] += D_800F02C8.t[1];
        burst.unk0.t[2] += D_800F02C8.t[2];
        burst.unk20 = -0x80;
        burst.unk28 = D_801E13BC->unk3E0C;
        burst.unk24 = 1;
        effectPoseWalk(arg0->unkF4, func_801A2398, (EffectDrawRequest *)&burst);
        if (time < 16 && !(time & 1)) {
            splash = func_800B2A84(&D_801AB17C, func_801A3408);
            if (splash != NULL) {
                splash->unkC = arg0->unk1C;
                splash->unkC.pad = 0;
                turn = rand();
                radius = (rand() & 0x1F) + 0x20;
                splash->unk14.vx = (rsin(turn) * radius) >> 12;
                splash->unk14.vz = (rcos(turn) * radius) >> 12;
                splash->unk14.vy = -(rand() & 0x7F) - 0x40;
                effectPoseInit(&D_801AAC44, splash->unk1C, 0x50);
            }
        }
        if ((u32)(time - 4) < 16) {
            spark = func_800B2A84(&D_801AB18C, func_801A35AC);
            if (spark != NULL) {
                spark->unkC = arg0->unk1C;
                spark->unkC.vx += (rand() & 0x1FF) - 0x100;
                spark->unkC.vy += (rand() & 0x3FF) - 0x200;
                spark->unkC.vz += (rand() & 0x1FF) - 0x100;
                spark->unkC.pad = 0;
            }
        }
    }
    time = arg0->unkC - 44;
    if (time < 38) {
        ground.vx = arg0->unk1C.vx;
        ground.vy = arg0->unk1C.vy - 250;
        ground.vz = arg0->unk1C.vz;
        ((func_801A3408_rot *)&pool.unk0)->words[0] = ((func_801A3408_rot *)&D_800F02C8)->words[0];
        ((func_801A3408_rot *)&pool.unk0)->words[1] = ((func_801A3408_rot *)&D_800F02C8)->words[1];
        ((func_801A3408_rot *)&pool.unk0)->words[2] = ((func_801A3408_rot *)&D_800F02C8)->words[2];
        ((func_801A3408_rot *)&pool.unk0)->words[3] = ((func_801A3408_rot *)&D_800F02C8)->words[3];
        pool.unk0.m[2][2] = D_800F02C8.m[2][2];
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&ground);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(pool.unk0.t);
        pool.unk0.t[0] += D_800F02C8.t[0];
        pool.unk0.t[1] += D_800F02C8.t[1];
        pool.unk0.t[2] += D_800F02C8.t[2];
        pool.unk20 = 0;
        pool.unk28 = D_801E13BC->unk3E0C;
        pool.unk24 = 1;
        effectPoseWalk(arg0->unk2E8, func_801A2398, (EffectDrawRequest *)&pool);
    }
    if (arg0->unkC == 30) {
        func_800C4764(D_801AB08C, 0, 0x80);
    }
    if (arg0->unkC == 62) {
        func_800BFE1C(D_801E1394->anims->parts);
    }
    if (arg0->unkC >= 82) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A45AC);
#endif

s32 func_801A4F38(func_801A4F38_arg0 *arg0) {
    BattleEffectSlot *slot;
    func_801A45AC_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801E13B8 = D_801E13BC->unk416C[0];
    } else {
        arg0->unk10 = 1;
        D_801E13B8 = D_801E13BC->unk416C[1];
    }
    if (arg0->unkC == 1) {
        slot = &D_800EF2D0[D_801E1394->anims->parts[0].half[0].unk0];
        arg0->unkE = 1;
        func_800B2A00(&D_801AB1BC, &D_801E13BC->unk39A0, sizeof(D_801E13BC->unk39A0), 1);
        func_800B2A00(&D_801AB1AC, D_801E13BC->unk38A0, sizeof(D_801E13BC->unk38A0[0]), 8);
        func_800B2A00(&D_801AB19C, D_801E13BC->unk2C60, sizeof(D_801E13BC->unk2C60[0]), 16);
        func_800B2A00(&D_801AB18C, D_801E13BC->unk2BC0, sizeof(D_801E13BC->unk2BC0[0]), 8);
        func_800B2A00(&D_801AB17C, D_801E13BC->unk0, sizeof(D_801E13BC->unk0[0]), 16);
        task = func_800B2A84(&D_801AB1BC, func_801A45AC);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A45AC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        task->unk10 = slot;
        func_800C6DEC(slot, &task->unk1C);
        effectPoseInit(&D_801A6FB4, task->unk2C, sizeof(task->unk2C));
        effectPoseInit(&D_801A8950, task->unkF4, sizeof(task->unkF4));
        effectPoseInit(&D_801A7CDC, task->unk2E8, sizeof(task->unk2E8));
        func_801A32E0(&D_801A5544);
    }
    if (arg0->unkE != 0) {
        running = func_800B2B68(&D_801AB1BC);
        func_800B2B68(&D_801AB1AC);
        func_800B2B68(&D_801AB19C);
        func_800B2B68(&D_801AB18C);
        func_800B2B68(&D_801AB17C);
        if (arg0->unkE != 0 && running == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A5180(EffectAnimSet *arg0) {
    func_801A4F38_arg0 *task;

    func_800BB084(&D_801AD228);
    D_801E13BC = &D_801AD228;
    D_801E1394 = arg0;
    D_801E1398 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB1CC, &D_801E13A4, sizeof(D_801E13A4), 1);
    task = func_800B2A84(&D_801AB1CC, func_801A4F38);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AAD9C);
    return &D_801AB1CC;
}
