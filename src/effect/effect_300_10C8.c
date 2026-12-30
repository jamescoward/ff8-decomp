/**
 * @file effect_300_10C8.c
 * @brief Bad Breath (Quistis)
 */
#include "common.h"
#include "effect/effect_300_10C8.h"
#include "effect/lib/fill.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object12b.h"

extern BattleSpriteAnim D_801A4928;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
} func_801A1CEC_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4[1];
} func_801A2898_arg0_unk4;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ func_801A2898_arg0_unk4 unk4;
} func_801A2898_arg0;

typedef struct {
    /** 0x0000 */ u8 unk0[64][0x20];
    /** 0x0800 */ u8 unk800[0x5C];
    /** 0x085C */ SVECTOR unk85C[145];
    /** 0x0CE4 */ u8 unkCE4[0x1A2C - 0xCE4];
    /** 0x1A2C */ u8 unk1A2C[2][0x10000];
} D_801AC37C_data;

extern D_801AC37C_data *D_801DD170;

extern DVECTOR D_801A837C[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A2918_arg0;

extern func_801A2918_arg0 D_801DD110;

extern BattleEffectSlot *D_801DD104;

extern EffectAnimSet *D_801DD100;

extern D_801AC37C_data D_801AC37C;

extern func_800B2A84_List D_801A8364;

extern u8 D_801A8084[];

s32 func_801A2918(func_801A2918_arg0 *arg0);

typedef struct {
    /** 0x0 */ s32 unk0[3];
    /** 0xC */ s32 unkC[1]; // variable length
} func_801A1BE0_block;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ u8 pad04[0x24 - 0x04];
    /** 0x24 */ s32 *unk24;
} func_801A1BE0_arg0;

void *func_801A10C8(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A15D8(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
static POLY_F4 *func_801A21C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7);
static void func_801A1F34(func_801A2898_arg0 *arg0, s32 arg1);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A10C8);

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A15D8);

void *func_801A1BE0(func_801A1BE0_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A1BE0_block *block = (func_801A1BE0_block *)((u8 *)arg0->unk0 + *arg0->unk0);

    arg0->unk24 = block->unkC;
    arg3 = func_801A10C8(arg0, arg1, arg2, arg3);
    arg0->unk24 += 3;
    return func_801A15D8(arg0, arg1, arg2, arg3);
}

void func_801A1C5C(s32 arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        BattleEffectSlot *slot = &D_800EF2D0[i];

        if ((slot->flags & BATTLE_SLOT_FLAG_UNK02) &&
            !(slot->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK01 | BATTLE_SLOT_UNK8_FLAG_UNK02)) && slot != D_801DD104) {
            func_800C2AB0(slot, arg0);
        }
    }
}

static s32 func_801A1CEC(func_801A1CEC_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));
    void *head;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim->anim = &D_801A4928;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    head = D_801DD124;
    D_801DD124 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk10.vy -= 16;
    return ++arg0->unkC > 17 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A1DAC);

static void func_801A1F34(func_801A2898_arg0 *arg0, s32 arg1) {
    func_801A2898_arg0_unk4 *part;
    SVECTOR *vertex;
    SVECTOR *out;
    DVECTOR *entry;
    s32 scale;
    s32 count;

    part = &arg0->unk4;
    arg0 = (func_801A2898_arg0 *)part; // The match needs the stepped pointer stored in arg0: reading part directly folds the offset into the field address.
    vertex = part->unk4;
    count = part->unk0;
    out = D_801DD170->unk85C;
    // The match needs the count to go down.
    do {
        gte_ldv0(vertex);
        gte_rt();
        gte_stsv(out);
        scale = D_801A837C[(vertex->pad & 0xFFE) >> 1].vx >> 4;
        entry = &D_801A837C[(vertex->pad * 2 + arg1) & 0xFFF];
        out->vy -= (entry->vx * scale) >> 12;
        out->vx += (entry->vy * scale) >> 12;
        vertex++;
        out++;
        count--;
    } while (count != 0);
}

void func_801A2018(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801DD104->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801DD104->unk060);
    CompMatrix(&D_801DD104->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

POLY_F4 *func_801A210C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

static POLY_F4 *func_801A21C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, POLY_F4 *arg7) {
    if (arg0 < arg4) {
        return func_801A210C(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg7);
    }
    if (arg0 >= arg5 + arg4) {
        return func_801A210C(arg1, arg2, arg3, ONE - ((arg0 + 1 - (arg5 + arg4)) << 12) / arg6, arg7);
    }
    return func_801A210C(arg1, arg2, arg3, ONE, arg7);
}

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A227C);

void func_801A2814(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 i;
    s32 sine;
    s32 cosine;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *words++ = 0;
    }
    sine = rsin(arg0);
    cosine = rcos(arg0);
    arg2->m[2][0] = sine;
    arg2->m[0][0] = cosine;
    arg2->m[1][1] = arg1;
    arg2->m[0][2] = -sine;
    arg2->m[2][2] = cosine;
}

void func_801A2898(func_801A2898_arg0 *arg0) {
    SVECTOR *v = &arg0->unk4.unk4[2];
    s32 max = v->vz;
    s32 min = max;
    s32 i = arg0->unk4.unk0 - 1;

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
    i = arg0->unk4.unk0;
    v = arg0->unk4.unk4;
    do {
        v->pad = (v->vz << 12) / max;
        i--;
        v++;
    } while (i != 0);
}

INCLUDE_ASM("asm/ovl/effect_300/nonmatchings/effect_300_10C8", func_801A2918);

func_800B2A84_List *func_801A2CE4(EffectAnimSet *arg0) {
    func_801A2918_arg0 *task;

    func_800BB084(&D_801AC37C);
    D_801DD170 = &D_801AC37C;
    D_801DD100 = arg0;
    D_801DD104 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8364, &D_801DD110, sizeof(D_801DD110), 1);
    task = func_800B2A84(&D_801A8364, func_801A2918);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    func_800C3BE0(D_801A8084);
    return &D_801A8364;
}
