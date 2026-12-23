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
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object17.h"
#include "battle/bc_object21.h"
#include "battle/bc_object10.h"
#include "battle/bc_object9.h"
#include "stage/stage_006.h"

#define FUNC_800BF168_KIND_COUNT 6
#define FUNC_800BF168_KIND_FFFC 0xFFFC
#define FUNC_800BF168_KIND_FFFA 0xFFFA
#define FUNC_800BF308_UNK1_ED 0xED
#define FUNC_800BF92C_ARG1_UNK3 3
#define FUNC_800C0BB8_LIST_END 0xFF
#define FUNC_800C0FD4_FLAG_UNK1 0x1
#define FUNC_800C0FD4_FLAG_UNK2 0x2
#define FUNC_800C0FD4_FLAG_UNK4 0x4
#define FUNC_800C0FD4_ARG1_UNK80 0x80
#define FUNC_800C0FD4_ARG1_UNK7F 0x7F
#define FUNC_800C0FD4_UNK_80 0x80
#define FUNC_800C0FD4_UNK_1F 0x1F
#define FUNC_800BFC14_UNK2_FLAG_UNK1 0x1
#define FUNC_800BFC14_UNK3_FLAG_UNK1 0x1
#define FUNC_800BFC14_UNK3_FLAG_UNK4 0x4
#define FUNC_800BFC14_UNK3_FLAG_UNK10 0x10
#define FUNC_800BFC14_UNK_10 0x10
#define FUNC_800BFC14_UNK_38 0x38
#define FUNC_800BFC14_UNK_45 0x45
#define FUNC_800BFC14_UNK_808080 0x808080u
#define FUNC_800BFC14_UNK_408040 0x408040
#define FUNC_800BF7E8_ARG1_UNK10 0x10
#define FUNC_800BF9EC_ENTRY_COUNT 10
#define FUNC_800BF9EC_UNK_46 0x46
#define FUNC_800BF9EC_X_MIN 32
#define FUNC_800BF9EC_X_MAX 288
#define FUNC_800BF9EC_Y_MIN 32
#define FUNC_800BF9EC_Y_MAX 152
#define FUNC_800BF9EC_RESULT_UNK0 0
#define FUNC_800BF9EC_RESULT_UNK2 2
#define FUNC_800BFDA0_FLAG_80000 (1 << 19)
#define FUNC_800BFDA0_FLAG_800000 (1 << 23)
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
extern u8 D_800F1940[];
extern u8 D_800E3F48[];
extern func_800C90D0_arg3 D_800E3F44;
extern s32 D_8013EFD8;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ MATRIX unk20[4];
    /** 0xA0 */ MATRIX unkA0;
} func_800C07B4_data;

extern func_800C07B4_data D_800F1950;
extern s16 D_800F1A10[];
extern MATRIX D_800F1A30;

s32 func_800C0CB8(BattleEffectSlot *, s32);
s32 func_800C112C(s16);
void func_800C15EC(s16, s32);
s32 func_800C197C(s32, u8 **);
u8 *func_800C0D00(s32 a0);
s32 func_800C0D3C(void);
u8 *func_800C0FD4(u8 *arg0, u16 arg1);
static void func_800C29C4(BattleEffectSlot *arg0, s32 arg1);
static void func_800BFDA0(BattleEffectSlot *arg0, s32 arg1, s32 arg2);
static s32 func_800C07B4(s16 arg0, MATRIX *arg1);
s32 func_800BD3A0(void);
void func_800BD230(void);
s32 func_800BF168(func_800BECB0_arg0 *arg0);
s32 func_800BF308(func_800BECB0_arg0 *arg0);
void func_800BF444(D_800F16A4_Struct *arg0);

typedef union {
    /** 0x00 */ s32 word;
    /** 0x00 */ struct {
        /** 0x00 */ s16 unk0;
        /** 0x02 */ s16 unk2;
    } half;
} func_800BF9EC_pos;

typedef union {
    /** 0x00 */ CVECTOR cv;
    /** 0x00 */ u32 word;
} func_800BF9EC_color;

typedef struct {
    /** 0x00 */ func_800B2A84_Node unk0;
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 pad12[6];
    /** 0x18 */ func_800BF9EC_pos unk18;
    /** 0x1C */ func_800BF9EC_color unk1C;
} func_800BF9EC_arg0;

typedef struct {
    /** 0x00 */ s8 unk0;
    /** 0x01 */ u8 unk1;
} func_800BF9EC_entry;

typedef struct {
    /** 0x00 */ func_800BF9EC_pos unk0;
    /** 0x04 */ func_800BF9EC_color unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
} func_800BF9EC_scratch;

extern func_800BF9EC_entry D_800E3F1C[][FUNC_800BF9EC_ENTRY_COUNT];
s32 func_800BF9EC(func_800BF9EC_arg0 *arg0);
static u8 *func_800C0DB0(BattleEffectSlot *arg0, u8 *arg1, s32 arg2);

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ u8 pad10[0x10];
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ u8 pad40[0x10];
} func_800C0178_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ u8 pad10[0x15 - 0x10];
    /** 0x15 */ u8 unk15;
} func_800C2AB0_work;

s32 func_800C2A38(func_800C2AB0_work *work);

typedef struct {
    /** 0x00 */ u8 pad0[0x10];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ u8 pad48[0x78 - 0x48];
} func_800C02D4_scratch;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ u8 *unk10;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ u16 unk16;
} func_800C0BB8_work;

static s32 func_800C0BB8(func_800C0BB8_work *arg0);

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 pad12[6];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[2];
    /** 0x1C */ u32 unk1C;
} func_800BFC14_work;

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

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_800C112C_unk078;

