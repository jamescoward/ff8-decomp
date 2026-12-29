/**
 * @file effect_199.c
 * @brief Cactuar Summon (1,000 Needles)
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object10.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"

extern func_800BB368_out *D_801978CC;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801903A0_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80190274_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_80190490_record;

extern s16 D_80198D62[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_80190714_arg0;

s32 func_80190714(func_80190714_arg0 *arg0);

extern s32 D_80198E68;

extern func_800B2A84_List D_80198C24;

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
} D_80198C24_Node;

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80190000);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x4];
} func_8019170C_arg0; /* 0x24 */

static void func_80190274(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80190274_arg2 *arg2, u16 arg3) {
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

static void func_801902FC(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_8019032C(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_801903A0(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_801903A0_work *work = func_800B3698(sizeof(func_801903A0_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801978CC;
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
    func_800B36B8(sizeof(func_801903A0_work));
}

static void func_80190490(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_80190490_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_80190490_record *)(offsets + offsets[arg1]);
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

static s32 func_80190598(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_80198D62[-value];
    }
    return value;
}

void func_801905CC(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_80198E68;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_8019061C(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80190714);

void func_801915F4(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_80190714_arg0 *task;

    task = func_800B2A84(&D_80198C24, func_80190714);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_80198E68 = 1;
}

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191664);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191690);

static void func_801916BC(s32 (*arg0)(D_80198C24_Node *)) {
    D_80198C24_Node *task;

    task = func_800B2A84(&D_80198C24, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801916E8(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static s32 func_8019170C(func_8019170C_arg0 *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801917BC(func_8019170C_arg0 *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191880);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801918BC);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801918F8);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191A94);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191B18);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80191FB4);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192168);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801921D4);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192384);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192428);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80192840);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193050);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193BD8);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193D14);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193F10);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_80193F6C);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_8019439C);

INCLUDE_ASM("asm/ovl/effect_199/nonmatchings/effect_199", func_801945BC);
