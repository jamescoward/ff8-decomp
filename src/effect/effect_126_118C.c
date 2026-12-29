/**
 * @file effect_126_118C.c
 * @brief Electric Discharge
 */
#include "common.h"
#include "effect/effect_126_118C.h"
#include "effect/effect_126_024C.h"

typedef struct func_801A181C_ret {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ DVECTOR unk18;
    /** 0x1C */ u8 pad1C[0x4];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ struct func_801A181C_ret *unk24;
} func_801A181C_ret;

void func_801A2BC8(EffectMesh *arg0, s16 *arg1, s32 arg2, s32 arg3);

static s32 func_801A18D0(void);

#define D_801AAC70_SIZE 128

extern u8 D_801A4FCC[D_801AAC70_SIZE][D_801AAC70_SIZE];

typedef struct func_801A2790_ret {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ u8 padA[0x2];
    /** 0x0C */ s8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ s8 unkE;
    /** 0x0F */ s8 unkF;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ DVECTOR unk18;
    /** 0x1C */ u8 pad1C[0x4];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ struct func_801A2790_ret *unk24;
} func_801A2790_ret;

extern CVECTOR D_801D7450[];

extern CVECTOR D_801A4840;

extern BattleSpriteAnim D_801A39C4;

extern BattleSpriteAnim D_801A3870;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ s8 unkF;
    /** 0x10 */ SVECTOR unk10;
} func_801A128C_arg0;

extern s32 D_801D7460;

static void func_801A118C(DVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rcos(arg0->vx);

    arg1->vy = -rsin(arg0->vx);
    arg1->vx = (-rsin(arg0->vy) * scale) >> 12;
    arg1->vz = (rcos(arg0->vy) * scale) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A121C);

static s32 func_801A128C(func_801A128C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;
    BattleEffectSlot *slot;
    s32 weight;

    if (arg0->unkF != -1 && arg0->unkC < 5) {
        slot = &D_800EF2D0[arg0->unkF];
        slot->flags |= BATTLE_SLOT_FLAG_UNK800;
        weight = rsin(arg0->unkC << 8);
        LoadAverageCol(&D_801D7450[arg0->unkF].r, &D_801A4840.r, ONE - weight, weight, &slot->unk028.cv.r);
    }
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unkE == 0 ? &D_801A3870 : &D_801A39C4;
    head = D_801D7444;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D7444 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D7444);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC > 7 ? 2 : 0;
}

static void func_801A13E4(func_801A181C_ret *arg0, func_801A181C_ret *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 x;
    s32 y;
    s32 absDy;
    s32 absDx;
    s32 length;
    s32 dirX;
    s32 dirY;
    s32 scale;

    if (arg0->unk14 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk14 < 0) {
            return;
        }
        y = arg1->unk10.vx - arg0->unk10.vx;
        absDx = y;
        if (absDx < 0) {
            absDx = -absDx;
        }
        if (absDx > D_801AAC70_SIZE - 1) {
            absDx = D_801AAC70_SIZE - 1;
        }
        x = arg0->unk10.vy - arg1->unk10.vy;
        absDy = x;
        if (absDy < 0) {
            absDy = -absDy;
        }
        if (absDy > D_801AAC70_SIZE - 1) {
            absDy = D_801AAC70_SIZE - 1;
        }
        length = D_801A4FCC[absDy][absDx];
        if (arg2 != NULL) {
            if (length == 0) {
                x = arg3->vx = arg2->vx;
                y = arg3->vy = arg2->vy;
            } else {
                dirX = (x << 12) / length;
                dirY = (y << 12) / length;
                x = dirX + arg2->vx;
                y = dirY + arg2->vy;
                arg3->vx = dirX;
                arg3->vy = dirY;
                if (x == 0 && y == 0) {
                    x = dirX * 2;
                    y = dirY * 2;
                }
                // the match needs length reused here, and the subtraction in its own statement
                length = (x * x + y * y) >> 13;
                length = ONE * 4 - length;
                x = (x * length) >> 13;
                y = (y * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk14 = -1;
                return;
            }
            x = (x << 12) / length;
            y = (y << 12) / length;
            arg3->vx = x;
            arg3->vy = y;
        }
        scale = arg1->unk0.pad * 32 / (arg0->unk14 + 512);
        x = (x * scale) >> 12;
        y = (y * scale) >> 12;
    } else {
        x = y = 0;
    }
    arg0->unk18.vx = arg0->unk10.vx + x;
    arg0->unk10.vx -= x;
    arg0->unk18.vy = arg0->unk10.vy + y;
    arg0->unk10.vy -= y;
}

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A15F8);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A181C);

