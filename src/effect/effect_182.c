#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_182.h"

#define D_801CEAC0_COUNT 1

#define D_801CEAE0_COUNT 100

#define D_801CF900_HALF 0xC000

#define D_801CF910_COUNT 100

#define D_801CF910_UNK0_FLAG_1 0x1

#define D_801D0270_COUNT 120

#define D_801D0DB0_COUNT 5

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801CEAC0_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801CEAE0_Node;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801CF910_Entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4;
} D_801D0DB0_Entry;

extern u8 D_801A2224[];

extern u8 D_801A2E8C[];

extern u8 D_801A3A74[];

extern BattleSpriteAnim D_801CC0F4;

extern BattleSpriteAnim D_801CC200;

extern s32 D_801CC3AC[];

extern s32 D_801CC90C[];

extern u8 D_801CE8BC[];

extern u8 D_801CE9C0[];

extern s32 *D_801CEA60[];

extern u32 D_801CEA90[];

extern EffectAnimSet *D_801CEAB0;

extern s32 D_801CEAB4;

extern s32 D_801CEAB8;

extern D_801CEAC0_Node D_801CEAC0[D_801CEAC0_COUNT];

extern func_800B2A84_List D_801CEAD0;

extern D_801CEAE0_Node D_801CEAE0[D_801CEAE0_COUNT];

extern func_800B2A84_List D_801CF8F0;

extern u8 *D_801CF900;

extern void *D_801CF904;

extern D_801CF910_Entry D_801CF910[D_801CF910_COUNT];

extern D_801CF910_Entry D_801D0270[D_801D0270_COUNT];

extern D_801D0DB0_Entry D_801D0DB0[D_801D0DB0_COUNT];

static s32 func_801A1304(D_801CEAE0_Node *arg0);

s32 func_801A18BC(D_801CEAE0_Node *arg0);

static s32 func_801A21B8(D_801CEAC0_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CEAC0_Node *root;
    D_801CEAE0_Node *task;
    s32 i;

    D_801CF900 = D_801A3A74;
    D_801CEAB0 = arg0;
    D_801CEAB4 = arg0->anims->parts->half[0].unk0;
    D_801CEAB8 = arg0->slot;
    func_800B2A00(&D_801CEAD0, D_801CEAC0, sizeof(D_801CEAC0_Node), D_801CEAC0_COUNT);
    root = func_800B2A84(&D_801CEAD0, func_801A21B8);
    root->unkC = 0;
    func_800B2A00(&D_801CF8F0, D_801CEAE0, sizeof(D_801CEAE0_Node), D_801CEAE0_COUNT);
    if (D_801CEAB0->anims->parts->half[0].unk3 & SUB_ENTRY_HALF_UNK3_FLAG_UNK04) {
        task = func_800B2A84(&D_801CF8F0, func_801A1304);
        func_800C3BE0(D_801A2E8C);
    } else {
        task = func_800B2A84(&D_801CF8F0, func_801A18BC);
        func_800C3BE0(D_801A2224);
    }
    task->unkC = 0;
    for (i = 0; i < D_801CF910_COUNT; i++) {
        D_801CF910[i].unk0 = 0;
    }
    for (i = 0; i < D_801D0270_COUNT; i++) {
        D_801D0270[i].unk0 = 0;
    }
    func_800BB084(D_801A3A74);
    return &D_801CEAD0;
}