/**
 * @brief Process render state machine for an entity.
 *
 * Reads state byte at offset 0xD of the entity. In state 0, calls
 * func_800BD3A0 to search for available render slots; if none found
 * (returns 0), advances to state 1. In state 1, calls func_800BD230
 * and writes 0xFF to byte 1 of the pointer at offset 0x10, returning 2.
 *
 * @param a0 Pointer to entity state structure.
 * @return 0 if slot search found a match, 2 if render setup completed.
 */
s32 func_800BF0E8(u8 *a0) {
    u8 state = a0[0xD];
    u8 *ptr = *(u8 **)(a0 + 0x10);

    switch (state) {
    case 0:
        if (func_800BD3A0() != 0) {
            return 0;
        }
        a0[0xD] = a0[0xD] + 1;
    case 1:
        func_800BD230();
        *(u8 *)(ptr + 1) = 0xFF;
        return 2;
    }
}

s32 func_800BF168(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr = arg0->unk10;
    u32 kind = D_800F16A4->unk4;

    switch (arg0->unkD) {
    case 0:
        func_800BD5FC();
        func_800BD658();
        if (kind < FUNC_800BF168_KIND_COUNT) {
            D_800F16A0 = kind + 2;
        } else if (kind == FUNC_800BF168_KIND_FFFC || kind == FUNC_800BF168_KIND_FFFA) {
            D_800F1698.unk8 = 8;
            if (kind == FUNC_800BF168_KIND_FFFC) {
                D_800F1698.unkA = 0;
            } else {
                D_800F1698.unkA = (u8)D_800F16A4->unk6 + 0xFB;
            }
        }
        D_800F1698.unk9 = 0;
        FUNC_801A0000_ENTRY(&D_800F1698);
        D_800EEC5C |= BATTLE_STATE_UNK010;
        arg0->unkD++;
        break;
    case 1:
        if (D_800F16A4->unk4 != FUNC_800BF168_KIND_FFFC && D_800F16A4->unk4 != FUNC_800BF168_KIND_FFFA) {
            if (D_800F16A1 != 1) {
                return 0;
            }
            if (D_800F02F4.b[0] != 0) {
                break;
            }
        } else {
            if (func_800BD464() != 0) {
                return 0;
            }
            func_800BD508();
            if (kind == FUNC_800BF168_KIND_FFFC) {
                D_800EEC5C &= ~BATTLE_STATE_UNK010;
            }
        }
        ptr->unk1 = 0xFF;
        return 2;
    }
    return 0;
}

s32 func_800BF308(func_800BECB0_arg0 *arg0) {
    func_800B4E54_arg0 *ptr = arg0->unk10;
    D_800F16A4_Struct *rec = D_800F16A4;

    switch (arg0->unkD) {
    case 0:
        func_800BD658();
        if (D_800F16A4->unk0[1] == FUNC_800BF308_UNK1_ED) {
            D_800F16A0 = 2;
        } else {
            D_800F16A0 = 1;
        }
        FUNC_801A0000_ENTRY(&D_800F1698);
        D_800EEC5C |= BATTLE_STATE_UNK010;
        arg0->unkD++;
        break;
    case 1:
        if (rec->unk0[1] == FUNC_800BF308_UNK1_ED) {
            if (D_800F16A1 != 1) {
                return 0;
            }
            if (D_800F02F4.b[0] != 0) {
                break;
            }
        } else {
            if (func_800BD464() != 0) {
                break;
            }
            func_800BD508();
            D_800EEC5C &= ~BATTLE_STATE_UNK010;
        }
        ptr->unk1 = 0xFF;
        return 2;
    }
    return 0;
}

#ifdef NON_MATCHING
void func_800BF444(D_800F16A4_Struct *arg0) {
    SubEntry *entry;
    s32 i;
    s32 j;
    u8 count;
    u8 shift;

    D_800F16A4 = arg0;
    D_800F16A8 = arg0->unk8;
    D_800F16AC = &D_800EF2D0[arg0->unk0[0]];
    D_800F16B0 = 0;
    D_800F16B2 = 0;
    D_800F16B8 = 0;
    D_800F16B4 = arg0->unkC;
    count = arg0->unk11;
    for (i = 0; i < count + 1; i++, arg0++) {
        for (j = 0; j < arg0->unk10; j++) {
            entry = &arg0->unk8[j];
            D_800F16B0 |= 1 << entry->half[0].unk0;
            if (entry->half[0].unk3 & FUNC_800BF888_FLAG_UNK08) {
                shift = entry->half[0].unk3 >> 6;
                D_800F16B9 = shift;
                D_800F16B2 |= 1 << shift;
            }
            if ((arg0->unk8[j].half[0].unk2 & SUB_ENTRY_HALF_UNK2_MASK_UNK30) == SUB_ENTRY_HALF_UNK2_VALUE_UNK30) {
                D_800F16B8 |= D_800F16B8_FLAG_UNK2;
            }
        }
    }
    D_800F16BD = D_800F16A4->unk10;
    if (D_800F16BD != 0) {
        D_800F16BC[0] = D_800F16A4->unk8->half[0].unk0;
    }
    D_800F16BB = D_800F16A4->unk0[0];
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object12", func_800BF444);
#endif

s32 func_800BF5C4(func_800B4E54_arg0 *arg0) {
    func_800BECB0_arg0 *handler;
    void *task;

    // This kind of record carries a D_800F16A4_Struct where the others carry an entity.
    func_800BF444((D_800F16A4_Struct *)arg0->unk4);
    switch (D_800F16A4->unk0[1]) {
    case 0:
        if (D_800F16A4->unk10 != 0) {
            task = func_800BF0E8;
        } else {
            task = func_800BEFD0;
        }
        break;
    case 0x26:
    case 0xF4:
    case 0xFE:
        if (D_800F16A4->unk4 == 0x46 || D_800F16A4->unk4 == 0xF) {
            task = func_800BD804;
            D_800F16A4->unk0[2] = 0xB;
            D_800EEC5C |= BATTLE_STATE_UNK40000000;
        } else {
            task = func_800BE104;
        }
        break;
    case 0xEC:
    case 0xF5:
        task = func_800BE89C;
        break;
    case 0xF7:
        task = func_800BDE28;
        break;
    case 0xF1:
        task = func_800BF168;
        break;
    case 0xED:
    case 0xEE:
        task = func_800BF308;
        break;
    case 0x1C:
        D_800EEC5C |= BATTLE_STATE_UNK10000000;
    default:
        if (D_800F16A4->unk4 != 0xFFFF) {
            if (D_800F16A4->unk6 == 0) {
                task = func_800BECB0;
            } else if (D_800F16A4->unk0[2] == 0) {
            // The match needs this case inside the branch it shares.
            case 0xFC:
                task = func_800BDF94;
            } else {
                task = func_800BD804;
            }
        } else {
            task = func_800BEE78;
        }
        break;
    }
    handler = func_800B853C(task);
    handler->unkD = 0;
    handler->unk10 = arg0;
    return 8;
}

s32 func_800BF7E8(func_800BF7E8_arg0 *arg0) {
    if (!(D_800EF2D0[arg0->unkC].unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK02 | BATTLE_SLOT_UNK8_FLAG_UNK08 | BATTLE_SLOT_UNK8_FLAG_UNK10)) &&
        !(D_800EF2D0[arg0->unkC].unk074->unk2C & (EFFECT_STRUCT_FLAG_UNK40 | EFFECT_STRUCT_FLAG_UNK100))) {
        return 0;
    }
    func_800B5C10(&D_800EF2D0[arg0->unkC], FUNC_800BF7E8_ARG1_UNK10);
    return 2;
}

