/**
 * @file effect_275_118C.c
 * @brief Electrocute (Quistis)
 */
#include "common.h"
#include "effect/effect_275_118C.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_275_024C.h"
#include "effect/gte_func_801A459C.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s32 unkC[50];
} func_801A121C_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR *unk8;
} func_801A121C_req;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ s8 unkF;
    /** 0x10 */ SVECTOR unk10;
} func_801A128C_arg0;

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

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A181C_ret *unk10;
    /** 0x14 */ func_801A181C_ret *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
} func_801A18FC_arg0;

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

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ s16 *unk18;
    /** 0x1C */ func_801A2790_ret *unk1C;
    /** 0x20 */ func_801A2790_ret *unk20;
    /** 0x24 */ EffectMesh *unk24;
} func_801A28D8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ struct EffectMesh unk14[2];
} func_801A2DF8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A3408_arg0;

#define D_801ACC70_UNK22D4_COUNT 512
#define D_801ACC70_UNK72D4_COUNT 512

typedef struct {
    /** 0x00000 */ func_801A121C_arg0 unk0[8];
    /** 0x006A0 */ func_801A128C_arg0 unk6A0[32];
    /** 0x009A0 */ func_801A28D8_arg0 unk9A0[64];
    /** 0x013A0 */ func_801A18FC_arg0 unk13A0[64];
    /** 0x022A0 */ func_801A2DF8_arg0 unk22A0;
    /** 0x022D4 */ func_801A181C_ret unk22D4[D_801ACC70_UNK22D4_COUNT];
    /** 0x072D4 */ func_801A2790_ret unk72D4[D_801ACC70_UNK72D4_COUNT];
    /** 0x0C2D4 */ func_801A181C_ret *unkC2D4;
    /** 0x0C2D8 */ func_801A2790_ret *unkC2D8;
    /** 0x0C2DC */ SVECTOR unkC2DC[51];
    /** 0x0C474 */ u8 unkC474[2][0x10000];
} D_801ACC70_Struct;

#define D_801AAC70_COUNT 4096
#define D_801AAC70_SIZE 128

extern BattleSpriteAnim D_801A3920;
extern BattleSpriteAnim D_801A3A74;
extern EffectPoseModel D_801A3B50;
extern func_800B3B54_arg2 D_801A4560;
s32 func_801A3408(func_801A3408_arg0 *arg0);

extern u8 D_801A60D4[];
extern u8 D_801A62BC[];
extern s32 D_801A6550;
extern func_800B2A84_List D_801A6554;
extern func_800B2A84_List D_801A6564;
extern func_800B2A84_List D_801A6574;
extern func_800B2A84_List D_801A6584;
extern func_800B2A84_List D_801A6594;
extern func_800B2A84_List D_801A65A4;
extern SVECTOR D_801A65B4;
extern CVECTOR D_801A65BC;
extern u8 D_801A65C0[6];
extern s16 D_801A65C8[];
extern u8 D_801A6C70[D_801AAC70_SIZE][D_801AAC70_SIZE];
extern u16 D_801AAC70[D_801AAC70_COUNT];
extern D_801ACC70_Struct D_801ACC70;
extern s32 D_801D90E4;
extern EffectAnimSet *D_801D90E8;
extern BattleEffectSlot *D_801D90EC;
extern func_801A3408_arg0 D_801D90F4;
extern CVECTOR D_801D9114[];
extern D_801ACC70_Struct *D_801D9144;

extern s32 D_801D9148;

static void func_801A118C(DVECTOR *arg0, SVECTOR *arg1);
static s32 func_801A121C(func_801A121C_arg0 *arg0);
static s32 func_801A128C(func_801A128C_arg0 *arg0);
static void func_801A13E4(func_801A181C_ret *arg0, func_801A181C_ret *arg1, DVECTOR *arg2, DVECTOR *arg3);
static void func_801A21F8(func_801A2790_ret *arg0, func_801A2790_ret *arg1, DVECTOR *arg2, DVECTOR *arg3);
static void func_801A15F8(func_801A181C_ret *arg0, s32 arg1, s32 arg2);
static func_801A181C_ret *func_801A181C(SVECTOR *arg0, s32 arg1);
static void func_801A18C4(s32 arg0);
static func_801A181C_ret *func_801A203C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
static s32 func_801A18FC(func_801A18FC_arg0 *arg0);
static void func_801A240C(EffectMesh *arg0, func_801A2790_ret *arg1, s32 arg2);
static void func_801A2BC8(EffectMesh *arg0, s16 *arg1, s32 arg2, s32 arg3);
static s32 func_801A28D8(func_801A28D8_arg0 *arg0);
static void func_801A2D0C(EffectMesh *arg0, s16 *arg1, s32 arg2, s32 arg3, s32 arg4);
static s32 func_801A2DF8(func_801A2DF8_arg0 *arg0);