static s32 func_801A0178(D_801CEAE0_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CC200;
    prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
    for (i = 0; i < D_801CF910_COUNT; i++) {
        if (D_801CF910[i].unk0 & D_801CF910_UNK0_FLAG_1) {
            j = D_801CF910[i].unk4;
            prim->frame = j;
            *(u32 *)&prim->colour = D_801CEA90[j % 8]; // copied as one word
            func_800C96E4(&D_801CF910[i].unk8, D_801CF910[i].unk6, -(D_801CF910[i].unk6 >> 4));
            D_801CF904 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF904);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801CF910[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801CF910[i].unk0 = 0;
                } else {
                    active++;
                    D_801CF910[i].unk8.vy += D_801CF910[i].unk10.vy;
                    D_801CF910[i].unk10.vy -= D_801CF910[i].unk10.vy >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 15) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801CF910_COUNT; j++) {
                if (D_801CF910[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801CF910_COUNT) {
                break;
            }
            D_801CF910[j].unk0 = D_801CF910_UNK0_FLAG_1;
            D_801CF910[j].unk4 = 0;
            D_801CF910[j].unk6 = (rand() % 5120 + 0x1700) * arg0->unk1C >> 12;
            D_801CF910[j].unk8.vx = arg0->unk10.vx + (rand() % (arg0->unk1E * 2) - arg0->unk1E);
            D_801CF910[j].unk8.vy = arg0->unk10.pad - rand() % (arg0->unk1E >> 1);
            D_801CF910[j].unk8.vz = arg0->unk10.vz + (rand() % (arg0->unk1E * 2) - arg0->unk1E);
            D_801CF910[j].unk10.vy = -(rand() % 120 + 60);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0558(D_801CEAE0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = 0;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CC90C;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    prim->depth = 0x800;
    if (arg0->unkC < 8) {
        prim->depth = 0x1800 - (arg0->unkC << 8);
    } else if (arg0->unkC >= 26) {
        prim->depth = (arg0->unkC << 8) - 0x1200;
    }
    D_801CF904 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CF904);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E += arg0->unk1E / 32;
    return ++arg0->unkC > 33 ? 2 : 0;
}

static s32 func_801A06F4(D_801CEAE0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unk10.pad > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk10.pad--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = 0;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CEA60[arg0->unkE];
    *(s32 *)&prim->unk08 = 0; // cleared as one word
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    D_801CF904 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CF904);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    if (arg0->unkC < 10) {
        arg0->unk20 += arg0->unk22;
    } else if (arg0->unkC >= 14) {
        arg0->unk1C -= arg0->unk1E;
    }
    return ++arg0->unkC > 23 ? 2 : 0;
}

static s32 func_801A08B0(D_801CEAE0_Node *arg0) {
    BattleSpritePrim *prim;
    s32 active;
    void *head;
    s32 i;
    s32 j;

    if (arg0->unk18 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk18--;
        return 0;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CC0F4;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    if (arg0->unkC < 8) {
        prim->frame = arg0->unkC;
        func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
        head = D_801CF904;
        D_801CF904 = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    }
    for (i = 0; i < D_801D0270_COUNT; i++) {
        if (D_801D0270[i].unk0 & arg0->unkE) {
            prim->frame = D_801D0270[i].unk4;
            func_800C96E4(&D_801D0270[i].unk8, D_801D0270[i].unk6, -(D_801D0270[i].unk6 >> 4));
            D_801CF904 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF904);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D0270[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D0270[i].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC <= arg0->unk1A + 5) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801D0270_COUNT; j++) {
                if (D_801D0270[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D0270_COUNT) {
                break;
            }
            D_801D0270[j].unk0 = arg0->unkE;
            D_801D0270[j].unk4 = 6;
            D_801D0270[j].unk6 = rand() % 640 + 0x400;
            D_801D0270[j].unk8 = arg0->unk10;
            D_801D0270[j].unk8.vx += rand() % 260 - 130;
            D_801D0270[j].unk8.vy += rand() % 130 - 65;
            D_801D0270[j].unk8.vz += rand() % 260 - 130;
        }
    }
    arg0->unk10.vy -= arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 10;
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0C98(D_801CEAE0_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 index;
    s32 count;
    s32 i;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    index = arg0->unkC % D_801D0DB0_COUNT;
    D_801D0DB0[index].unk0 = 1;
    D_801D0DB0[index].unk4 = m;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CC3AC;
    prim->unk08.word = 0;
    prim->flags = 0;
    if (arg0->unkC < 30) {
        if (arg0->unkC >= 22) {
            prim->depth = (arg0->unkC - 22) << 9;
            prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        }
        D_801CF904 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CF904);
    }
    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    prim->depth = 0xC00;
    index = arg0->unkC - 1;
    if (index < 0) {
        index = 0;
    } else {
        index %= D_801D0DB0_COUNT;
    }
    count = D_801D0DB0_COUNT;
    if (arg0->unkC >= 30) {
        count = 35 - arg0->unkC;
    }
    for (i = 0; i < count; i++) {
        if (D_801D0DB0[index].unk0 == 0) {
            break;
        }
        CompMatrix(&D_800F02C8, &D_801D0DB0[index].unk4, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        prim->depth += i << 5;
        D_801CF904 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CF904);
        index--;
        if (index < 0) {
            index = D_801D0DB0_COUNT - 1;
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 16) {
        arg0->unk10.vy -= arg0->unk1E;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A / 16;
    return ++arg0->unkC > 34 ? 2 : 0;
}

static s32 func_801A1054(D_801CEAE0_Node *arg0) {
    u32 colour;
    u32 depth;

    depth = ONE - rsin((arg0->unkC << 10) / arg0->unk18);
    D_800EF2D0[arg0->unkE].unk7 = depth * 255 >> 12;
    colour = EFFECT_PRIM_CODE(0x32);
    gte_SetFarColor(D_800E3E80.r, D_800E3E80.g, D_800E3E80.b);
    gte_ldrgb(&colour);
    gte_lddp(depth);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk02C);
    gte_SetFarColor(D_800E3D10.r, D_800E3D10.g, D_800E3D10.b);
    colour = 0;
    gte_ldrgb(&colour);
    gte_dpcs();
    gte_strgb(&D_800EF2D0[arg0->unkE].unk028);
    D_800EF2D0[arg0->unkE].unk028.cv.cd = 2;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK800;
    }
    arg0->unkC++;
    if (arg0->unkC < arg0->unk18) {
        return 0;
    }
    D_800EF2D0[arg0->unkE].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_800EF2D0[arg0->unkE].flags &= ~BATTLE_SLOT_FLAG_UNK800;
    D_800EF2D0[arg0->unkE].flags |= arg0->unk1A;
    return 2;
}

static s32 func_801A1304(D_801CEAE0_Node *arg0) {
    SVECTOR pos;
    D_801CEAE0_Node *node;
    D_801CEAE0_Node *other;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            arg0->unkE = D_800EF2D0[D_801CEAB4].flags & BATTLE_SLOT_FLAG_UNK08;
            D_800EF2D0[D_801CEAB4].flags &= ~BATTLE_SLOT_FLAG_UNK08;
            func_800C6DEC(&D_800EF2D0[D_801CEAB4], &arg0->unk10);
            arg0->unk10.pad = D_800EF2D0[D_801CEAB4].unk03C;
            arg0->unk1C = D_800EF2D0[D_801CEAB4].unk026;
            if (arg0->unk1C > 0x1100) {
                arg0->unk1C = 0x1100;
            }
            arg0->unk1E = arg0->unk1C * 275 >> 9;
            if (arg0->unk1C < 0x600) {
                arg0->unk1C = 0x600;
            }
        }
        if (arg0->unkC == 1) {
            node = func_800B2A84(&D_801CF8F0, func_801A0178);
            node->unkC = 0;
            node->unk10 = arg0->unk10;
            node->unk1C = arg0->unk1C;
            node->unk1E = arg0->unk1E;
        }
        if (arg0->unkC == 1) {
            node = func_800B2A84(&D_801CF8F0, func_801A0558);
            node->unkC = 0;
            node->unk10 = arg0->unk10;
            node->unk18 = rand() % 4096;
            node->unk1A = rand() % 40 + 20;
            node->unk1C = node->unk1E = (arg0->unk1C * 5 >> 3) / 16;
            other = func_800B2A84(&D_801CF8F0, func_801A0558);
            other->unkC = 0;
            other->unk10 = arg0->unk10;
            other->unk18 = rand() % 4096;
            other->unk1A = -node->unk1A;
            other->unk1C = node->unk1C;
            other->unk1E = other->unk1E; // the original reads this field for nothing; it probably meant to copy node's
        }
        if (arg0->unkC == 1) {
            for (i = 0; i < 12; i++) {
                node = func_800B2A84(&D_801CF8F0, func_801A06F4);
                node->unkC = 0;
                node->unkE = i;
                node->unk10 = arg0->unk10;
                node->unk10.pad = i + rand() % 6;
                node->unk18 = rand() % 4096;
                node->unk1A = rand() % 60 + 25;
                if (node->unk1A & 1) {
                    node->unk1A = -node->unk1A;
                }
                node->unk1C = (rand() % 1024 + 0x900) * arg0->unk1C >> 12;
                node->unk1E = node->unk1C / 10;
                node->unk20 = node->unk22 = (rand() % 1280 + 0xA00) / 10;
            }
        }
        if (arg0->unkC == 35) {
            D_800EF2D0[D_801CEAB4].flags |= arg0->unkE;
            func_800BFE1C(D_801CEAB0->anims->parts);
        }
        if (arg0->unkC < 9) {
            func_800C6DB4(arg0->unkC << 8, 0);
        } else if (arg0->unkC >= 32) {
            func_800C6DB4(0x800 - ((arg0->unkC - 32) << 8), 0);
        }
        if (arg0->unkC == 1) {
            func_800C6DEC(&D_800EF2D0[D_801CEAB4], &pos);
            func_800C4784(D_801CE9C0, 0, &pos);
        }
        arg0->unkC++;
        if (arg0->unkC < 41) {
            return 0;
        }
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

#ifdef NON_MATCHING
s32 func_801A18BC(D_801CEAE0_Node *arg0) {
    SVECTOR pos;
    D_801CEAE0_Node *node;
    D_801CEAE0_Node *other;
    s32 range;
    s32 i;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            arg0->unkE = D_800EF2D0[D_801CEAB4].flags & BATTLE_SLOT_FLAG_UNK08;
            D_800EF2D0[D_801CEAB4].flags &= ~BATTLE_SLOT_FLAG_UNK08;
            func_800C6DEC(&D_800EF2D0[D_801CEAB4], &arg0->unk10);
            arg0->unk10.pad = D_800EF2D0[D_801CEAB4].unk03C;
            arg0->unk1C = D_800EF2D0[D_801CEAB4].unk026;
            if (arg0->unk1C > 0x1100) {
                arg0->unk1C = 0x1100;
            }
            arg0->unk1E = arg0->unk1C * 275 >> 9;
            if (arg0->unk1C < 0x600) {
                arg0->unk1C = 0x600;
            }
        }
        if (arg0->unkC == 1) {
            node = func_800B2A84(&D_801CF8F0, func_801A0178);
            node->unkC = 0;
            node->unk10 = arg0->unk10;
            node->unk1C = arg0->unk1C;
            node->unk1E = arg0->unk1E;
        }
        if (arg0->unkC == 1) {
            node = func_800B2A84(&D_801CF8F0, func_801A0558);
            node->unkC = 0;
            node->unk10 = arg0->unk10;
            node->unk18 = rand() % 4096;
            node->unk1A = rand() % 40 + 20;
            node->unk1C = node->unk1E = (arg0->unk1C * 5 >> 3) / 16;
            other = func_800B2A84(&D_801CF8F0, func_801A0558);
            other->unkC = 0;
            other->unk10 = arg0->unk10;
            other->unk18 = rand() % 4096;
            other->unk1A = -node->unk1A;
            other->unk1C = node->unk1C;
            other->unk1E = other->unk1E; // the original reads this field for nothing; it probably meant to copy node's
        }
        if (arg0->unkC == 1) {
            for (i = 0; i < 12; i++) {
                node = func_800B2A84(&D_801CF8F0, func_801A06F4);
                node->unkC = 0;
                node->unkE = i;
                node->unk10 = arg0->unk10;
                node->unk10.pad = i + rand() % 6;
                node->unk18 = rand() % 4096;
                node->unk1A = rand() % 60 + 25;
                if (node->unk1A & 1) {
                    node->unk1A = -node->unk1A;
                }
                node->unk1C = (rand() % 1024 + 0x900) * arg0->unk1C >> 12;
                node->unk1E = node->unk1C / 10;
                node->unk20 = node->unk22 = (rand() % 1280 + 0xA00) / 10;
            }
        }
        if (arg0->unkC == 24) {
            range = 450;
            for (i = 0; i < 12; i++) {
                node = func_800B2A84(&D_801CF8F0, func_801A08B0);
                node->unkC = 0;
                node->unkE = 1 << i;
                node->unk10.vx = arg0->unk10.vx + (rand() % (range * 2) - range);
                node->unk10.vy = arg0->unk10.pad - rand() % range - 100;
                node->unk10.vz = arg0->unk10.vz + (rand() % (range * 2) - range);
                node->unk18 = node->unk1A = rand() % 8 + i;
                node->unk1C = rand() % 1792 + 0xA00;
                node->unk1E = rand() % 160 + 60;
            }
        }
        if (arg0->unkC == 26) {
            node = func_800B2A84(&D_801CF8F0, func_801A0C98);
            node->unkC = 0;
            node->unk10.vx = arg0->unk10.vx;
            node->unk10.vy = arg0->unk10.pad - 500;
            node->unk10.vz = arg0->unk10.vz;
            node->unk18 = rand() % 4096;
            node->unk1A = rand() % 200 + 1000;
            node->unk1C = 0x800;
            node->unk1E = rand() % 35 + 65;
            for (i = 0; i < D_801D0DB0_COUNT; i++) {
                D_801D0DB0[i].unk0 = 0;
            }
        }
        if (arg0->unkC == 20) {
            node = func_800B2A84(&D_801CF8F0, func_801A1054);
            node->unkC = 0;
            node->unkE = D_801CEAB4;
            node->unk18 = 6;
            node->unk1A = D_800EF2D0[D_801CEAB4].flags & BATTLE_SLOT_FLAG_UNK800;
        }
        if (arg0->unkC == 64) {
            D_800EF2D0[D_801CEAB4].flags |= arg0->unkE;
            func_800BFE1C(D_801CEAB0->anims->parts);
        }
        if (arg0->unkC < 9) {
            func_800C6DB4(arg0->unkC << 8, 0);
        } else if (arg0->unkC >= 57) {
            func_800C6DB4(0x800 - ((arg0->unkC - 57) << 8), 0);
        }
        if (arg0->unkC == 1) {
            func_800C6DEC(&D_800EF2D0[D_801CEAB4], &pos);
            func_800C4784(D_801CE8BC, 0, &pos);
        }
        arg0->unkC++;
        if (arg0->unkC < 66) {
            return 0;
        }
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_182/nonmatchings/effect_182", func_801A18BC);
#endif

static s32 func_801A21B8(D_801CEAC0_Node *arg0) {
    s32 done;

    D_801CF904 = (arg0->unkC & 1) ? D_801CF900 + D_801CF900_HALF : D_801CF900;
    done = (func_800B2B68(&D_801CF8F0) == 0) * 2;
    arg0->unkC++;
    return done;
}
