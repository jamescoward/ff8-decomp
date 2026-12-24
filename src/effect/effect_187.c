/**
 * @file effect_187.c
 * @brief Odin Summon (Zantetsuken)
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "psxsdk/libcd.h"

extern func_800BB368_out *D_801A2818;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80191D14_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80191BE8_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_80191E04_record;

static void func_80194400(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s32 *unk4;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 unk9;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 padB[0xC - 0xB];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x6C - 0x28];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ u32 unk74;
    /** 0x78 */ u32 unk78;
} func_80191950_arg0;

typedef struct {
    /** 0x00 */ POLY_FT3 unk0;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
} func_80191950_prim;

func_80191950_prim *func_801912E8(func_80191950_arg0 *arg0, u32 *arg1, s32 arg2, func_80191950_prim *arg3);

func_80191950_prim *func_80190DA0(func_80191950_arg0 *arg0, u32 *arg1, s32 arg2, func_80191950_prim *arg3);

func_80191950_prim *func_801907A0(func_80191950_arg0 *arg0, u32 *arg1, s32 arg2, func_80191950_prim *arg3);

func_80191950_prim *func_80190298(func_80191950_arg0 *arg0, u32 *arg1, s32 arg2, func_80191950_prim *arg3);

extern s16 D_801A3FC2[];

extern u8 *D_801A3924;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801934B0_arg0;

s32 func_801934B0(func_801934B0_arg0 *arg0);

extern s32 D_801A40C8;

extern func_800B2A84_List D_801A3914;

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
} D_801A3914_Node;

s32 func_8019B7CC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ s32 unk30;
} func_8019B7CC_scratch;

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80190000);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80190298);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801907A0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80190DA0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801912E8);

static func_80191950_prim *func_80191950(func_80191950_arg0 *arg0, u32 *arg1, s32 arg2, func_80191950_prim *arg3) {
    RECT rect;

    arg0->unk4 = arg0->unk0 + 2;
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // the first word is an offset in bytes
    rect.x = rect.y = 0;
    rect.w = rect.h = 0;
    arg0->unk74 = _get_tw(&arg0->unk18);
    arg0->unk78 = _get_tw(&rect);
    arg0->unk6C = arg0->unk10 % arg0->unk18.w;
    arg0->unk70 = arg0->unk14 % arg0->unk18.h;
    gte_SetFarColor(arg0->unk8, arg0->unk9, arg0->unkA);
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_80190298(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801907A0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    arg0->unk24 += 2;
    if (*arg0->unk24 != 0) {
        arg3 = func_80190DA0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    if (*arg0->unk24 != 0) {
        arg3 = func_801912E8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk24++;
    }
    return arg3;
}

static void func_80191BE8(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191BE8_arg2 *arg2, u16 arg3) {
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

static void func_80191C70(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80191CA0(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_80191D14(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_80191D14_work *work = func_800B3698(sizeof(func_80191D14_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801A2818;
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
    func_800B36B8(sizeof(func_80191D14_work));
}

static void func_80191E04(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_80191E04_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_80191E04_record *)(offsets + offsets[arg1]);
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

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80191F0C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801922A0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80192690);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80192BA0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801931B0);

static s32 func_80193334(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801A3FC2[-value];
    }
    return value;
}

void func_80193368(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801A40C8;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801933B8(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801934B0);

void func_80194390(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801934B0_arg0 *task;

    task = func_800B2A84(&D_801A3914, func_801934B0);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801A40C8 = 1;
}

static void func_80194400(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    arg2->vx = arg0->vy * arg1->vz - arg1->vy * arg0->vz;
    arg2->vy = arg1->vx * arg0->vz - arg0->vx * arg1->vz;
    arg2->vz = arg0->vx * arg1->vy - arg1->vx * arg0->vy;
}

static void func_80194494(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR edge1;
    SVECTOR edge2;

    edge1.vx = arg1->vx - arg0->vx;
    edge1.vy = arg1->vy - arg0->vy;
    edge1.vz = arg1->vz - arg0->vz;
    edge2.vx = arg2->vx - arg0->vx;
    edge2.vy = arg2->vy - arg0->vy;
    edge2.vz = arg2->vz - arg0->vz;
    func_80194400(&edge1, &edge2, arg3);
    VectorNormalSS(arg3, arg3);
    arg3->pad = -((arg3->vx * arg0->vx + arg3->vy * arg0->vy + arg3->vz * arg0->vz) >> 12);
}

static void func_80194598(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->pad = -((arg1->vx * arg0->vx + arg1->vy * arg0->vy + arg1->vz * arg0->vz) >> 12);
}

static void func_801945EC(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194798);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801948F4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194A24);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194B30);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80194D74);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801955D8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195880);

static void func_80195980(s32 (*arg0)(D_801A3914_Node *)) {
    D_801A3914_Node *task;

    task = func_800B2A84(&D_801A3914, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801959AC(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801959D0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195A00);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195A34);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80195EB4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196038);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801961C4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196344);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801964C4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196568);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196790);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80196F24);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197088);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801971E0);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019734C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197480);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801979C8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197B68);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197CEC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80197DDC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80198260);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801987E4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801988A4);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801989BC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80198C04);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80198F98);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80199028);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_801998C8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_80199918);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019A1A8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019A278);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019A5EC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019AC58);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019ACA8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019AECC);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B0E8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B314);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B538);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B690);

s32 func_8019B7CC(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out) {
    SVECTOR offset;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_8019B7CC_scratch *scratch;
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
    scratch = func_800B3698(sizeof(func_8019B7CC_scratch));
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
        offset.vz = 0; // already zero, but the match needs the store repeated here
    }
    mtx = &joint->mtx;
    SetRotMatrix(mtx);
    SetTransMatrix(mtx);
    RotTrans(&offset, &scratch->unk20, &scratch->unk30);
    out->vx = scratch->unk20.vx;
    out->vy = scratch->unk20.vy;
    out->vz = scratch->unk20.vz;
    func_800B36B8(sizeof(func_8019B7CC_scratch));
    return 0;
}

void func_8019B928(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR top;

    func_8019B7CC(arg0, 0xF0, 0, &top);
    func_8019B7CC(arg0, 0xF1, 0, arg1);
    arg1->vx = (arg1->vx + top.vx) / 2;
    arg1->vy = (arg1->vy + top.vy) / 2;
    arg1->vz = (arg1->vz + top.vz) / 2;
    arg1->pad = arg0->unk024;
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019B9E8);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019BE5C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C104);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C1B4);

static s32 func_8019C2B8(D_801A3914_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A3924 + 0x14000, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C31C);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019C990);

INCLUDE_ASM("asm/ovl/effect_187/nonmatchings/effect_187", func_8019CF28);