static func_801A2790_ret *func_801A2790(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5);

static void func_801A118C(DVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rcos(arg0->vx);

    arg1->vy = -rsin(arg0->vx);
    arg1->vx = (-rsin(arg0->vy) * scale) >> 12;
    arg1->vz = (rcos(arg0->vy) * scale) >> 12;
}

static s32 func_801A121C(func_801A121C_arg0 *arg0) {
    func_801A121C_req req;

    func_800C6DEC(D_801D90EC, &req.unk0);
    req.unk0.vy += 200;
    req.unk8 = D_801D9144->unkC2DC;
    return effectPoseWalk(arg0->unkC, func_801A03E0, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

static s32 func_801A128C(func_801A128C_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head; // never used, but the compiled code only matches the original with it
    BattleEffectSlot *slot;
    s32 weight;

    if (arg0->unkF != -1 && arg0->unkC < 5) {
        slot = &D_800EF2D0[arg0->unkF];
        slot->flags |= BATTLE_SLOT_FLAG_UNK800;
        weight = rsin(arg0->unkC << 8);
        LoadAverageCol(&D_801D9114[arg0->unkF].r, &D_801A65BC.r, ONE - weight, weight, &slot->unk028.cv.r);
    }
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unkE == 0 ? &D_801A3920 : &D_801A3A74;
    head = D_801D9108;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801D9108 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D9108);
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
        length = D_801A6C70[absDy][absDx];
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

static void func_801A15F8(func_801A181C_ret *arg0, s32 arg1, s32 arg2) {
    DVECTOR dir;
    func_801A181C_ret *entry;
    func_801A181C_ret *next;
    POLY_GT4 *prim;
    u32 *ot;
    s32 color;
    s32 i;

    entry = arg0;
    func_801A13E4(entry, entry->unk24, NULL, &dir);
    entry = entry->unk24;
    // the match needs both loops to count down and to end on i != -1
    for (i = arg1 - 3; i != -1; i--) {
        func_801A13E4(entry, entry->unk24, &dir, &dir);
        entry = entry->unk24;
    }
    func_801A13E4(entry, NULL, &dir, NULL);

    arg2 = (arg2 + 192) << 8;
    entry = arg0;
    for (i = arg1 - 2; i != -1; i--) {
        next = entry->unk24;
        if (entry->unk14 > 0 && next->unk14 > 0) {
            prim = D_801D9108;
            D_801D9108 = prim + 1;
            // x and y are copied as one word, and u, v and the CLUT or texture page are stored as one
            *(s32 *)&prim->x0 = *(s32 *)&entry->unk10;
            *(s32 *)&prim->x1 = *(s32 *)&entry->unk18;
            *(u32 *)&prim->u0 = arg2 | (getClut(320, 244) << 16) | 8;
            *(u32 *)&prim->u1 = arg2 | (getTPage(1, 1, 448, 256) << 16) | 56;
            // the match needs these two signed, u16 loads the constants with another instruction
            *(s16 *)&prim->u2 = arg2 | 8;
            *(s16 *)&prim->u3 = arg2 | 56;
            *(s32 *)&prim->x2 = *(s32 *)&next->unk10;
            *(s32 *)&prim->x3 = *(s32 *)&next->unk18;
            color = entry->unk20 >> 4;
            // r, g, b and code in one store
            *(u32 *)&prim->r0 = *(u32 *)&prim->r1 = (color << 16) | (color << 8) | color;
            color = next->unk20 >> 4;
            *(u32 *)&prim->r2 = *(u32 *)&prim->r3 = (color << 16) | (color << 8) | color;
            setPolyGT4(prim);
            setSemiTrans(prim, 1);
            ot = &D_800FA5E8->ot[(entry->unk14 + next->unk14) >> 3];
            addPrim(ot, prim);
        }
        entry = next;
    }
}

static func_801A181C_ret *func_801A181C(SVECTOR *arg0, s32 arg1) {
    func_801A181C_ret *entry;
    s32 i;

    if (D_801D9144->unkC2D4 != NULL) {
        entry = D_801D9144->unkC2D4;
        D_801D9144->unkC2D4 = NULL;
    } else {
        entry = D_801D9144->unk22D4;
        // the match needs i to count down, and the test for -1 inside a while (1)
        i = D_801ACC70_UNK22D4_COUNT;
        while (1) {
            if (entry->unk0.pad == -1) {
                break;
            }
            entry++;
            i--;
            if (i == 0) {
                return NULL;
            }
        }
    }
    entry->unk0 = *arg0;
    entry->unk0.pad = arg1;
    entry->unk8.pad = 2;
    entry->unk20 = 0x200;
    entry->unk22 = 0x300;
    entry->unk24 = NULL;
    return entry;
}

static void func_801A18C4(s32 arg0) {
    D_801D9148 = arg0;
}

static s32 func_801A18D0(void) {

    D_801D9148 = (D_801D9148 * 128 - D_801D9148 - D_801D9148 - D_801D9148 + 14) & 0x7FFF;
    return D_801D9148;
}

static s32 func_801A18FC(func_801A18FC_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR target;
    SVECTOR dir;
    func_801A181C_ret *entry;
    func_801A181C_ret *branch;
    func_801A128C_arg0 *spark;
    s32 x;
    s32 y;
    s16 pad;
    s16 weight;
    s32 i;

    // The match needs both counted loops to count down.
    for (i = 8; i != 0; i--) {
        if (arg0->unk18.pad >= ONE) {
            continue;
        }
        arg0->unk18.pad += arg0->unk20.pad;
        arg0->unk18.vx += arg0->unk28.vx;
        arg0->unk18.vy += arg0->unk28.vy;
        arg0->unk18.vz += arg0->unk28.vz;
        arg0->unk28.vx += (func_801A18D0() & 0x7F) - 64;
        arg0->unk28.vy += (func_801A18D0() & 0x7F) - 64;
        arg0->unk28.vz += (func_801A18D0() & 0x7F) - 64;
        if (func_801A18D0() < 0x1000) {
            arg0->unk18.vx += (func_801A18D0() & 0x1FF) - 256;
            arg0->unk18.vy += (func_801A18D0() & 0x1FF) - 256;
            arg0->unk18.vz += (func_801A18D0() & 0x1FF) - 256;
        }
        gte_lddp(ONE - arg0->unk18.pad);
        gte_ldsv(&arg0->unk18);
        gte_gpf1();
        gte_lddp(arg0->unk18.pad);
        gte_ldsv(&arg0->unk20);
        gte_gpl1();
        gte_stsv(&pos);
        if (arg0->unk18.pad >= ONE) {
            if (arg0->unk30.pad >= 0) {
                if (func_801A18D0() < D_801A6550) {
                    func_800C6D3C(0, 1, 0, 0x40);
                    D_801A6550 = 0x1000;
                } else {
                    D_801A6550 += 0x1000;
                }
                spark = func_800B2A84(&D_801A6564, func_801A128C);
                if (spark != NULL) {
                    spark->unkC = 0;
                    spark->unk10 = pos;
                    spark->unkE = 0;
                    spark->unk10.pad = arg0->unk38 << 4;
                    spark->unkF = arg0->unk30.pad;
                }
            } else if (pos.vy >= 0) {
                spark = func_800B2A84(&D_801A6564, func_801A128C);
                if (spark != NULL) {
                    spark->unkC = 0;
                    spark->unk10 = pos;
                    spark->unkE = 1;
                    spark->unk10.pad = arg0->unk38 << 5;
                    spark->unkF = arg0->unk30.pad;
                }
            }
        }
        entry = func_801A181C(&pos, arg0->unk38);
        if (entry == NULL) {
            arg0->unk18.pad = ONE;
            continue;
        }
        arg0->unkE++;
        arg0->unk14->unk24 = entry;
        arg0->unk14 = entry;
        pad = entry->unk8.pad;
        weight = D_801AAC70[(arg0->unk18.pad >> 1) & 0xFFF];
        gte_lddp(weight);
        gte_ldsv(&arg0->unk30);
        gte_gpf1();
        gte_lddp(ONE - weight);
        gte_ldsv(&D_801A65B4);
        gte_gpl1();
        gte_stsv(&entry->unk8);
        entry->unk8.pad = pad;
        if (arg0->unk18.pad < 0xC00 && func_801A18D0() < arg0->unk28.pad * 0x2000) {
            // The match needs a copy of each part of pos and the brackets around + 512.
            x = pos.vx;
            target.vx = func_801A18D0() > 0x4000 ? x - ((func_801A18D0() & 0x1FF) + 512) : x + ((func_801A18D0() & 0x1FF) + 512);
            y = pos.vy;
            target.vy = func_801A18D0() > 0x4000 ? y - ((func_801A18D0() & 0x1FF) + 512) : y + ((func_801A18D0() & 0x1FF) + 512);
            target.vz = pos.vz - (func_801A18D0() & 0x3FF) - 1024;
            dir.vx = arg0->unk28.vx + (func_801A18D0() & 0x1FF) - 256;
            dir.vy = arg0->unk28.vy + (func_801A18D0() & 0x1FF) - 256;
            dir.vz = arg0->unk28.vz + (func_801A18D0() & 0x1FF) - 256;
            branch = func_801A203C(&dir, &pos, &target, &arg0->unk30, -1, arg0->unk18.pad, 512, arg0->unk38 >> 1, arg0->unk3A, 0);
            if (branch != NULL) {
                branch->unk8 = entry->unk8;
            }
            arg0->unk28.pad--;
        }
    }
    entry = arg0->unk10;
    do {
        if (entry->unk20 > 0) {
            entry->unk20 += entry->unk22;
            if (entry->unk20 <= 0) {
                entry->unk20 = 0;
            } else if (entry->unk8.pad == 0 || entry->unk22 > 0) {
                if (entry->unk22 >= -383) {
                    entry->unk22 -= 320;
                }
            } else {
                entry->unk8.pad--;
            }
        }
        entry = entry->unk24;
    } while (entry != NULL);
    entry = arg0->unk10;
    do {
        gte_ldv0(&entry->unk0);
        gte_rtps();
        gte_stsxy(&entry->unk10);
        gte_stszotz(&entry->unk14); // stores a whole word, so pad16 is written too
        entry = entry->unk24;
    } while (entry != NULL);
    if (arg0->unkE >= 2) {
        func_801A15F8(arg0->unk10, arg0->unkE, arg0->unk3A);
    }
    entry = arg0->unk10;
    do {
        entry->unk0.vx += entry->unk8.vx;
        entry->unk0.vy += entry->unk8.vy;
        entry->unk0.vz += entry->unk8.vz;
        entry = entry->unk24;
    } while (entry != NULL);
loop: // the match needs a goto, a while or do loop moves the constants out of the loop
    entry = arg0->unk10;
    if (entry->unk20 != 0) {
        return 0;
    }
    if (entry->unk24->unk20 != 0) {
        return 0;
    }
    D_801D9144->unkC2D4 = entry;
    entry->unk0.pad = -1;
    arg0->unk10 = entry->unk24;
    arg0->unkE--;
    if (arg0->unkE >= 2) {
        goto loop;
    }
    return 2;
}

static func_801A181C_ret *func_801A203C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    func_801A181C_ret *entry;
    func_801A18FC_arg0 *task;

    entry = func_801A181C(arg1, arg7);
    if (entry != NULL) {
        task = func_800B2A84(&D_801A6584, func_801A18FC);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A18FC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkC = 0;
            task->unk18 = *arg1;
            task->unk20 = *arg2;
            task->unk28 = *arg0;
            task->unk18.pad = arg5;
            task->unk20.pad = arg6;
            task->unk28.pad = arg9;
            task->unk10 = task->unk14 = entry;
            task->unkE = 1;
            if (arg3 == NULL) {
                task->unk30.vx = (func_801A18D0() & 0xFF) - 128;
                task->unk30.vy = (func_801A18D0() & 0xFF) - 128;
                task->unk30.vz = (func_801A18D0() & 0xFF) - 128;
            } else {
                task->unk30 = *arg3;
            }
            task->unk30.pad = arg4;
            task->unk38 = arg7;
            task->unk3A = arg8;
            return entry;
        }
        entry->unk0.pad = -1;
    }
    return NULL;
}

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
        length = D_801A6C70[absDy][absDx];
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

