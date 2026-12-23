#include "common.h"
#include "battle.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "item.h"
#include "battle/bc_object3.h"
#include "battle/bc_object6.h"
#include "battle/bc_object8.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object17.h"
#include "battle/bc_object21.h"
#include "battle/bc_object10.h"
#include "battle/bc_object9.h"
#include "stage/stage_006.h"

#define FUNC_800C0BB8_LIST_END 0xFF
#define FUNC_800C0FD4_FLAG_UNK1 0x1
#define FUNC_800C0FD4_FLAG_UNK2 0x2
#define FUNC_800C0FD4_FLAG_UNK4 0x4
#define FUNC_800C0FD4_ARG1_UNK80 0x80
#define FUNC_800C0FD4_ARG1_UNK7F 0x7F
#define FUNC_800C0FD4_UNK_80 0x80
#define FUNC_800C0FD4_UNK_1F 0x1F
#define FUNC_800C0DB0_FLAG_1 0x1
#define FUNC_800C0DB0_FLAG_2 0x2
#define FUNC_800C0DB0_FLAG_4 0x4
#define FUNC_800C0DB0_FLAG_8 0x8
#define FUNC_800C0DB0_FLAG_10 0x10
#define FUNC_800C0DB0_FLAG_20 0x20
#define FUNC_800C0DB0_FLAG_40 0x40
#define FUNC_800C0DB0_FLAG_800 0x800
#define FUNC_800C0DB0_FLAG_8000 0x8000
#define FUNC_800C0DB0_WORK_FLAG_80 0x80
#define FUNC_800C0DB0_WORK_FLAG_100000 0x100000
#define FUNC_800C0DB0_ANGLE_400 0x400
#define FUNC_800C0DB0_ANGLE_800 0x800
#define FUNC_800C0DB0_ANGLE_MASK 0xFFF
#define FUNC_800C197C_OP_80 0x80
#define FUNC_800C197C_OP_A0 0xA0
#define FUNC_800C197C_OP_A1 0xA1

typedef union {
    /** 0x00 */ u8 *bytes;
    /** 0x00 */ s16 *halfs;
} func_800C112C_table;

extern BattleEffectSlot *D_800F1A54;
extern u8 *D_800F1A58;
extern EffectStruct *D_800F1A5C;
extern u8 D_800F1A50;
extern BattleEffectSlot *D_800F1A60;
extern func_800C112C_table D_800F1A68;
extern u8 D_800E3F48[];
extern s32 D_8013EFD8;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ u8 pad10[0x15 - 0x10];
    /** 0x15 */ u8 unk15;
} func_800C2AB0_work;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ u8 *unk10;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ u16 unk16;
} func_800C0BB8_work;

typedef union {
    /** 0x00 */ func_800C90D0_arg3 unk0;
    /** 0x00 */ s32 word;
    /** 0x00 */ struct {
        /** 0x00 */ u8 unk0;
        /** 0x01 */ u8 unk1;
        /** 0x02 */ u8 unk2;
        /** 0x03 */ u8 unk3;
    } byte;
} func_800C0DB0_unk8;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ func_800C0DB0_unk8 unk8;
} func_800C0DB0_work;

// A slot's unk078 points at an attachment that carries its own rotation after the EffectAttachment part.
typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_800C112C_unk078;

static s32 func_800C0CB8(BattleEffectSlot *, s32);
static s32 func_800C112C(s16);
static void func_800C15EC(s16, s32);
static s32 func_800C197C(s32, u8 **);
static u8 *func_800C0D00(s32 a0);
// func_800C197C passes this a slot in one case and nothing in the other, so the match needs it without a parameter list.
static s32 func_800C0D3C();
static u8 *func_800C0FD4(u8 *arg0, u16 arg1);
static void func_800C29C4(BattleEffectSlot *arg0, s32 arg1);
static u8 *func_800C0DB0(BattleEffectSlot *arg0, u8 *arg1, s32 arg2);
static s32 func_800C2A38(func_800C2AB0_work *work);
static s32 func_800C0BB8(func_800C0BB8_work *arg0);

