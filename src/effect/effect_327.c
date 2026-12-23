/**
 * @file effect_327.c
 * @brief Gilgamesh - Zantetsuken
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object14.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 code;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u8 u0;
    /** 0x0D */ u8 v0;
    /** 0x0E */ u16 clut;
    /** 0x10 */ s16 w;
    /** 0x12 */ s16 h;
} func_801966A0_sprite;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801924AC_arg0;

s32 func_801924AC(func_801924AC_arg0 *arg0);

extern s32 D_801ABE08;

extern func_800B2A84_List D_801AAE24;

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
} D_801AAE24_Node;

extern func_800B2A84_List D_801AAD84;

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
} D_801AAD84_Node;

s32 func_801968F4(D_801AAD84_Node *arg0);

static s32 func_801966A0(D_801AAD84_Node *arg0);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_8019B00C_scratch;

s32 func_8019B00C(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190000);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190294);

static void func_8019031C(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019034C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801903C0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801904B0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801905B8);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019064C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190750);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801907A4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190950);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190A90);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190BA4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190C94);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80190DE0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801910A0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80191568);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80191688);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80191E20);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801920DC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019228C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80192330);

void func_80192364(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801ABE08;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801923B4(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = ONE - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = ONE - arg0;
    } else {
        return arg0;
    }
    count = (arg1 & 0xFF) + 1;
    arg0 *= count;
    return (arg0 + start * (256 - count)) >> 8;
}

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801924AC);

void func_8019338C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801924AC_arg0 *task;

    task = func_800B2A84(&D_801AAD84, func_801924AC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801ABE08 = 1;
}

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801933FC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801937CC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80193B34);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80193DC8);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80193E9C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019401C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80194170);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801942CC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801943FC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80194508);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801948AC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019527C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80195524);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80195624);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196008);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801962D4);

static void func_80196448(s32 (*arg0)(D_801AAD84_Node *)) {
    D_801AAD84_Node *task;

    task = func_800B2A84(&D_801AAD84, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80196474(s32 (*arg0)(D_801AAE24_Node *)) {
    D_801AAE24_Node *task;

    task = func_800B2A84(&D_801AAE24, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801964A0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801964C4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801964F4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196528);

static s32 func_801966A0(D_801AAD84_Node *arg0) {
    DR_MOVE *move;
    DR_TPAGE *prim;
    func_801966A0_sprite *sprite;
    s32 i;
    s32 j;

    move = (DR_MOVE *)D_800FA5F0;
    SetDrawMove(move, &D_800FA5C0[D_800E3F78].disp, 576, 256);
    AddPrim(D_800FA5E8->ot, move);
    move++;
    D_800FA5F0 = (s32)move;
    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)move;
        prim->tag = 0x01000000;
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801966A0_sprite *)(prim + 1);
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 7; j++) {
                sprite->tag = 0x04000000;
                sprite->code = 0x66808080;
                sprite->x0 = i * 32;
                sprite->y0 = j * 32;
                if (i & 1) {
                    sprite->u0 = 32;
                } else {
                    sprite->u0 = 0;
                }
                sprite->v0 = j * 32;
                sprite->w = sprite->h = 32;
                addPrim(D_800FA5E8->ot, sprite);
                sprite++;
            }
            j = i / 2 + 0x119;
            prim = (DR_TPAGE *)sprite;
            prim->tag = 0x01000000;
            prim->code[0] = _get_mode(0, 1, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801966A0_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801968F4);

void func_80196B2C(s32 arg0, s16 arg1) {
    D_801AAD84_Node *task;

    if (arg0 != 0) {
        task = func_800B2A84(&D_801AAD84, func_801968F4);
    } else {
        task = func_800B2A84(&D_801AAD84, func_801966A0);
    }
    task->unkC = 0;
    task->unkE = arg1;
}

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196B88);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196C38);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196CFC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196D38);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196D74);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196E40);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80196F6C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801970D0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019722C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80197444);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80197508);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80197814);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_801978C4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80197A8C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80197B64);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80197FA4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80198464);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80198628);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019872C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80198BB4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80198DC8);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80198F08);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80199530);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_80199A78);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A118);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A168);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A370);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A4C8);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A5C8);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A784);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A82C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019A978);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019AA68);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019ABE8);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019AD28);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019AEA0);

s32 func_8019B00C(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_8019B00C_scratch *scratch;
    MATRIX *mtx;

    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK02)) {
        out->vx = slot->pos.vx;
        out->vy = slot->pos.vy;
        out->vz = slot->pos.vz;
        return -1;
    }
    scratch = func_800B3698(sizeof(func_8019B00C_scratch));
    skeleton = slot->unk060.mesh->skeleton;
    joints = skeleton->joints;
    if (id >= EFFECT_SKELETON_UNK_F0) {
        id = skeleton->unk004[id - EFFECT_SKELETON_UNK_F0];
        if (id & EFFECT_SKELETON_FLAG_80) {
            arg2 = ONE;
            id &= ~EFFECT_SKELETON_FLAG_80;
        }
    }
    joint = &joints[id];
    if (joint->unk000 >= 0) {
        offset.vz = (joint->unk002 * arg2) >> 12;
    } else {
        offset.vz = 0;
    }
    mtx = &joint->mtx;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTrans(&offset, &scratch->unk20, &scratch->unk30);
    out->vx = scratch->unk20.vx;
    out->vy = scratch->unk20.vy;
    out->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_8019B00C_scratch));
    return 0;
}

void func_8019B168(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_8019B00C(arg0, 0xF0, 0, &top);
    func_8019B00C(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019B228);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019B458);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019B754);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019B904);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019BCE8);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019BE54);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019BFD0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019C164);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019C780);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019CCCC);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019D0A4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019D228);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019D66C);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019DB70);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019E0E0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019E2D0);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019E630);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019E994);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019E9F4);

INCLUDE_ASM("asm/ovl/effect_327/nonmatchings/effect_327", func_8019F1C0);