static void func_801A240C(EffectMesh *arg0, func_801A2790_ret *arg1, s32 arg2) {
    DVECTOR dir;
    SVECTOR pos;
    EffectJoint *joints = arg0->skeleton->joints;
    s16 *verts = (s16 *)arg0->parts; // the match needs this read before the loop
    MATRIX *joint;
    func_801A2790_ret *entry;
    func_801A2790_ret *next;
    POLY_GT4 *prim;
    u32 *ot;
    s32 color;
    s32 i;

    entry = arg1;
    do {
        joint = &joints[entry->unkF].mtx;
        gte_SetRotMatrix(joint);
        gte_SetTransMatrix(joint);
        gte_func_801A459C(&verts[entry->unk0]);
        gte_rt();
        gte_stsv(&pos);
        pos.vx += entry->unk4;
        pos.vy += entry->unk6;
        pos.vz += entry->unk8;
        gte_SetRotMatrix(&D_800F02C8);
        gte_SetTransMatrix(&D_800F02C8);
        gte_ldv0(&pos);
        gte_rtps();
        gte_stsxy(&entry->unk10);
        gte_stszotz(&entry->unk14); // stores a whole word, so pad16 is written too
        entry = entry->unk24;
    } while (entry != NULL);
    entry = arg1;
    func_801A21F8(entry, entry->unk24, NULL, &dir);
    entry = entry->unk24;
    // the match needs both loops to count down and to end on i != -1
    for (i = arg2 - 3; i != -1; i--) {
        func_801A21F8(entry, entry->unk24, &dir, &dir);
        entry = entry->unk24;
    }
    func_801A21F8(entry, NULL, &dir, NULL);

    entry = arg1;
    for (i = arg2 - 2; i != -1; i--) {
        next = entry->unk24;
        if (entry->unk14 > 0 && next->unk14 > 0) {
            prim = D_801D9108;
            D_801D9108 = prim + 1;
            // x and y are copied as one word, and u, v and the CLUT or texture page are stored as one
            *(s32 *)&prim->x0 = *(s32 *)&entry->unk10;
            *(s32 *)&prim->x1 = *(s32 *)&entry->unk18;
            *(u32 *)&prim->u0 = (getClut(320, 244) << 16) | (192 << 8) | 8;
            *(u32 *)&prim->u1 = (getTPage(1, 1, 448, 256) << 16) | (192 << 8) | 56;
            // the match needs these two signed, u16 loads the constants with another instruction
            *(s16 *)&prim->u2 = (192 << 8) | 8;
            *(s16 *)&prim->u3 = (192 << 8) | 56;
            *(s32 *)&prim->x2 = *(s32 *)&next->unk10;
            *(s32 *)&prim->x3 = *(s32 *)&next->unk18;
            color = entry->unk20 >> 4;
            // r, g, b and code in one store
            *(u32 *)&prim->r0 = *(u32 *)&prim->r1 = (color << 16) | (color << 8) | color;
            color = next->unk20 >> 4;
            *(u32 *)&prim->r2 = *(u32 *)&prim->r3 = (color << 16) | (color << 8) | color;
            setPolyGT4(prim);
            setSemiTrans(prim, 1);
            ot = &D_800FA5E8->ot[(entry->unk14 + next->unk14) >> 4];
            addPrim(ot, prim);
        }
        entry = next;
    }
}