static s32 func_800C0BB8(func_800C0BB8_work *arg0) {
    if (arg0->unk10[0] != FUNC_800C0BB8_LIST_END) {
        arg0->unk16++;
        if (arg0->unk16 >= arg0->unk10[0]) {
            func_800C550C(arg0->unkC, 0, arg0->unk14);
            arg0->unk10++;
            arg0->unk14 = arg0->unk14 != 1;
        }
    }
    if (!(arg0->unkC->flags & BATTLE_SLOT_FLAG_UNK02) || (arg0->unkC->unk074->unk2C & EFFECT_STRUCT_FLAG_UNK40) || arg0->unkC->unk074->unk0 != arg0->unk15) {
        func_800C550C(arg0->unkC, 0, 0);
        arg0->unkC->flags |= BATTLE_SLOT_FLAG_UNK400;
        return 2;
    }
    return 0;
}

static s32 func_800C0CB8(BattleEffectSlot *arg0, s32 arg1) {
    s16 *table;

    table = arg0->unk060.mesh->unk00C.s;
    if (table[0] < arg1 || table[arg1] == 0) {
        return 0;
    }
    return 1;
}

static u8 *func_800C0D00(s32 a0) {
    u16 *table;
    D_800F1A5C->unk0 = a0;
    table = D_800F1A54->unk060.mesh->unk00C.u;
    a0 &= 0xFF;
    return (u8 *)table + table[a0];
}

static s32 func_800C0D3C() {
    EffectStruct *ptr = D_800F1A5C;
    if (ptr->unk3 != 0) {
        if (func_800C0CB8(D_800F1A54, ptr->unk3) != 0) {
            EffectStruct *ptr2 = D_800F1A5C;
            s32 val = ptr2->unk3;
            ptr2->unk3 = 0;
            return val;
        }
    }
    return (u8)func_800B5604(D_800F1A54);
}

static u8 *func_800C0DB0(BattleEffectSlot *arg0, u8 *arg1, s32 arg2) {
    func_800C0DB0_work *work;
    u8 flags;
    s32 angle;
    s32 mask;
    u8 count;

    work = func_800B3698(sizeof(func_800C0DB0_work));
    work->unk8.word = FUNC_800C0DB0_WORK_FLAG_100000;
    work->unk8.byte.unk0 = *arg1++;
    flags = *arg1++;
    angle = (func_800B5528(&D_800E3D70, &D_800E3D78) + FUNC_800C0DB0_ANGLE_400) & FUNC_800C0DB0_ANGLE_MASK;
    if (flags & FUNC_800C0DB0_FLAG_1) {
        work->unk8.byte.unk1 = *arg1++;
    }
    if (flags & FUNC_800C0DB0_FLAG_2) {
        work->unk8.byte.unk2 = *arg1++;
    }
    if (flags & FUNC_800C0DB0_FLAG_4) {
        work->unk8.byte.unk3 = *arg1++;
    }
    if (angle >= FUNC_800C0DB0_ANGLE_800) {
        work->unk8.byte.unk2 |= FUNC_800C0DB0_WORK_FLAG_80;
    }
    if (flags & FUNC_800C0DB0_FLAG_8) {
        // The arithmetic form is needed for the match; a ternary compiles to a branch.
        mask = -((flags & FUNC_800C0DB0_FLAG_20) >> 5) & -FUNC_800C0DB0_FLAG_8000;
        if (arg2 == 0) {
            func_800C90D0(arg0, *arg1++, mask, &work->unk8.unk0);
        }
    } else if (flags & FUNC_800C0DB0_FLAG_10) {
        count = arg0->unk060.mesh->skeleton->count;
        // The cast is needed for the match: it makes both divisions unsigned (divu).
        D_800F1A50 = (D_800F1A50 + (u32)func_80023D04() % (count - 1) + 1) % count;
        mask = FUNC_800C0DB0_FLAG_800;
        if (flags & FUNC_800C0DB0_FLAG_20) {
            mask = FUNC_800C0DB0_FLAG_8000 | FUNC_800C0DB0_FLAG_800;
        }
        if (arg2 == 0) {
            func_800C90D0(arg0, D_800F1A50, mask, &work->unk8.unk0);
        }
    } else if (flags & FUNC_800C0DB0_FLAG_40) {
        work->unk0.vx = func_800C2C28(arg1);
        work->unk0.vy = func_800C2C28(arg1 + 2);
        work->unk0.vz = func_800C2C28(arg1 + 4);
        arg1 += 6;
        if (arg2 == 0) {
            func_800C9014(arg0, &work->unk0, &work->unk8.unk0);
        }
    } else {
        if (arg2 == 0) {
            func_800C922C(arg0, &work->unk8.unk0);
        }
    }
    func_800B36B8(sizeof(func_800C0DB0_work));
    return arg1;
}