void func_801A18C4(s32 a0) {
    D_801D7460 = a0;
}

static s32 func_801A18D0(void) {

    D_801D7460 = (D_801D7460 * 128 - D_801D7460 - D_801D7460 - D_801D7460 + 14) & 0x7FFF;
    return D_801D7460;
}

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A18FC);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A203C);

static void func_801A21F8(func_801A2790_ret *arg0, func_801A2790_ret *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 x;
    s32 y;
    s32 absDy;
    s32 absDx;
    s32 length;
    s32 dirX;
    s32 dirY;
    s32 scale;

    if (arg0->unk14 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk14 < 0) {
            return;
        }
        y = arg1->unk10.vx - arg0->unk10.vx;
        absDx = y;
        if (absDx < 0) {
            absDx = -absDx;
        }
        if (absDx > D_801AAC70_SIZE - 1) {
            absDx = D_801AAC70_SIZE - 1;
        }
        x = arg0->unk10.vy - arg1->unk10.vy;
        absDy = x;
        if (absDy < 0) {
            absDy = -absDy;
        }
        if (absDy > D_801AAC70_SIZE - 1) {
            absDy = D_801AAC70_SIZE - 1;
        }
        length = D_801A4FCC[absDy][absDx];
        if (arg2 != NULL) {
            if (length == 0) {
                x = arg3->vx = arg2->vx;
                y = arg3->vy = arg2->vy;
            } else {
                dirX = (x << 12) / length;
                dirY = (y << 12) / length;
                x = dirX + arg2->vx;
                y = dirY + arg2->vy;
                arg3->vx = dirX;
                arg3->vy = dirY;
                if (x == 0 && y == 0) {
                    x = dirX * 2;
                    y = dirY * 2;
                }

                length = (x * x + y * y) >> 13;
                length = ONE * 4 - length;
                x = (x * length) >> 13;
                y = (y * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk14 = -1;
                return;
            }
            x = (x << 12) / length;
            y = (y << 12) / length;
            arg3->vx = x;
            arg3->vy = y;
        }
        scale = arg1->unk2 * 32 / (arg0->unk14 + 1024);
        x = (x * scale) >> 12;
        y = (y * scale) >> 12;
    } else {
        x = y = 0;
    }
    arg0->unk18.vx = arg0->unk10.vx + x;
    arg0->unk10.vx -= x;
    arg0->unk18.vy = arg0->unk10.vy + y;
    arg0->unk10.vy -= y;
}

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A240C);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A2790);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A28D8);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A2BC8);

static void func_801A2D0C(EffectMesh *arg0, s16 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 range;

    arg1 += arg1[arg2 + 1];
    switch (func_801A18D0() & 3) {
    case 0:
        range = 150;
        break;
    case 1:
        range = 180;
        break;
    case 2:
        range = 220;
        break;
    case 3:
        range = 260;
        break;
    }
    if (arg4 != ONE) {
        range = (range * arg4) >> 12;
    }
    func_801A2BC8(arg0, arg1, arg3, range);
}

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A2DF8);

void func_801A33B0(s16 arg0, s16 arg1, MATRIX *arg2) {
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

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A3434);

INCLUDE_ASM("asm/ovl/effect_126/nonmatchings/effect_126_118C", func_801A3750);