static func_801A2790_ret *func_801A2790(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5) {
    func_801A2790_ret *entry;
    s32 i;

    if (D_801D9144->unkC2D8 != NULL) {
        entry = D_801D9144->unkC2D8;
        D_801D9144->unkC2D8 = NULL;
    } else {
        entry = D_801D9144->unk72D4;
        // The match needs i to count down, and the test for -1 inside a while (1).
        i = D_801ACC70_UNK72D4_COUNT;
        while (1) {
            if (entry->unk0 == -1) {
                break;
            }
            entry++;
            i--;
            if (i == 0) {
                return NULL;
            }
        }
    }
    entry->unk4 = entry->unk6 = entry->unk8 = 0;
    if (arg3 != 0) {
        entry->unkC = ((func_801A18D0() + func_801A18D0()) >> 10) - 32;
        entry->unkD = ((func_801A18D0() + func_801A18D0()) >> 10) - 32;
        entry->unkE = ((func_801A18D0() + func_801A18D0()) >> 10) - 32;
    } else {
        entry->unkC = entry->unkD = entry->unkE = 0;
    }
    entry->unkF = arg0;
    entry->unk0 = arg1;
    entry->unk2 = arg2;
    entry->unk20 = arg4;
    entry->unk22 = arg5;
    entry->unk24 = NULL;
    return entry;
}