void func_800BF888(SubEntry *arg0) {
    u8 flags;
    BattleEffectSlot *src;
    BattleEffectSlot *dst;

    if (!(D_800EEC5C & BATTLE_STATE_UNK010)) {
        flags = arg0->half[0].unk3;
        if (flags & FUNC_800BF888_FLAG_UNK08) {
            dst = &D_800EF2D0[arg0->half[0].unk0];
            src = &D_800EF2D0[flags >> 6];
            dst->pos.vx = src->unk14;
            dst->pos.vz = src->unk18;
            func_800C2AB0(dst, 0x16);
            func_800C63D4(src, 9);
        }
    }
}

void func_800BF92C(BattleEffectSlot *arg0, s32 arg1) {
    EffectStruct *ptr;

    if (arg0->unk4 < 16) {
        if ((arg0->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK100000 | BATTLE_SLOT_UNK8_FLAG_UNK200000)) && arg1 != FUNC_800BF92C_ARG1_UNK3) {
            return;
        }
        ptr = arg0->unk074;
        if (ptr->unk2C & (EFFECT_STRUCT_FLAG_UNK40 | EFFECT_STRUCT_FLAG_UNK100)) {
            if (arg1 == 0) {
                return;
            }
            ptr->unk2 = 1;
            func_800C2AB0(arg0, arg1);
        } else {
            ptr->unk2 = 1;
        }
    } else if (arg1 != 0 && (arg0->unk074->unk2C & (EFFECT_STRUCT_FLAG_UNK40 | EFFECT_STRUCT_FLAG_UNK100))) {
        func_800C2AB0(arg0, arg1);
    } else {
        func_800C2B88(arg0, arg1);
    }
}

s32 func_800BF9EC(func_800BF9EC_arg0 *arg0) {
    func_800BF9EC_scratch *scratch;
    func_800BF9EC_entry *entry;
    u8 unk10;

    scratch = func_800B3698(sizeof(func_800BF9EC_scratch));
    if (arg0->unkD == 0) {
        func_800B3960(&D_800EF2D0[arg0->unk18.half.unk0], FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK1000, &scratch->unk8);
        func_800B6A9C();
        RotTransPers(&scratch->unk8, &arg0->unk18.word, &scratch->unk10, &scratch->unk14);
        if (arg0->unk18.half.unk0 < FUNC_800BF9EC_X_MIN) {
            arg0->unk18.half.unk0 = FUNC_800BF9EC_X_MIN;
        } else if (arg0->unk18.half.unk0 > FUNC_800BF9EC_X_MAX) {
            arg0->unk18.half.unk0 = FUNC_800BF9EC_X_MAX;
        }
        if (arg0->unk18.half.unk2 < FUNC_800BF9EC_Y_MIN) {
            arg0->unk18.half.unk2 = FUNC_800BF9EC_Y_MIN;
        } else if (arg0->unk18.half.unk2 > FUNC_800BF9EC_Y_MAX) {
            arg0->unk18.half.unk2 = FUNC_800BF9EC_Y_MAX;
        }
    }
    entry = &D_800E3F1C[arg0->unkC][arg0->unkD];
    scratch->unk0.half.unk0 = arg0->unk18.half.unk0 - arg0->unkE;
    scratch->unk0.half.unk2 = arg0->unk18.half.unk2 + entry->unk0;
    if (entry->unk1 == 0) {
        scratch->unk4.word = arg0->unk1C.word;
    } else {
        SetFarColor(0, 0, 0);
        DpqColor(&arg0->unk1C.cv, (entry->unk1 & 0xF) << 8, &scratch->unk4.cv);
        scratch->unk4.cv.cd = 4;
    }
    unk10 = arg0->unk10;
    if (unk10 != FUNC_800BFC14_UNK_45) {
        func_800D0D54(D_800FA5E8->unk0000, scratch->unk0.word, &arg0->unk10, scratch->unk4.word);
    } else {
        arg0->unk10 = FUNC_800BF9EC_UNK_46;
        func_800D0D54(D_800FA5E8->unk0000, scratch->unk0.word, &arg0->unk10, scratch->unk4.word);
        arg0->unk10 = unk10;
        scratch->unk0.half.unk2 -= 0xC;
        func_800D0D54(D_800FA5E8->unk0000, scratch->unk0.word, &arg0->unk10, scratch->unk4.word);
    }
    func_800B36B8(sizeof(func_800BF9EC_scratch));
    arg0->unkD++;
    return (arg0->unkD < FUNC_800BF9EC_ENTRY_COUNT) ? FUNC_800BF9EC_RESULT_UNK0 : FUNC_800BF9EC_RESULT_UNK2;
}