static u8 *func_800C0FD4(u8 *arg0, u16 arg1) {
    SVECTOR *v;
    BattleEffectSlot *slot;
    u8 index;
    u8 flags;
    s32 mask;
    s32 screenX;

    v = func_800B3698(sizeof(SVECTOR));
    index = *arg0++;
    flags = *arg0++;
    if (flags & FUNC_800C0FD4_FLAG_UNK4) {
        screenX = FUNC_800C0FD4_UNK_80;
    } else {
        if (flags & FUNC_800C0FD4_FLAG_UNK1) {
            slot = &D_800EF2D0[D_800F1A24];
        } else {
            slot = D_800F1A54;
        }
        func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, v);
        screenX = func_800C438C(v);
    }
    if (flags & FUNC_800C0FD4_FLAG_UNK2) {
        mask = *arg0++ << 8;
    } else {
        mask = 0;
    }
    if ((arg1 & FUNC_800C0FD4_ARG1_UNK80) && func_800BD304() != 0) {
        func_800C4900(FUNC_800C0FD4_UNK_1F, mask, screenX);
    } else {
        switch (arg1 & FUNC_800C0FD4_ARG1_UNK7F) {
        case 0:
            func_800C4864(D_800F1A54, index, mask, screenX);
            break;
        case 1:
            func_800C4900(index, mask, screenX);
            break;
        }
    }
    func_800B36B8(sizeof(SVECTOR));
    return arg0;
}

static s32 func_800C112C(s16 arg0) {
    SVECTOR vec;
    func_800C112C_unk078 *attach;
    s16 *table;
    s32 index;
    s32 i;

    if (arg0 >= 120) {
        index = 127 - arg0;
        table = D_800F1A68.halfs;
        return table[index];
    }
    if ((u16)arg0 < 8) {
        return D_800F1A5C->unk14.halfs[arg0];
    }
    switch (arg0) {
    case 8:
        return D_800F1A5C->unk2C;
    case 9:
        return D_800F1A58[6];
    case 10:
        return D_800F1A58[7];
    case 11:
        return D_800F1A5C->unk2;
    case 12:
        return func_80023D04();
    case 13:
        return D_800F1A5C->unk24;
    case 14:
        return D_800F1A5C->unk26;
    case 15:
        return D_800F1A5C->unk28;
    case 16:
        return D_800F1A20;
    case 17:
        return D_800F1A28;
    case 18:
        return D_800F1A64;
    case 19:
        return D_800F1A66;
    case 20:
        attach = (func_800C112C_unk078 *)D_800F1A54->unk078;
        if (attach != NULL) {
            return attach->unk1C.vx;
        }
        return 0;
    case 21:
        attach = (func_800C112C_unk078 *)D_800F1A54->unk078;
        if (attach != NULL) {
            return attach->unk1C.vy;
        }
        return 0;
    case 22:
        attach = (func_800C112C_unk078 *)D_800F1A54->unk078;
        if (attach != NULL) {
            return attach->unk1C.vz;
        }
        return 0;
    case 23:
        return D_800F1A54->facing & FUNC_800C0DB0_ANGLE_MASK;
    case 28:
        if (D_800F1A54 < &D_800EF2D0[3]) {
            return ((D_800F1A54->facing & FUNC_800C0DB0_ANGLE_MASK) >= 0x801) << 12;
        }
        return 0x800;
    case 24:
        return D_800F1A24;
    case 25:
        return func_800BD2EC();
    case 26:
        return D_800F1A1A & FUNC_800C0DB0_ANGLE_MASK;
    case 27:
        return D_800F1A54 - D_800EF2D0;
    case 31:
        return D_800F1A54->unk8;
    case 34:
        return D_800ED148.unk1308;
    case 35:
        return D_800F02F4.hw;
    case 36:
        return D_800F1A54->unk09A;
    case 40:
        return D_800EEC58 != NULL;
    case 41:
        return D_800F16BD;
    case 42:
        return D_800F1A54->unk026;
    case 44:
        // The original loads this halfword as signed; the field is unsigned for its other users.
        return (s16)D_800F1A54->unk18;
    case 37:
        return D_800F1A54->unk094;
    case 38:
        return D_800F1A54->unk096;
    case 39:
        return D_800F1A54->unk098;
    case 46:
        for (i = 0; i < 7; i++) {
            if ((D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) && &D_800EF2D0[i] != D_800F1A54) {
                if (func_800C5A34(&D_800EF2D0[i], 26, 64) != 0) {
                    return 1;
                }
            }
        }
        return 0;
    case 51:
        return g_battleConfig.battleSceneId;
    case 53:
        func_800B3960(&D_800EF2D0[D_800F1A24], FUNC_800B3960_UNK_F1, FUNC_800B3960_ARG2_UNK800, &vec);
        return vec.vy - D_800EF2D0[D_800F1A24].pos.vy;
    case 54:
        func_800B3960(&D_800EF2D0[D_800F1A24], FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK800, &vec);
        return vec.vy - D_800EF2D0[D_800F1A24].pos.vy;
    case 55:
        return D_800F1A54->flags & BATTLE_SLOT_FLAG_UNK04;
    }
    return 0;
}

