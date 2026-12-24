/**
 * @file effect_326.c
 * @brief Zantetsuken Reverse
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object10.h"

extern func_800BB368_out *D_801A8D38;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80192020_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80191EF4_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_80192110_record;

static void func_8019470C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

extern s16 D_801AA88A[];

extern u8 *D_801A9F4C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801937BC_arg0;

s32 func_801937BC(func_801937BC_arg0 *arg0);

extern s32 D_801AA990;

extern func_800B2A84_List D_801A9F3C;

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
} D_801A9F3C_Node;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_8019BFEC_scratch;

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80190000);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019029C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801907A8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80190DAC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019143C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80191C5C);

static void func_80191EF4(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191EF4_arg2 *arg2, u16 arg3) {
    EffectMesh *mesh = &arg1->unkC.mesh;

    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk028.word = 0x808080;
    arg0->unk7 = 0;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = mesh;
    arg0->unk078 = NULL;
    arg0->unk07C = -1;
    arg0->unk084 = (u8 *)arg1;
    arg0->unk08C = NULL;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    mesh->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    mesh->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk2 = arg3;
    arg1->unk30 = (u8 *)arg2 + arg2->unk10;
}

static void func_80191F7C(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80191FAC(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_80192020(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_80192020_work *work = func_800B3698(sizeof(func_80192020_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801A8D38;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_80192020_work));
}

static void func_80192110(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_80192110_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_80192110_record *)(offsets + offsets[arg1]);
        pair = record->unk5[arg2];
        page = record->unk0;
        for (i = 0; i < 12; i++) {
            if ((entry->unk2 >> i) & 1) {
                page--;
                if (page == -1) {
                    page = i;
                    break;
                }
            }
        }
        x = 832 - page / 2 * 64;
        y = (page & 1) * 128;
        rect.x = pair[0] + x;
        rect.y = pair[1] + y + 256;
        rect.w = record->unk3;
        rect.h = record->unk4;
        func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
    }
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80192218);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801925AC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019299C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80192EAC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801934BC);

static s32 func_80193640(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801AA88A[-value];
    }
    return value;
}

void func_80193674(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801AA990;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801936C4(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801937BC);

void func_8019469C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801937BC_arg0 *task;

    task = func_800B2A84(&D_801A9F3C, func_801937BC);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801AA990 = 1;
}

static void func_8019470C(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_801947A0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_8019470C(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_801948A4(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801948F8(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    s32 dx; // dx and dy also hold the u and v differences, which the match needs
    s32 dy;
    s32 dz;
    s32 value; // the divisor, then arg0's u and v: the match needs one variable for all of them
    s32 t;

    dx = arg1->vx - arg0->vx;
    dy = arg1->vy - arg0->vy;
    dz = arg1->vz - arg0->vz;
    value = (arg2->vx * dx + arg2->vy * dy + arg2->vz * dz) >> 12;
    if (value == 0) {
        value = 1;
    }
    t = -(arg2->vx * arg0->vx + arg2->vy * arg0->vy + arg2->vz * arg0->vz + (arg2->pad << 12)) / value;
    arg3->vx = arg0->vx + (t * dx >> 12);
    arg3->vy = arg0->vy + (t * dy >> 12);
    arg3->vz = arg0->vz + (t * dz >> 12);

    // The pads of arg0, arg1 and arg3 hold u in the low byte and v in the high byte.
    value = arg0->pad & 0xFF;
    dx = (arg1->pad & 0xFF) - value;
    arg3->pad = value + (t * dx >> 12);
    value = arg0->pad & 0xFF00;
    dy = (arg1->pad & 0xFF00) - value;
    arg3->pad |= (value + (t * dy >> 12)) & 0xFF00;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194AA4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194C00);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194D30);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80194E3C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195148);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195A9C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195D44);

static void func_80195E50(s32 (*arg0)(D_801A9F3C_Node *)) {
    D_801A9F3C_Node *task;

    task = func_800B2A84(&D_801A9F3C, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80195E7C(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

void func_80195EA0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_80195ED0(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80195F04);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196384);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196508);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196694);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196814);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196994);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80196A38);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801971CC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197330);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197494);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197600);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197734);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197C7C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197E1C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80197FA0);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198090);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198514);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198A98);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198B58);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198C70);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80198EB8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019924C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_801992DC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80199B7C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_80199BCC);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019A45C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019A52C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019A8A0);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019AF0C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019AF5C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B00C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B110);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B37C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B5D8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B834);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B8D8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B948);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019B9B8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019BF38);

s32 func_8019BFEC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_8019BFEC_scratch *scratch;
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
    scratch = func_800B3698(sizeof(func_8019BFEC_scratch));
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
    func_800B36B8(sizeof(func_8019BFEC_scratch));
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C148);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C37C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C5A8);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019C7E4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CA18);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CC7C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CDE4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CF2C);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019CFC4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D144);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D298);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D470);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019D858);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019DA48);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019DF80);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019E110);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019E2A0);

static s32 func_8019E390(D_801A9F3C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A9F4C + 0x14800, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019E3F4);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019ED68);

INCLUDE_ASM("asm/ovl/effect_326/nonmatchings/effect_326", func_8019F4CC);