void func_800BFC14(SubEntryHalf *arg0) {
    func_800BFC14_work *work;
    s32 value;
    s32 divisor;
    u8 *p;
    s32 count;
    u8 flags;

    if ((arg0->unk2 & FUNC_800BFC14_UNK2_FLAG_UNK1) && !(arg0->unk3 & FUNC_800BFC14_UNK3_FLAG_UNK10)) {
        return;
    }
    /**
     * func_800BF9EC takes its node as its own view instead of the generic node type. Converting
     * the node to the view inside the function moves arg0 and the scratch pointer into each
     * other's registers, so the conversion happens here instead.
     */
    work = func_800B2B00(D_800F1940, (s32 (*)(func_800B2A84_Node *))func_800BF9EC);
    if (work == NULL) {
        return;
    }
    work->unkC = 0;
    work->unkD = 0;
    work->unk18 = arg0->unk0;
    flags = arg0->unk3;
    if (flags & FUNC_800BFC14_UNK3_FLAG_UNK4) {
        work->unk10 = FUNC_800BFC14_UNK_10;
        work->unk11 = 0;
        count = 8;
    } else if (flags & FUNC_800BFC14_UNK3_FLAG_UNK10) {
        work->unk10 = FUNC_800BFC14_UNK_45;
        work->unk11 = 0;
        count = 0;
    } else {
        value = arg0->unk6;
        divisor = 10000;
        while (value < divisor && divisor >= 2) {
            divisor /= 10;
        }
        p = &work->unk10;
        count = 0;
        do {
            *p++ = value / divisor + FUNC_800BFC14_UNK_38;
            value %= divisor;
            count += 4;
            divisor /= 10;
        } while (value >= 0 && divisor > 0); // the remainder never goes negative, but the loop tests it
        *p = 0;
    }
    work->unkE = count;
    if (arg0->unk3 & FUNC_800BFC14_UNK3_FLAG_UNK1) {
        work->unkC = 1;
        work->unk1C = FUNC_800BFC14_UNK_408040;
        return;
    }
    work->unkC = 0;
    work->unk1C = FUNC_800BFC14_UNK_808080;
}

static void func_800BFDA0(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    s32 index = arg0 - D_800EF2D0;

    func_800B5C70(arg0, arg1 & 0xFFFF,
                  (arg2 & ~(FUNC_800BFDA0_FLAG_80000 | FUNC_800BFDA0_FLAG_800000)) |
                      (D_800ED148.entities[index].flags & (FUNC_800BFDA0_FLAG_80000 | FUNC_800BFDA0_FLAG_800000)));
}

void func_800BFE1C(SubEntry *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->half[0].unk0];
    func_800BF7E8_arg0 *task;

    func_800A1F74(arg0);
    if (slot->unk4 == 140) {
        func_8013E000(3);
    }
    // The original reads flags together with unk02 as one word; reading the u16 field alone doesn't match.
    if ((*(u32 *)&slot->flags & (BATTLE_SLOT_FLAG_UNK02 | BATTLE_SLOT_FLAG_UNK10)) != BATTLE_SLOT_FLAG_UNK02) {
        return;
    }
    if ((arg0->half[0].unk4 & SUB_ENTRY_HALF_UNK4_FLAG_UNK04) &&
        !(slot->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK02 | BATTLE_SLOT_UNK8_FLAG_UNK08 | BATTLE_SLOT_UNK8_FLAG_UNK10)) &&
        !(slot->unk074->unk2C & (EFFECT_STRUCT_FLAG_UNK40 | EFFECT_STRUCT_FLAG_UNK100))) {
        func_800BFDA0(slot, arg0->half[0].unk4 & ~SUB_ENTRY_HALF_UNK4_FLAG_UNK04, arg0->half[0].unk8);
        task = func_800B2A84(D_800F1940, func_800BF7E8);
        task->unkC = slot - D_800EF2D0;
    } else {
        func_800BFDA0(slot, arg0->half[0].unk4, arg0->half[0].unk8);
    }
    if (arg0->half[0].unk2 & SUB_ENTRY_HALF_UNK2_FLAG_UNK40) {
        func_800C922C(slot, &D_800E3F44);
        func_800C63D4(slot, 7);
        func_800C4920(13, 8, &slot->pos);
        func_800C4920(14, 16, &slot->pos);
    } else {
        if (!(arg0->half[0].unk8 & SUB_ENTRY_HALF_UNK8_FLAG_UNK10000)) {
            func_800BF92C(slot, arg0->half[0].unk1);
        }
        func_800B56B8(slot);
    }
    if (!(D_800EEC5C & BATTLE_STATE_UNK10000000)) {
        if (arg0->half[0].unk3 & SUB_ENTRY_HALF_UNK3_FLAG_UNK02) {
            func_800C6D3C(0, 1, 0, 0xFF);
        }
    } else {
        D_800EEC5C &= ~BATTLE_STATE_UNK10000000;
    }
    switch (arg0->half[0].unk2 & SUB_ENTRY_HALF_UNK2_MASK_UNK30) {
    case SUB_ENTRY_HALF_UNK2_VALUE_UNK30:
        func_800C9424(slot, 38);
        break;
    case SUB_ENTRY_HALF_UNK2_VALUE_UNK10:
        func_800C9424(slot, 39);
        break;
    case SUB_ENTRY_HALF_UNK2_VALUE_UNK20:
        func_800C9424(slot, 40);
        break;
    }
    func_800BF888(arg0);
    func_800BFC14(&arg0->half[0]);
    if (arg0->half[1].unk0 != SUB_ENTRY_HALF_UNK0_UNK_FF) {
        slot = &D_800EF2D0[arg0->half[1].unk0];
        func_800B5C70(slot, arg0->half[1].unk4, arg0->half[1].unk8);
        func_800BF92C(slot, arg0->half[1].unk1);
        func_800B56B8(slot);
        func_800BFC14(&arg0->half[1]);
    }
}