static void func_800C15EC(s16 arg0, s32 arg1) {
    func_800C112C_unk078 *attach;
    EffectSkeleton *skeleton;
    s32 index;

    if (arg0 >= 120) {
        index = 127 - arg0;
        D_800F1A68.halfs[index] = arg1;
    }
    if ((u16)arg0 < 8) {
        D_800F1A5C->unk14.halfs[arg0] = arg1;
    } else {
        switch (arg0) {
        case 8:
            D_800F1A5C->unk2C = arg1;
            break;
        case 11:
            D_800F1A5C->unk2 = arg1;
            break;
        case 13:
            D_800F1A5C->unk24 = arg1;
            break;
        case 14:
            D_800F1A5C->unk26 = arg1;
            break;
        case 15:
            D_800F1A5C->unk28 = arg1;
            break;
        case 18:
            D_800F1A64 = rsin(arg1);
            break;
        case 19:
            D_800F1A66 = rcos(arg1);
            break;
        case 20:
            attach = (func_800C112C_unk078 *)D_800F1A54->unk078;
            if (attach != NULL) {
                attach->unk1C.vx = arg1;
            }
            break;
        case 21:
            attach = (func_800C112C_unk078 *)D_800F1A54->unk078;
            if (attach != NULL) {
                attach->unk1C.vy = arg1;
            }
            break;
        case 22:
            attach = (func_800C112C_unk078 *)D_800F1A54->unk078;
            if (attach != NULL) {
                attach->unk1C.vz = arg1;
            }
            break;
        case 23:
            D_800F1A54->facing = arg1;
            break;
        case 29:
            skeleton = D_800F1A54->unk060.mesh->skeleton;
            skeleton->unk004[0] = arg1;
            break;
        case 30:
            skeleton = D_800F1A54->unk060.mesh->skeleton;
            skeleton->unk004[1] = arg1;
            break;
        case 32:
            if (arg1 < 0) {
                D_800F1A54->unk07C &= ~(1 << ~arg1);
            } else {
                D_800F1A54->unk07C |= 1 << (arg1 - 1);
            }
            break;
        case 33:
            D_800EF2D0[D_800F1A24].unkC = arg1;
            break;
        case 36:
            D_800F1A54->unk09A = arg1;
            break;
        case 37:
            D_800F1A54->unk094 = arg1;
            break;
        case 38:
            D_800F1A54->unk096 = arg1;
            break;
        case 39:
            D_800F1A54->unk098 = arg1;
            break;
        case 42:
            D_800F1A54->unk026 = arg1;
            break;
        case 43:
            D_800F1A54->unk91 = arg1;
            break;
        case 44:
            D_800F1A54->pos.vz = arg1;
            D_800F1A54->unk18 = arg1;
            break;
        case 45:
            D_800EF2D0[D_800F1A24].unk096 = arg1;
            break;
        case 47:
            D_8013EFD8 = arg1;
            break;
        case 48:
            D_800EF2D0[D_800F1A24].unkC = arg1;
            break;
        case 49:
            D_800EF2D0[D_800F1A24].facing = arg1;
            break;
        case 50:
            D_800EF2D0[D_800F1A24].unk10 = arg1;
            break;
        case 52:
            D_800EF2D0[D_800F1A24].pos.vy = arg1;
            break;
        }
    }
}