static s32 func_801A28D8(func_801A28D8_arg0 *arg0) {
    func_801A2790_ret *entry;
    s16 joint;
    s16 vertex;
    s32 value;
    s16 step;
    s32 i;
    s32 moving;

    // The match needs the count to go down.
    i = arg0->unkC;
    do {
        moving = 1;
        if (arg0->unk18 == NULL) {
            continue;
        }
        while (1) {
            joint = *arg0->unk18++;
            value = joint;
            if (value >= 0) {
                break;
            }
            func_801A2BC8(arg0->unk24, arg0->unk18, arg0->unkC, arg0->unk10);
            arg0->unk18 -= value + 1;
        }
        vertex = *arg0->unk18++;
        step = *arg0->unk18;
        if (step < 0) {
            step = arg0->unk18[-step];
        }
        if (step == 0x7FFF) {
            if (arg0->unkE < 4) {
                goto stop; // the match needs this jump into the test below
            }
            arg0->unk18 = NULL;
            moving = 0;
        }
        entry = func_801A2790(value, vertex, arg0->unk10 + ((func_801A18D0() * arg0->unk10) >> 15), moving, arg0->unk12, arg0->unk14);
        if (entry == NULL) {
        stop:
            entry = arg0->unk1C;
            D_801D9144->unkC2D8 = entry;
            do {
                entry->unk0 = -1;
                entry = entry->unk24;
            } while (entry != NULL);
            return 2;
        }
        arg0->unk20->unk24 = entry;
        arg0->unk20 = entry;
        arg0->unkE++;
    } while (--i != 0);
    entry = arg0->unk1C;
    do {
        entry->unk4 += entry->unkC;
        entry->unk6 += entry->unkD;
        entry->unk8 += entry->unkE;
        if (entry->unk20 > 0) {
            entry->unk20 += entry->unk22;
            if (entry->unk20 <= 0) {
                entry->unk20 = 0;
            }
        }
        entry = entry->unk24;
    } while (entry != NULL);
    if (arg0->unkE >= 2) {
        func_801A240C(arg0->unk24, arg0->unk1C, arg0->unkE);
    }
    // The match needs a goto here; a loop statement swaps two registers.
next_entry:
    entry = arg0->unk1C;
    if (entry->unk20 >= 17) {
        return 0;
    }
    if (entry->unk24->unk20 >= 17) {
        return 0;
    }
    D_801D9144->unkC2D8 = entry;
    entry->unk0 = -1;
    arg0->unk1C = entry->unk24;
    if (--arg0->unkE >= 2) {
        goto next_entry;
    }
    return 2;
}