/**
 * @brief Call func_800BFE1C for each of count entries at stride 0x18.
 *
 * Iterates count times, calling func_800BFE1C with a pointer that
 * advances by 0x18 bytes each iteration.
 *
 * @param ptr Base pointer to first entry.
 * @param count Number of entries to process.
 */
void func_800C00D8(SubEntry *ptr, s32 count) {
    s32 i = 0;
    while (i < count) {
        SubEntry *cur = ptr;
        ptr++;
        func_800BFE1C(cur);
        i++;
    }
}

extern u8 D_800F16C0[];

/**
 * @brief Initialize D_800F1940 buffer via func_800B2A00 and return it.
 *
 * Calls func_800B2A00 with D_800F1940, D_800F16C0, size 0x20, and count 0x14.
 *
 * @return Pointer to D_800F1940.
 */
u8 *func_800C0134(void) {
    u8 *buf = D_800F1940;
    func_800B2A00(buf, D_800F16C0, 0x20, 0x14);
    return buf;
}

s16 func_800C0178(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2, SVECTOR *arg3) {
    func_800C0178_scratch *p;
    s16 scale;
    s32 length;

    p = func_800B3698(0x50);
    p->unk0.vx = arg1->vx - arg0->vx;
    p->unk0.vy = arg1->vy - arg0->vy;
    p->unk0.vz = arg1->vz - arg0->vz;
    if ((p->unk0.vx | p->unk0.vy | p->unk0.vz) != 0) {
        length = func_800B51F8(&p->unk0, &p->unk20);
        TransposeMatrix(&p->unk20, arg2);
        scale = (length << 12) / 5000;
    } else {
        RotMatrixYXZ(arg3, arg2);
        scale = 0x1000;
    }
    arg2->t[0] = (arg0->vx + arg1->vx) / 2;
    arg2->t[1] = (arg0->vy + arg1->vy) / 2;
    arg2->t[2] = (arg0->vz + arg1->vz) / 2;
    func_800B36B8(0x50);
    return scale;
}

void func_800C02D4(u8 arg0, u16 arg1) {
    func_800C02D4_scratch *p;
    BattleEffectSlot *slot;
    BattleEffectSlot *other;
    s32 i;
    s16 scale;

    D_800F1A2C = arg0;
    D_800F1A2D = 0;
    for (i = 0; i < 7; i++) {
        if ((arg1 >> i) & 1) {
            D_800F1A24 = i;
            D_800F1A2D++;
        }
    }
    D_800F1A1C = arg1;
    p = func_800B3698(sizeof(func_800C02D4_scratch));
    slot = &D_800EF2D0[D_800F1A2C];
    p->unk18.vx = slot->pos.vx;
    p->unk18.vy = slot->unk024;
    p->unk18.vz = slot->pos.vz;
    func_800B3960(slot, FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK800, &p->unk28);
    func_800B3960(slot, FUNC_800B3960_UNK_F1, FUNC_800B3960_ARG2_UNK800, &p->unk38);
    if (D_800F1A2D == 1) {
        other = &D_800EF2D0[D_800F1A24];
        func_800B3960(other, FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK800, &p->unk30);
        func_800B3960(other, FUNC_800B3960_UNK_F1, FUNC_800B3960_ARG2_UNK800, &p->unk40);
        if (other->unk4 >= BATTLE_SLOT_UNK4_UNK60 && other->unk4 < BATTLE_SLOT_UNK4_UNK62) {
            p->unk20.vx = p->unk40.vx;
            p->unk20.vz = p->unk40.vz;
        } else {
            p->unk20.vx = other->pos.vx;
            p->unk20.vz = other->pos.vz;
        }
        p->unk20.vy = other->unk024;
        if (D_800F1A2C != D_800F1A24) {
            slot->facing = func_800B5528(&p->unk18, &p->unk20);
            D_800F1A1A = func_800B5528(&p->unk20, &p->unk18);
        } else {
            func_800B37B4(slot);
        }
    } else {
        func_800B37E0(D_800F1A1C, &p->unk20);
        p->unk30.vx = p->unk40.vx = p->unk20.vx;
        p->unk30.vy = p->unk28.vy;
        p->unk40.vy = p->unk38.vy;
        p->unk30.vz = p->unk40.vz = p->unk20.vz;
        func_800B37B4(slot);
    }
    p->unk10.vx = p->unk10.vz = 0;
    if (D_800F1A1C & (D_800F1A1C_FLAG_UNK1 | D_800F1A1C_FLAG_UNK2 | D_800F1A1C_FLAG_UNK4)) {
        p->unk10.vy = 0;
    } else {
        p->unk10.vy = FUNC_800C0DB0_ANGLE_800;
    }
    RotMatrixYXZ(&p->unk10, &D_800F1950.unkA0);
    D_800F1950.unkA0.t[0] = p->unk20.vx;
    D_800F1950.unkA0.t[1] = p->unk20.vy;
    D_800F1950.unkA0.t[2] = p->unk20.vz;
    p->unk10.vx = slot->unkC;
    p->unk10.vy = slot->facing + FUNC_800C0DB0_ANGLE_800;
    p->unk10.vz = slot->unk10;
    scale = func_800C0178(&p->unk18, &p->unk20, &D_800F1950.unk0, &p->unk10);
    D_800F1A10[0] = scale;
    if (arg1 != (1 << arg0)) {
        D_800F1A20 = (scale * 625) >> 9;
        if (D_800F1A2D == 1) {
            D_800F1A28 = D_800F1A20 - (((slot->unk026 + other->unk026) * 125) >> 8);
        }
    } else {
        D_800F1A20 = 1000;
        D_800F1A28 = 1000;
    }
    D_800F1A10[1] = func_800C0178(&p->unk28, &p->unk30, &D_800F1950.unk20[0], &p->unk10);
    D_800F1A10[2] = func_800C0178(&p->unk28, &p->unk40, &D_800F1950.unk20[1], &p->unk10);
    D_800F1A10[3] = func_800C0178(&p->unk38, &p->unk30, &D_800F1950.unk20[2], &p->unk10);
    D_800F1A10[4] = func_800C0178(&p->unk38, &p->unk40, &D_800F1950.unk20[3], &p->unk10);
    if (D_800F1A2D < 2) {
        for (i = 0; i < 7; i++) {
            if ((arg1 >> i) & 1) {
                D_800EF2D0[i].unk02 &= ~BATTLE_SLOT_UNK02_FLAG_UNK10;
            }
        }
    } else {
        for (i = 0; i < 7; i++) {
            if ((arg1 >> i) & 1) {
                D_800EF2D0[i].unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK10;
            }
        }
    }
    func_800B36B8(sizeof(func_800C02D4_scratch));
}