static s32 func_800C197C(s32 arg0, u8 **arg1) {
    SVECTOR vec;
    BattleEffectSlot *slot;
    BattleEffectSlot *next;
    func_800C0BB8_work *work;
    u8 *count;
    s32 value;
    s32 id;
    s32 index;
    s32 last;
    s32 i;
    u8 op;
    u8 code;

    op = arg0;
    if (op < FUNC_800C197C_OP_80) {
        func_800BD0B4(D_800F1A54, op);
        D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK08 | EFFECT_STRUCT_FLAG_UNK02;
        return -1;
    }
    switch (op) {
    case FUNC_800C197C_OP_A0:
        id = **arg1;
        if (*D_800F1A58 != id || (D_800F1A5C->unk2C & EFFECT_STRUCT_FLAG_UNK04)) {
            func_800BD0B4(D_800F1A54, id);
            D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK02;
        }
        (*arg1)++;
        return 0;
    case 0xB9:
        D_800F1A5C->unk1 = **arg1 - 1;
        (*arg1)++;
        return -1;
    case 0xA2:
        func_800B37B4(D_800F1A54);
        *arg1 = func_800C0D00((u8)func_800C0D3C());
        break;
    case 0xA3:
        D_800F1A5C->unk2 = D_800F1A5C->unk0;
        if (D_800F1A5C->unk3 != 0 && func_800C0CB8(D_800F1A54, D_800F1A5C->unk3) != 0) {
            *arg1 = func_800C0D00(D_800F1A5C->unk3);
        } else {
            D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK40;
        }
        D_800F1A5C->unk3 = 0;
        return 0;
    case 0xA4:
        D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK04;
        return 0;
    case 0xA5:
        if (D_800EEC5C & BATTLE_STATE_UNK40000000) {
            func_800C744C(D_800F1A54, 1);
            D_800EEC5C &= ~BATTLE_STATE_UNK40000000;
        } else {
            func_800C744C(D_800F1A54, **arg1);
        }
        (*arg1)++;
        return 0;
    case 0xA6:
        vec.vx = func_800C2C28(*arg1 + 1);
        vec.vy = func_800C2C28(*arg1 + 3);
        vec.vz = func_800C2C28(*arg1 + 5);
        func_800C3568(D_800F1A54, **arg1, &vec, func_800C2C28(*arg1 + 7));
        *arg1 += 9;
        return 0;
    case 0xA7:
        *arg1 = func_800C0D00(**arg1);
        return 0;
    case 0xA8:
        func_800C63D4(D_800F1A54, **arg1);
        (*arg1)++;
        return 0;
    case 0xA9:
        func_800BC7D4(D_800F1A54);
        // fallthrough
    case FUNC_800C197C_OP_A1:
        return -1;
    case 0xB2:
        func_800BD260();
        return 0;
    case 0xAA:
        func_800BD230();
        return 0;
    case 0xB7:
        func_800BD2AC();
        return 0;
    case 0xAB:
        D_800E3F52 = 0;
        D_800F1A60 = D_800F1A54;
        last = *(*arg1)++;
        count = &D_800E3F48[1];
        *count = 1;
        code = *(*arg1)++;
        while (code != FUNC_800C197C_OP_A1) {
            if (code < FUNC_800C197C_OP_80) {
                *count += func_800BD040(D_800F1A54, code);
            } else if (code == FUNC_800C197C_OP_A0) {
                *++count = 0;
            }
            code = *(*arg1)++;
        }
        D_800E3F48[0] = count - &D_800E3F48[1];
        func_800DDCC8(D_800E3F48);
        func_800DDD70(last);
        return 0;
    case 0xAC:
        id = **arg1;
        if (id == 0) {
            id = (u8)func_800C0D3C(D_800F1A54);
        }
        func_800B37B4(D_800F1A54);
        D_800F1A54->unk060.mesh = D_800F1A54->unk060.unk008;
        if (D_800F1A54->unk078 != NULL) {
            D_800F1A54->unk078->mesh = D_800F1A54->unk078->unk008;
        }
        D_800F1A54->unk02 &= ~BATTLE_SLOT_UNK02_FLAG_UNK08;
        func_800C2AB0(D_800F1A54, id | FUNC_800C2AB0_ARG1_UNK1000);
        *arg1 = NULL;
        return -1;
    case 0xAD:
        value = func_800C2C28(*arg1 + 1);
        func_800C3DD4(D_800F1A54, &D_800EF2D0[D_800F1A24], (*arg1)[0], value, (*arg1)[3]);
        *arg1 += 4;
        return 0;
    case 0xAE:
        value = func_800C2C28(*arg1 + 2);
        func_800C3E64(D_800F1A54, &D_800EF2D0[D_800F1A24], (*arg1)[0], (*arg1)[1], value, (*arg1)[4]);
        *arg1 += 5;
        return 0;
    case 0xAF:
        func_800C2AB0(&D_800EF2D0[D_800F1A24], **arg1);
        (*arg1)++;
        break;
    case 0xBF:
        if (func_800BD31C() != 0 && func_800BD334() != 0) {
            if (D_800F1A24 >= 3 || !(D_800EF2D0[D_800F1A24].unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK100000 | BATTLE_SLOT_UNK8_FLAG_UNK200000))) {
                func_800C2BD0(&D_800EF2D0[D_800F1A24], **arg1);
            }
        }
        (*arg1)++;
        break;
    case 0xB1:
        *arg1 = func_800C4228(D_800F1A54, 1, **arg1, *arg1 + 1);
        break;
    case 0x99:
        *arg1 = func_800C4228(D_800F1A54, 0, **arg1, *arg1 + 1);
        break;
    case 0xB0:
        *arg1 = func_800C0DB0(D_800F1A54, *arg1, 0);
        break;
    case 0xB4:
        func_800BD334();
        value = func_800BD304();
        *arg1 = func_800C0DB0(&D_800EF2D0[D_800F16BC[0]], *arg1, value);
        break;
    case 0xB5:
    case 0xB6:
        *arg1 = func_800C0FD4(*arg1, 0);
        break;
    case 0xB8:
        *arg1 = func_800C0FD4(*arg1, 1);
        break;
    case 0x97:
        *arg1 = func_800C0FD4(*arg1, FUNC_800C0FD4_ARG1_UNK80);
        break;
    case 0x98:
        *arg1 = func_800C0FD4(*arg1, FUNC_800C0FD4_ARG1_UNK80 | 1);
        break;
    case 0xBA:
        func_800BD06C(D_800F1A54);
        return 0;
    case 0xBB:
        func_800BD5FC();
        return 0;
    case 0xBD:
        func_800C550C(D_800F1A54, (*arg1)[0], (*arg1)[1]);
        *arg1 += 2;
        break;
    case 0x9B:
        value = func_800C112C((*arg1)[1]);
        func_800C550C(D_800F1A54, (*arg1)[0], value);
        *arg1 += 2;
        break;
    case 0xBE:
        func_800C550C(D_800F1A54, 0, 0);
        if (**arg1 != 0) {
            D_800F1A54->flags |= BATTLE_SLOT_FLAG_UNK400;
        } else {
            D_800F1A54->flags &= ~BATTLE_SLOT_FLAG_UNK400;
        }
        (*arg1)++;
        break;
    case 0x90:
        index = **arg1;
        if (index < 16) {
            if (index < 3) {
                slot = D_800F1A54;
                do {
                    next = slot->unk08C;
                    slot->unk08C = NULL;
                    slot = next;
                } while (slot != D_800F1A54);
            } else {
                D_800F1A54->unk08C = &D_800EF2D0[index];
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (D_800EF2D0[i + 3].unk4 == index) {
                    D_800F1A54->unk08C = &D_800EF2D0[i + 3];
                    break;
                }
            }
        }
        (*arg1)++;
        break;
    case 0x91:
        func_800B2E04(func_800AD564(D_800F1A54 - D_800EF2D0, (*arg1)[0]), (*arg1)[1], 3, 0);
        *arg1 += 2;
        break;
    case 0x92:
        id = *(*arg1)++;
        if (id < D_800EF2D0_COUNT) {
            func_800C02D4(D_800F1A2C, 1 << id);
            return 0;
        }
        func_800C02D4(D_800F1A54 - D_800EF2D0, D_800F1A1C);
        return 0;
    case 0x93:
        if ((*arg1)[0] < 16) {
            func_800C2AB0(&D_800EF2D0[(*arg1)[0]], (*arg1)[1]);
        } else {
            for (i = 0; i < D_800EF2D0_COUNT; i++) {
                if ((D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) && D_800EF2D0[i].unk4 == (*arg1)[0] && &D_800EF2D0[i] != D_800F1A54) {
                    func_800C2AB0(&D_800EF2D0[i], (*arg1)[1]);
                }
            }
        }
        *arg1 += 2;
        break;
    case 0x94:
        D_800F1A54->flags ^= BATTLE_SLOT_FLAG_UNK20;
        break;
    case 0x95:
        D_800F1A54->pos.vx = D_800F1A54->unk14;
        D_800F1A54->pos.vz = D_800F1A54->unk18;
        break;
    case 0x96:
        func_800C3F88((*arg1)[0], (*arg1)[1], (*arg1)[2]);
        *arg1 += 3;
        break;
    case 0x9A:
        D_800F1A5C->unk2B = **arg1;
        (*arg1)++;
        break;
    case 0x9C:
        D_800F1A54->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK01;
        break;
    case 0x9D:
        func_800AD4A4(D_800F1A54 - D_800EF2D0);
        return 0;
    case 0x9E:
        func_800C40B4(D_800F1A54, &D_800EF2D0[(*arg1)[0]], (*arg1)[1]);
        *arg1 += 2;
        break;
    case 0x9F:
        work = func_800B2C58(func_800C0BB8);
        work->unkC = D_800F1A54;
        work->unk10 = *arg1;
        work->unk14 = 1;
        work->unk16 = 0;
        work->unk15 = D_800F1A5C->unk0;
        D_800F1A54->flags &= ~BATTLE_SLOT_FLAG_UNK400;
        func_800C550C(D_800F1A54, 0, 0);
        while (*(*arg1)++ != FUNC_800C0BB8_LIST_END) {
        }
        return 0;
    case FUNC_800C197C_OP_80:
        func_800C5758(D_800F1A54, **arg1);
        (*arg1)++;
        break;
    case 0x81:
        func_800C3518(D_800F1A54, **arg1);
        (*arg1)++;
        break;
    case 0x82:
        D_800F1A54->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK40;
        break;
    case 0x83:
        func_8013E000(**arg1);
        (*arg1)++;
        break;
    case 0x84:
        func_800B9114(**arg1);
        // fallthrough
    case 0xBC:
        (*arg1)++;
        break;
    case 0x85:
        D_800F1A54->flags &= ~BATTLE_SLOT_FLAG_UNK10;
        break;
    case 0x86:
        D_800F1A54->flags |= BATTLE_SLOT_FLAG_UNK10;
        break;
    }
    return 0;
}