static void func_801A2BC8(EffectMesh *arg0, s16 *arg1, s32 arg2, s32 arg3) {
    s16 joint;
    s16 vertex;
    s16 depth;
    s16 step;
    func_801A2790_ret *entry;
    func_801A28D8_arg0 *task;

    depth = (func_801A18D0() & 0x3FF) + (func_801A18D0() & 0x1FF) + 0x100;
    step = -(depth >> 3);
    joint = *arg1++;
    vertex = *arg1++;
    entry = func_801A2790(joint, vertex, arg3, 0, depth, step);
    if (entry != NULL) {
        task = func_800B2A84(&D_801A6574, func_801A28D8);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A28D8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk20 = entry;
            task->unk1C = entry;
            task->unk12 = depth;
            task->unk14 = step;
            task->unk18 = arg1;
            task->unk24 = arg0;
            task->unkC = arg2;
            task->unk10 = arg3;
            task->unkE = 1;
        } else {
            entry->unk0 = -1;
            D_801D9144->unkC2D8 = entry;
        }
    }
}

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

static s32 func_801A2DF8(func_801A2DF8_arg0 *arg0) {
    s32 unused[4]; // never used, but the stack frame only matches the original with it
    SVECTOR centre;
    DVECTOR angles;
    SVECTOR from;
    SVECTOR to;
    SVECTOR dir;
    SVECTOR dir2;
    SVECTOR from2;
    SVECTOR to2;
    func_801A181C_ret *entry;
    BattleEffectSlot *slot;
    s32 level;
    u32 time;

    if (arg0->unkC < 4) {
        level = arg0->unkC << 9;
        if (D_801D90E4 < level) {
            D_801D90E4 = level;
        }
    } else if (arg0->unkC > 60) {
        level = (64 - arg0->unkC) << 9;
        if (D_801D90E4 < level) {
            D_801D90E4 = level;
        }
    } else if (D_801D90E4 < 0x800) {
        D_801D90E4 = 0x800;
    }
    time = arg0->unkC;
    if (time < 8 && !(time & 1)) {
        func_801A2D0C(D_801D90EC->unk060.mesh, D_801A65C8, time % (u32)D_801A65C8[0], 3, ONE);
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(D_801D90EC, &centre);
        func_800C4784(D_801A62BC, 0x100, &centre);
    }
    time = arg0->unkC - 8;
    if (time < 64 && !(time & 1)) {
        func_801A2D0C(D_801D90EC->unk060.mesh, D_801A65C8, func_801A18D0() * D_801A65C8[0] >> 15, 3, ONE);
    }
    if (time < 12) {
        func_800C6DEC(D_801D90EC, &from);
        angles.vx = (func_801A18D0() & 0x3FF) + 0x100;
        angles.vy = (time << 10) / 12 + 0x600;
        func_801A118C(&angles, &to);
        from.vx += to.vx >> 8;
        from.vy += to.vy >> 8;
        from.vz += to.vz >> 8;
        to.vx += from.vx;
        to.vy += from.vy;
        to.vz += from.vz;
        dir.vx = (func_801A18D0() & 0x7F) - 64;
        dir.vy = (func_801A18D0() & 0x7F) - 64;
        dir.vz = (func_801A18D0() & 0x7F) - 64;
        entry = func_801A203C(&dir, &from, &to, NULL, -1, 0, 256, 250, func_801A18D0() & 1, 3);
        if (entry != NULL) {
            entry->unk8 = D_801A65B4;
        }
    }
    time = arg0->unkC - 14;
    if (time < 30) {
        if (!(time & 1)) {
            func_800B3960(D_801D90EC, D_801A65C0[func_801A18D0() * sizeof(D_801A65C0) >> 15], 0, &from2);
            func_800C6DEC(D_801D90EC, &dir2);
            do {
                slot = &D_800EF2D0[D_801D90E8->anims->parts[arg0->unk10++].half[0].unk0];
                if (arg0->unk10 >= arg0->unkE) {
                    arg0->unk10 = 0;
                }
            } while (!(slot->flags & BATTLE_SLOT_FLAG_UNK02));
            func_800B3960(slot, func_801A18D0() * slot->unk060.mesh->skeleton->count >> 15, 0, &to2);
            dir2.vx = from2.vx - dir2.vx;
            dir2.vy = from2.vy - dir2.vy;
            if (dir2.vy > 0) {
                dir2.vy >>= 3;
            } else {
                dir2.vy >>= 1;
            }
            dir2.vz = from2.vz - dir2.vz;
            dir2.vz >>= 2;
            entry = func_801A203C(&dir2, &from2, &to2, NULL, slot - D_800EF2D0, 0, 256, 250, func_801A18D0() & 1, 3);
            if (entry != NULL) {
                entry->unk8 = D_801A65B4;
            }
        }
        if (!(time & 3)) {
            func_801A121C_arg0 *task = func_800B2A84(&D_801A6554, func_801A121C);

            effectPoseInit(&D_801A3B50, task->unkC, sizeof(task->unkC));
        }
    }
    if (arg0->unkC == 44) {
        func_800C00D8(D_801D90E8->anims->parts, D_801D90E8->anims->unk010);
    }
    if (arg0->unkC > 63) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

void func_801A3384(s16 arg0, s16 arg1, MATRIX *arg2) {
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

s32 func_801A3408(func_801A3408_arg0 *arg0) {
    func_801A2DF8_arg0 *task;
    func_801A2790_ret *leaf;
    func_801A181C_ret *trail;
    BattleEffectSlot *slot;
    s32 bolts;
    s32 trails;
    s32 leaves;
    s32 sparks;
    s32 parts;
    s32 count;
    s32 index;
    s32 i;
    s32 j;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801D9108 = D_801D9144->unkC474[0];
    } else {
        arg0->unk10 = 1;
        D_801D9108 = D_801D9144->unkC474[1];
    }
    D_801D90E4 = 0;
    for (i = 0; i < D_801D90E8->anims->unk010; i++) {
        D_800EF2D0[D_801D90E8->anims->parts[i].half[0].unk0].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A6594, &D_801D9144->unk22A0, sizeof(D_801D9144->unk22A0), 1);
            func_800B2A00(&D_801A6584, D_801D9144->unk13A0, sizeof(D_801D9144->unk13A0[0]), 64);
            func_800B2A00(&D_801A6574, D_801D9144->unk9A0, sizeof(D_801D9144->unk9A0[0]), 64);
            func_800B2A00(&D_801A6564, D_801D9144->unk6A0, sizeof(D_801D9144->unk6A0[0]), 32);
            func_800B2A00(&D_801A6554, D_801D9144->unk0, sizeof(D_801D9144->unk0[0]), 8);
            effectFillWords((s32 *)D_801D9144->unk72D4, 0, sizeof(D_801D9144->unk72D4) / sizeof(s32));
            effectFillWords((s32 *)D_801D9144->unk22D4, 0, sizeof(D_801D9144->unk22D4) / sizeof(s32));
            // The match needs both counts to go down.
            for (j = D_801ACC70_UNK72D4_COUNT, leaf = D_801D9144->unk72D4; j != 0; j--, leaf++) {
                leaf->unk0 = -1;
            }
            for (j = D_801ACC70_UNK22D4_COUNT, trail = D_801D9144->unk22D4; j != 0; j--, trail++) {
                trail->unk0.pad = -1;
            }
            task = func_800B2A84(&D_801A6594, func_801A2DF8);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A2DF8_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            count = D_801D90E8->anims->unk010;
            task->unkE = count;
            for (i = 0; i < count; i++) {
                index = D_801D90E8->anims->parts[i].half[0].unk0;
                slot = &D_800EF2D0[index];
                D_801D9114[index] = slot->unk028.cv;
            }
            func_800B3B54(D_801D90EC, task->unk14, &D_801A4560);
            func_800C2AB0(D_801D90EC, 1);
            D_801D9144->unkC2D4 = NULL;
            D_801D9144->unkC2D8 = NULL;
        }
    }
    if (arg0->unkF != 0) {
        bolts = func_800B2B68(&D_801A6594);
        SetRotMatrix(&D_800F02C8);
        SetTransMatrix(&D_800F02C8);
        trails = func_800B2B68(&D_801A6584);
        func_800BD1B4(&D_801D90EC->unk060, &D_801D90EC->mtx);
        leaves = func_800B2B68(&D_801A6574);
        func_800BC420(&D_801D90EC->unk060);
        sparks = func_800B2B68(&D_801A6564);
        parts = func_800B2B68(&D_801A6554);
    }
    func_800C6DB4(D_801D90E4, 0);
    if (arg0->unkF != 0 && bolts == 0 && trails == 0 && leaves == 0 && sparks == 0 && parts == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A384C(EffectAnimSet *arg0) {
    func_801A3408_arg0 *task;

    func_800BB084(&D_801ACC70);
    D_801D9144 = &D_801ACC70;
    func_801A18C4(rand());
    D_801D90E8 = arg0;
    D_801D90EC = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A65A4, &D_801D90F4, sizeof(D_801D90F4), 1);
    task = func_800B2A84(&D_801A65A4, func_801A3408);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A60D4);
    return &D_801A65A4;
}
