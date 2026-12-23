/**
 * @file effect_136_31F8.c
 * @brief Oil Shot
 */
#include "common.h"
#include "battle.h"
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
    /** 0x00 */ u8 pad0[0x4];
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

extern BattleSpriteAnim D_801A5250;
extern BattleSpriteAnim D_801A5398;
extern u8 D_801AAD9C[];
extern func_800B2A84_List D_801AB1CC;
extern u8 D_801AD228[];
extern EffectAnimSet *D_801E1394;
extern BattleEffectSlot *D_801E1398;
extern func_801A4F38_arg0 D_801E13A4;
extern void *D_801E13B8;
extern u8 *D_801E13BC;

void func_801A31F8(s16 arg0, s16 arg1, MATRIX *arg2);
void func_801A325C(s32 arg0, s32 arg1, SVECTOR *arg2);
void func_801A32E0(func_801A32E0_arg0 *arg0);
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

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A3364);

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A3408);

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

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A3650);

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

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A3BD0);

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A3EFC);

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A3FB4);

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A4480);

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

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A45AC);

INCLUDE_ASM("asm/ovl/effect_136/nonmatchings/effect_136_31F8", func_801A4F38);

func_800B2A84_List *func_801A5180(EffectAnimSet *arg0) {
    func_801A4F38_arg0 *task;

    func_800BB084(D_801AD228);
    D_801E13BC = D_801AD228;
    D_801E1394 = arg0;
    D_801E1398 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AB1CC, &D_801E13A4, sizeof(D_801E13A4), 1);
    task = func_800B2A84(&D_801AB1CC, func_801A4F38);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AAD9C);
    return &D_801AB1CC;
}