void func_800C26B0(BattleEffectSlot *arg0) {
    SVECTOR sp10;
    u16 *table;
    u8 *cursor;
    u8 *start;
    EffectStruct *entity;
    u16 flags;

    D_800F1A54 = arg0;
    D_800F1A58 = &arg0->unk060.unk00C.unk0.b;
    entity = arg0->unk074;
    D_800F1A5C = entity;
    table = arg0->unk060.mesh->unk00C.u;
    if (entity->unk2B != 0 && !(arg0->unk02 & BATTLE_SLOT_UNK02_FLAG_UNK08)) {
        start = (u8 *)table + table[entity->unk2B];
        D_800F1A68.bytes = entity->unk30;
        func_800C2CBC(start, func_800C197C, func_800C112C, func_800C15EC);
    }
    D_800F1A68.bytes = D_800F1A5C->unk4;
    do {
        entity = D_800F1A5C;
        table = arg0->unk060.mesh->unk00C.u;
        start = (u8 *)table + table[entity->unk0];
        cursor = start + entity->unk2E;
        if (entity->unk2C & EFFECT_STRUCT_FLAG_UNK01) {
            entity->unk2C &= ~EFFECT_STRUCT_FLAG_UNK01;
            cursor = func_800C2CBC(cursor, func_800C197C, func_800C112C, func_800C15EC);
            flags = D_800F1A5C->unk2C;
            if (!(flags & EFFECT_STRUCT_FLAG_UNK01)) {
                if (!(flags & EFFECT_STRUCT_FLAG_UNK02)) {
                    if (func_800BD06C(D_800F1A54) != 0) {
                        func_800BD0B4(D_800F1A54, *D_800F1A58);
                        D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK02;
                    }
                }
            }
        } else {
            if (func_800BD06C(D_800F1A54) != 0) {
                func_800BC7D4(D_800F1A54);
                D_800F1A5C->unk2C = (D_800F1A5C->unk2C | EFFECT_STRUCT_FLAG_UNK04) & ~EFFECT_STRUCT_FLAG_UNK08;
            } else {
                D_800F1A5C->unk2C &= ~EFFECT_STRUCT_FLAG_UNK04;
            }
            if (!(D_800F1A5C->unk2C & EFFECT_STRUCT_FLAG_UNK08)) {
                if (D_800F1A5C->unk1 == 0) {
                    cursor = func_800C2CBC(cursor, func_800C197C, func_800C112C, func_800C15EC);
                } else {
                    D_800F1A5C->unk1--;
                }
            }
        }
    } while (cursor == NULL);
    start = (u8 *)table + table[D_800F1A5C->unk0];
    D_800F1A5C->unk2E = cursor - start;
    if (D_800F1A5C->unk3 != 0 && (D_800F1A5C->unk2C & EFFECT_STRUCT_FLAG_UNK40)) {
        func_800C2AB0(D_800F1A54, D_800F1A5C->unk3);
    }
    if (D_800E3F52 != 0) {
        func_800B3960(D_800F1A60, FUNC_800B3960_UNK_F1, 0, &sp10);
        func_800C48A8(D_800F1A60, D_800F1A60->unk4 == 0, 0, &sp10);
        D_800E3F52 = 0;
    }
    D_800F1A5C->unk2A++;
}

