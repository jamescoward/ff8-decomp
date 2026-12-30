#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object10.h"
#include "psxsdk/inline_c.h"

extern MATRIX D_801A6790;

s32 func_801953CC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

s32 func_80194EE4(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

s32 func_801949CC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

s32 func_80194590(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

s32 func_80194024(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

s32 func_80193B70(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

s32 func_801936BC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

s32 func_801932BC(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3);

extern func_800BB368_out *D_801A64A8;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80191FF8_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80191ECC_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_801920E8_record;

extern s16 D_801A7A86[];

extern u8 *D_801A76F8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_8019236C_arg0;

s32 func_8019236C(func_8019236C_arg0 *arg0);

extern s32 D_801A7B8C;

extern func_800B2A84_List D_801A76E8;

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
} D_801A76E8_Node;

extern func_800B2A84_List D_801A7688;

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
} D_801A7688_Node;

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190000);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190274);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190780);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80190D84);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80191414);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80191C34);

static void func_80191ECC(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80191ECC_arg2 *arg2, u16 arg3) {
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

static void func_80191F54(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80191F84(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_80191FF8(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_80191FF8_work *work = func_800B3698(sizeof(func_80191FF8_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801A64A8;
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
    func_800B36B8(sizeof(func_80191FF8_work));
}

static void func_801920E8(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801920E8_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_801920E8_record *)(offsets + offsets[arg1]);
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

static s32 func_801921F0(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801A7A86[-value];
    }
    return value;
}

void func_80192224(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801A7B8C;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_80192274(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019236C);

void func_8019324C(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_8019236C_arg0 *task;

    task = func_800B2A84(&D_801A7688, func_8019236C);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801A7B8C = 1;
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801932BC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801936BC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80193B70);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194024);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194590);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801949CC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80194EE4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801953CC);

s32 func_8019599C(BattleEffectPrim *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK2000)) {
        arg0->unk04 = arg0->dispatch + 2;
    }
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + *arg0->dispatch);
    if (!(arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk18 = 0;
    }
    gte_ldfcb(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
    if (*arg0->unk20 != 0) {
        arg3 = func_801932BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801936BC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80193B70(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80194024(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80194590(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801949CC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_80194EE4(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg3 = func_801953CC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk20++;
    }
    return arg3;
}

static void func_80195BE0(s32 (*arg0)(D_801A7688_Node *)) {
    D_801A7688_Node *task;

    task = func_800B2A84(&D_801A7688, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80195C0C(s32 (*arg0)(D_801A76E8_Node *)) {
    D_801A76E8_Node *task;

    task = func_800B2A84(&D_801A76E8, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_80195C38(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

void func_80195C5C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_80195C8C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195CC0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195E38);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80195F04);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196044);

static MATRIX *func_80196130(SVECTOR *arg0, s16 arg1, s32 arg2) {
    DVECTOR sxy;

    D_801A6790.m[2][2] = arg1;
    D_801A6790.m[1][1] = arg1;
    D_801A6790.m[0][0] = arg1;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    D_801A6790.t[0] = sxy.vx - 160;
    D_801A6790.t[1] = sxy.vy - 108;
    D_801A6790.t[2] = D_800FA500 + arg2;
    SetRotMatrix(&D_801A6790);
    SetTransMatrix(&D_801A6790);
    return &D_801A6790;
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801961F4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801964E4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019658C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801966EC);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196798);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019681C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196B08);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80196B44);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197040);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801971D0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801973D0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801975C4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197668);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197888);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197DB4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80197FA8);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801983A8);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801989C0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80198D74);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80198F44);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80198FC0);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80199238);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801993B4);

static s32 func_80199540(D_801A7688_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801A76F8 + 0x11000, (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_801995A4);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80199A6C);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_80199B90);

INCLUDE_ASM("asm/ovl/effect_218/nonmatchings/effect_218", func_8019A2A8);