/**
 * @brief Clear 9 halfwords in a 3x3 structure.
 *
 * Outer loop iterates 3 rows (stride 6). Inner loop clears 3 halfwords
 * per row starting at offset 4 and going backwards.
 *
 * @param a0 Base pointer to structure.
 */
void func_800C0780(MATRIX *a0) {
    s32 i;
    s32 j;

    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            a0->m[j][i] = 0;
        }
    }
}

static s32 func_800C07B4(s16 arg0, MATRIX *arg1) {
    BattleEffectSlot *slot;
    SVECTOR vec;
    u8 index;
    u16 type = arg0;
    u8 byte = type;

    /**
     * The range check in front of the switch is in the original code: the
     * switch's own range check jumps straight to the return, so the switch
     * has no default case and the slot path sits in the else branch. Every
     * value that passes the first check has a case, so the switch never
     * falls through to the end of the function.
     */
    if ((u16)(type - 0xF1) < 9) {
        switch (arg0) {
        case 0xF1:
            return 0;
        case 0xF2:
            *arg1 = D_800F1950.unk0;
            return ONE;
        case 0xF3:
            func_800C0780(arg1);
            arg1->t[0] = D_800F02B0.vx;
            arg1->t[1] = D_800F02B0.vy;
            arg1->t[2] = D_800F02B0.vz;
            return ONE;
        case 0xF4:
            func_800C0780(arg1);
            arg1->t[0] = D_800F02A8.vx;
            arg1->t[1] = D_800F02A8.vy;
            arg1->t[2] = D_800F02A8.vz;
            return ONE;
        case 0xF5:
        case 0xF6:
        case 0xF7:
        case 0xF8:
            // Indexed this way round so that the 0xF5 goes into the base address, as in the original.
            *arg1 = (D_800F1950.unk20 - 0xF5)[arg0];
            return D_800F1A10[arg0 - 0xF4];
        case 0xF9:
            *arg1 = D_800F1A30;
            return ONE;
        }
    } else {
        index = byte >> 4;
        if (index < 0xB) {
            if (index == 9) {
                index = D_800F1A2C;
            } else if (index == 0xA) {
                index = D_800F1A24;
            }
            slot = &D_800EF2D0[index];
            *arg1 = slot->mtx;
            if ((byte & 0xF) != 0xF) {
                func_800B3960(slot, (byte & 0xF) | FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK800, &vec);
                arg1->t[0] = vec.vx;
                arg1->t[1] = vec.vy;
                arg1->t[2] = vec.vz;
            }
            return (slot->unk026 * (slot->unk09A << 1)) >> 12;
        }
        *arg1 = D_800F1950.unkA0;
        return ONE;
    }
}

MATRIX *func_800C0AE4(s16 a0, MATRIX *a1) {
    VECTOR buf;
    s32 result = func_800C07B4(a0, a1);
    if (result != 0) {
        buf.vz = result;
        buf.vy = result;
        buf.vx = result;
        ScaleMatrix(a1, &buf);
        return a1;
    }
    return NULL;
}

MATRIX *func_800C0B3C(s16 a0, MATRIX *a1) {
    VECTOR buf;
    s32 result = func_800C07B4(a0, a1);
    if (result != 0) {
        s32 quotient;
        TransposeMatrix(a1, a1);
        quotient = 0x1000000 / result;
        buf.vz = quotient;
        buf.vy = quotient;
        buf.vx = quotient;
        ScaleMatrix(a1, &buf);
        return a1;
    }
    return NULL;
}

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

s32 func_800C0CB8(BattleEffectSlot *arg0, s32 arg1) {
    s16 *table;

    table = arg0->unk060.mesh->unk00C.s;
    if (table[0] < arg1 || table[arg1] == 0) {
        return 0;
    }
    return 1;
}

/**
 * @brief Store byte to D_800F1A5C target, then look up address from table.
 *
 * Stores a0 to the byte pointed to by D_800F1A5C. Then reads a table base
 * pointer from D_800F1A54->0x64->0xC, uses a0 as an index into a u16 offset
 * table, and returns the base pointer plus that offset.
 *
 * @param a0 Index value (also stored as byte).
 * @return Resolved pointer from table lookup.
 */