static void func_800C29C4(BattleEffectSlot *arg0, s32 arg1) {
    EffectStruct *ptr;

    if (arg0->unk4 == 0x8F) {
        return;
    }
    ptr = arg0->unk074;
    if (func_800C0CB8(arg0, arg1) == 0) {
        ptr->unk2C |= EFFECT_STRUCT_FLAG_UNK40;
    } else {
        ptr->unk0 = arg1;
        ptr->unk3 = 0;
        ptr->unk2E = 0;
        ptr->unk2C = 1;
        ptr->unk2A = 0;
    }
}

static s32 func_800C2A38(func_800C2AB0_work *work) {
    BattleEffectSlot *head;
    BattleEffectSlot *slot;

    head = work->unkC;
    slot = head;
    while (1) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            func_800C29C4(slot, work->unk15);
        }
        slot = slot->unk08C;
        if (slot == head) {
            break;
        }
        if (slot == NULL) {
            break;
        }
    }
    return 2;
}

void func_800C2AB0(BattleEffectSlot *arg0, s32 arg1) {
    BattleEffectSlot *head;
    func_800C2AB0_work *work;
    EffectStruct *entity;

    if (arg1 == 0) {
        return;
    }
    if ((arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK08 | BATTLE_SLOT_UNK8_FLAG_UNK10)) && !(arg1 & FUNC_800C2AB0_ARG1_UNK1000)) {
        return;
    }
    arg1 &= ~FUNC_800C2AB0_ARG1_UNK1000;
    if (arg0->unk08C != NULL) {
        work = func_800B2C58(func_800C2A38);
        if (work != NULL) {
            work->unkC = arg0;
            work->unk15 = arg1;
            head = arg0;
            while (1) {
                if (arg0->flags & BATTLE_SLOT_FLAG_UNK02) {
                    entity = arg0->unk074;
                    entity->unk2C &= ~EFFECT_STRUCT_FLAG_UNK40;
                }
                arg0 = arg0->unk08C;
                if (arg0 == head) {
                    break;
                }
                if (arg0 == NULL) {
                    break;
                }
            }
        }
    } else {
        func_800C29C4(arg0, arg1);
    }
}