u8 *func_800C0D00(s32 a0) {
    u16 *table;
    D_800F1A5C->unk0 = a0;
    table = D_800F1A54->unk060.mesh->unk00C.u;
    a0 &= 0xFF;
    return (u8 *)table + table[a0];
}

/**
 * @brief Process animation command from D_800F1A5C.
 *
 * Reads the byte at offset 3 of the pointer stored in D_800F1A5C.
 * If non-zero, calls func_800C0CB8 with D_800F1A54 and the byte.
 * If that succeeds, reads and returns the byte, clearing it.
 * Otherwise calls func_800B5604 with D_800F1A54 and returns the
 * result masked to 8 bits.
 *
 * @return Processed command byte or fallback value.
 */
s32 func_800C0D3C(void) {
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

u8 *func_800C0FD4(u8 *arg0, u16 arg1) {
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

#ifdef NON_MATCHING
s32 func_800C112C(s16 arg0) {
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

#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object12", func_800C112C);
#endif

#ifdef NON_MATCHING
void func_800C15EC(s16 arg0, s32 arg1) {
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
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object12", func_800C15EC);
#endif

#ifdef NON_MATCHING
s32 func_800C197C(s32 arg0, u8 **arg1) {
    SVECTOR vec;
    BattleEffectSlot *slot;
    func_800C0BB8_work *work;
    u8 *out;
    s32 op;
    s32 value;
    s32 first;
    s32 i;

    op = arg0 & 0xFF;
    if (op < 0x80) {
        func_800BD0B4(D_800F1A54, op);
        D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK02 | EFFECT_STRUCT_FLAG_UNK08;
        return -1;
    }
    switch (op) {
    case 0x80:
        func_800C5758(D_800F1A54, **arg1);
        *arg1 += 1;
        break;
    case 0x81:
        func_800C3518(D_800F1A54, **arg1);
        *arg1 += 1;
        break;
    case 0x82:
        D_800F1A54->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK40;
        break;
    case 0x83:
        func_8013E000(**arg1);
        *arg1 += 1;
        break;
    case 0x84:
        func_800B9114(**arg1);
        *arg1 += 1;
        break;
    case 0x85:
        D_800F1A54->flags &= ~BATTLE_SLOT_FLAG_UNK10;
        break;
    case 0x86:
        D_800F1A54->flags |= BATTLE_SLOT_FLAG_UNK10;
        break;
    case 0x90:
        value = **arg1;
        if (value < 3) {
            // Takes apart the ring of slots this one is in.
            slot = D_800F1A54;
            do {
                BattleEffectSlot *next = slot->unk08C;
                slot->unk08C = NULL;
                slot = next;
            } while (slot != D_800F1A54);
        } else if (value < 16) {
            D_800F1A54->unk08C = &D_800EF2D0[value];
        } else {
            for (i = 0; i < 4; i++) {
                if (D_800EF2D0[i + 3].unk4 == value) {
                    D_800F1A54->unk08C = &D_800EF2D0[i + 3];
                    break;
                }
            }
        }
        *arg1 += 1;
        break;
    case 0x91:
        value = func_800AD564(D_800F1A54 - D_800EF2D0, (*arg1)[0]);
        func_800B2E04((u8 *)value, (*arg1)[1], 3, 0);
        *arg1 += 2;
        break;
    case 0x92:
        value = *(*arg1)++;
        if (value < 7) {
            func_800C02D4(D_800F1A2C, 1 << value);
        } else {
            func_800C02D4(D_800F1A54 - D_800EF2D0, D_800F1A1C);
        }
        break;
    case 0x93:
        if ((*arg1)[0] < 16) {
            func_800C2AB0(&D_800EF2D0[(*arg1)[0]], (*arg1)[1]);
        } else {
            for (i = 0; i < D_800EF2D0_COUNT; i++) {
                slot = &D_800EF2D0[i];
                if ((slot->flags & BATTLE_SLOT_FLAG_UNK02) && slot->unk4 == (*arg1)[0] && slot != D_800F1A54) {
                    func_800C2AB0(slot, (*arg1)[1]);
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
    case 0x97:
        *arg1 = func_800C0FD4(*arg1, FUNC_800C0FD4_ARG1_UNK80);
        break;
    case 0x98:
        *arg1 = func_800C0FD4(*arg1, FUNC_800C0FD4_ARG1_UNK80 | 1);
        break;
    case 0x99:
        *arg1 = func_800C4228(D_800F1A54, 0, (*arg1)[0], *arg1 + 1);
        break;
    case 0x9A:
        D_800F1A5C->unk2B = **arg1;
        *arg1 += 1;
        break;
    case 0x9B:
        value = func_800C112C((*arg1)[1]);
        func_800C550C(D_800F1A54, (*arg1)[0], value);
        *arg1 += 2;
        break;
    case 0x9C:
        D_800F1A54->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK01;
        break;
    case 0x9D:
        func_800AD4A4(D_800F1A54 - D_800EF2D0);
        break;
    case 0x9E:
        func_800C40B4(D_800F1A54, &D_800EF2D0[(*arg1)[0]], (*arg1)[1]);
        *arg1 += 2;
        break;
    case 0x9F:
        work = func_800B2C58(func_800C0BB8);
        work->unkC = D_800F1A54;
        work->unk14 = 1;
        work->unk16 = 0;
        work->unk10 = *arg1;
        work->unk15 = D_800F1A5C->unk0;
        D_800F1A54->flags &= ~BATTLE_SLOT_FLAG_UNK400;
        func_800C550C(D_800F1A54, 0, 0);
        do {
            value = *(*arg1)++;
        } while (value != FUNC_800C0BB8_LIST_END);
        break;
    case 0xA0:
        value = **arg1;
        if (*D_800F1A58 != value || (D_800F1A5C->unk2C & EFFECT_STRUCT_FLAG_UNK04)) {
            func_800BD0B4(D_800F1A54, value);
            D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK02;
        }
        *arg1 += 1;
        break;
    case 0xA1:
        return -1;
    case 0xA2:
        func_800B37B4(D_800F1A54);
        *arg1 = func_800C0D00(func_800C0D3C() & 0xFF);
        break;
    case 0xA3:
        D_800F1A5C->unk2 = D_800F1A5C->unk0;
        if (D_800F1A5C->unk3 != 0 && func_800C0CB8(D_800F1A54, D_800F1A5C->unk3) != 0) {
            *arg1 = func_800C0D00(D_800F1A5C->unk3);
        } else {
            D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK40;
        }
        D_800F1A5C->unk3 = 0;
        break;
    case 0xA4:
        D_800F1A5C->unk2C |= EFFECT_STRUCT_FLAG_UNK04;
        break;
    case 0xA5:
        if (D_800EEC5C & BATTLE_STATE_UNK40000000) {
            func_800C744C(D_800F1A54, 1);
            D_800EEC5C &= ~BATTLE_STATE_UNK40000000;
        } else {
            func_800C744C(D_800F1A54, **arg1);
        }
        *arg1 += 1;
        break;
    case 0xA6:
        vec.vx = func_800C2C28(*arg1 + 1);
        vec.vy = func_800C2C28(*arg1 + 3);
        vec.vz = func_800C2C28(*arg1 + 5);
        value = func_800C2C28(*arg1 + 7);
        func_800C3568(D_800F1A54, **arg1, &vec, value);
        *arg1 += 9;
        break;
    case 0xA7:
        *arg1 = func_800C0D00(**arg1);
        break;
    case 0xA8:
        func_800C63D4(D_800F1A54, **arg1);
        *arg1 += 1;
        break;
    case 0xA9:
        func_800BC7D4(D_800F1A54);
        return -1;
    case 0xAA:
        func_800BD230();
        break;
    case 0xAB:
        // Adds up runs of opcodes below 0x80 in the bytes from D_800E3F48[1] on, a new one after each
        // 0xA0, until 0xA1. The byte before them gets the number of runs less one.
        D_800E3F52 = 0;
        D_800F1A60 = D_800F1A54;
        first = *(*arg1)++;
        out = &D_800E3F48[1];
        *out = 1;
        value = *(*arg1)++;
        while (value != 0xA1) {
            if (value < 0x80) {
                *out += func_800BD040(D_800F1A54, value);
            } else if (value == 0xA0) {
                out++;
                *out = 0;
            }
            value = *(*arg1)++;
        }
        D_800E3F48[0] = out - &D_800E3F48[1];
        func_800DDCC8(D_800E3F48);
        func_800DDD70(first);
        break;
    case 0xAC:
        value = **arg1;
        if (value == 0) {
            value = func_800C0D3C() & 0xFF;
        }
        func_800B37B4(D_800F1A54);
        D_800F1A54->unk060.mesh = D_800F1A54->unk060.unk008;
        if (D_800F1A54->unk078 != NULL) {
            D_800F1A54->unk078->mesh = D_800F1A54->unk078->unk008;
        }
        D_800F1A54->unk02 &= ~BATTLE_SLOT_UNK02_FLAG_UNK08;
        func_800C2AB0(D_800F1A54, value | 0x1000);
        *arg1 = NULL;
        return -1;
    case 0xAD:
        value = func_800C2C28(*arg1 + 1);
        func_800C3DD4(D_800F1A54, &D_800EF2D0[D_800F1A24], (*arg1)[0], value, (*arg1)[3]);
        *arg1 += 4;
        break;
    case 0xAE:
        value = func_800C2C28(*arg1 + 2);
        func_800C3E64(D_800F1A54, &D_800EF2D0[D_800F1A24], (*arg1)[0], (*arg1)[1], value, (*arg1)[4]);
        *arg1 += 5;
        break;
    case 0xAF:
        func_800C2AB0(&D_800EF2D0[D_800F1A24], **arg1);
        *arg1 += 1;
        break;
    case 0xB0:
        *arg1 = func_800C0DB0(D_800F1A54, *arg1, 0);
        break;
    case 0xB1:
        *arg1 = func_800C4228(D_800F1A54, 1, (*arg1)[0], *arg1 + 1);
        break;
    case 0xB2:
        func_800BD260();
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
    case 0xB7:
        func_800BD2AC();
        break;
    case 0xB8:
        *arg1 = func_800C0FD4(*arg1, 1);
        break;
    case 0xB9:
        D_800F1A5C->unk1 = **arg1 - 1;
        *arg1 += 1;
        return -1;
    case 0xBA:
        func_800BD06C(D_800F1A54);
        break;
    case 0xBB:
        func_800BD5FC();
        break;
    case 0xBC:
        *arg1 += 1;
        break;
    case 0xBD:
        func_800C550C(D_800F1A54, (*arg1)[0], (*arg1)[1]);
        *arg1 += 2;
        break;
    case 0xBE:
        func_800C550C(D_800F1A54, 0, 0);
        if (**arg1 != 0) {
            D_800F1A54->flags |= BATTLE_SLOT_FLAG_UNK400;
        } else {
            D_800F1A54->flags &= ~BATTLE_SLOT_FLAG_UNK400;
        }
        *arg1 += 1;
        break;
    case 0xBF:
        if (func_800BD31C() != 0 && func_800BD334() != 0) {
            slot = &D_800EF2D0[D_800F1A24];
            if (D_800F1A24 >= 3 ||
                !(slot->unk8 & (BATTLE_SLOT_UNK8_FLAG_UNK100000 | BATTLE_SLOT_UNK8_FLAG_UNK200000))) {
                func_800C2BD0(slot, **arg1);
            }
        }
        *arg1 += 1;
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object12", func_800C197C);
#endif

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

s32 func_800C2A38(func_800C2AB0_work *work) {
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
