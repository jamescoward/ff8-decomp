#include "common.h"
#include "battle.h"
#include "item.h"
#include "battle/bc_object8.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"

#define FUNC_800C2B88_ARG1_UNK1000 0x1000
#define FUNC_800C45FC_FLAG_UNK80000000 (1 << 31)
#define FUNC_800C372C_UNK8_FLAG_MASK (BATTLE_SLOT_UNK8_FLAG_UNK01 | BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK1000 | BATTLE_SLOT_UNK8_FLAG_UNK40000)
#define FUNC_800C4114_FLAG_40 0x40
#define FUNC_800C4114_FLAG_80 0x80
#define FUNC_800C3C0C_UNK14_FLAG_80 0x80
#define FUNC_800C4228_WORK_UNKC_FLAG_1 0x1
#define FUNC_800C3EFC_UNK_RET_2 2
#define D_800F1AB0_COUNT 15
#define D_800F1B74_START 0x10000
#define D_800F1B74_END (1 << 23)

extern u8 D_800F1A90[];
extern u16 *D_800F1A94;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ union {
        /** 0x08 */ u8 *ptr;
        /** 0x08 */ s32 word;
    } unk8;
} D_800F1AB0_Type;

extern MATRIX D_800F1A70;
extern D_800F1AB0_Type D_800F1AB0[];
extern s32 D_800F1B70;
extern s32 D_800F1B74;
extern s32 D_800F1B78;
extern s32 D_800F1B80;
extern s16 D_800F1AA0[];
extern u8 D_800F1A2C;
extern u16 D_800F02E8;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ u8 unk14;
    /** 0x15 */ u8 unk15;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18;
} func_800C3C0C_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
} func_800C3EFC_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x1C - 0x1A];
    /** 0x1C */ SVECTOR unk1C;
} func_800C3FE8_unkC;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ func_800C3FE8_unkC *unkC;
    /** 0x10 */ func_800C3FE8_unkC *unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
} func_800C3FE8_arg0;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ CVECTOR unk1C;
    /** 0x20 */ s16 unk20;
} func_800C3418_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_800C3418_buf;

s32 func_800C372C(s16 arg0);
// No source file owns this address yet, so the prototype stays here.
s32 func_8013EE04(void);
void func_800C3998(s16, s32);
s32 func_800C39F8(s32 arg0, u8 **arg1);
static s32 func_800C3C0C(func_800C3C0C_arg0 *arg0);
s32 func_800C3EFC(func_800C3EFC_arg0 *arg0);
s32 func_800C3104(func_800C3418_arg0 *arg0);
s32 func_800C3418(func_800C3418_arg0 *arg0);
void func_800C3014(func_800C3418_arg0 *arg0, MATRIX *arg1, func_800BB1B4_arg1 *arg2, s32 arg3);
static s32 func_800C3FE8(func_800C3FE8_arg0 *arg0);
static void func_800C443C(u8 *arg0, s32 arg1, s32 arg2);

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ u8 *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
    /** 0x20 */ u8 unk20;
} func_800C4228_work;

typedef union {
    /** 0x00 */ func_800C90D0_arg3 unk0;
    /** 0x00 */ struct {
        /** 0x00 */ u8 unk0;
        /** 0x01 */ u8 unk1;
        /** 0x02 */ u8 unk2;
        /** 0x03 */ u8 unk3;
    } byte;
} func_800C4114_unk8;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ func_800C4114_unk8 unk8;
} func_800C4114_buf;

s32 func_800C4114(func_800C4228_work *work);

typedef struct {
    /** 0x00 */ union {
        s32 word;
        s16 half[2];
    } unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_800C438C_work;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
} func_800C39F8_obj;

void func_800C2B88(BattleEffectSlot *arg0, s32 arg1) {
    EffectStruct *entity = arg0->unk074;
    arg1 &= ~FUNC_800C2B88_ARG1_UNK1000;
    if (entity->unk2C & EFFECT_STRUCT_FLAG_UNK40) {
        func_800C2AB0(arg0, arg1);
    } else {
        entity->unk3 = arg1;
    }
}

/**
 * @brief Reset @p slot when its entity's flags call for it.
 *
 * @param slot Entity whose flags are checked.
 * @return 0 if the slot was reset, -1 if its flags did not ask for one.
 */
s32 func_800C2BD0(BattleEffectSlot *slot, s32 arg1) {
    if (!(slot->unk074->unk2C & (EFFECT_STRUCT_FLAG_UNK40 | EFFECT_STRUCT_FLAG_UNK100))) {
        return -1;
    }
    
    func_800C2AB0(slot, arg1);
    return 0;
}

/**
 * @brief Read a signed byte from the given address.
 *
 * @param a0 Pointer to a byte.
 * @return The value sign-extended to s32.
 */
s32 func_800C2C10(u8 *a0) {
    return *(s8 *)a0;
}

/**
 * @brief Read an unsigned byte from the given address.
 *
 * @param a0 Pointer to a byte.
 * @return The value zero-extended to s32.
 */
s32 func_800C2C1C(u8 *a0) {
    return *a0;
}

/**
 * @brief Read a little-endian 16-bit signed value from two bytes.
 *
 * Combines ptr[0] (low byte) and ptr[1] (high byte) into a signed 16-bit value.
 *
 * @param ptr Pointer to two bytes in little-endian order.
 * @return The sign-extended 16-bit value.
 */
s32 func_800C2C28(u8 *ptr) {
    return (s16)((ptr[1] << 8) | ptr[0]);
}

/**
 * @brief Advance script pointer by 1-byte signed offset or fixed 2.
 *
 * If a0 is zero, advances a1 by 2 bytes. Otherwise reads a signed
 * byte at a1+1 and advances a1 by that amount.
 *
 * @param a0 Mode flag (0 = fixed advance, nonzero = variable).
 * @param a1 Current script pointer.
 * @return Updated script pointer.
 */
u8 *func_800C2C44(s32 a0, u8 *a1) {
    if (a0 != 0) {
        return a1 + func_800C2C10(a1 + 1);
    }
    return a1 + 2;
}

/**
 * @brief Advance script pointer by 2-byte signed offset or fixed 3.
 *
 * If a0 is zero, advances a1 by 3 bytes. Otherwise reads a signed
 * 16-bit value at a1+1 and advances a1 by that amount.
 *
 * @param a0 Mode flag (0 = fixed advance, nonzero = variable).
 * @param a1 Current script pointer.
 * @return Updated script pointer.
 */
u8 *func_800C2C80(s32 a0, u8 *a1) {
    if (a0 != 0) {
        return a1 + func_800C2C28(a1 + 1);
    }
    return a1 + 3;
}

#ifdef NON_MATCHING
u8 *func_800C2CBC(u8 *arg0, s32 (*arg1)(s32, u8 **), s32 (*arg2)(s16), void (*arg3)(s16, s32)) {
    s32 vars[16];
    s32 acc;
    s32 val;
    u8 op;

    while (1) {
        op = *arg0;
        if (op < 0xC0) {
            arg0++;
            if (arg1(op, &arg0) != 0) {
                break;
            }
            continue;
        }
        if (op < 0xE4) {
            switch (op & 3) {
            case 0:
                val = func_800C2C28(arg0 + 1);
                arg0 += 3;
                break;
            case 1:
                val = func_800C2C10(arg0 + 1);
                arg0 += 2;
                break;
            case 2:
                val = func_800C2C1C(arg0 + 1);
                arg0 += 2;
                break;
            case 3:
                val = func_800C2C1C(arg0 + 1);
                if (val >= 0x80) {
                    val = vars[0xFF - val];
                } else {
                    val = arg2(val);
                }
                arg0 += 2;
                break;
            }
            switch (op & 0xFC) {
            case 0xC0:
                acc = val;
                break;
            case 0xC4:
                acc += val;
                break;
            case 0xC8:
                acc -= val;
                break;
            case 0xCC:
                acc *= val;
                break;
            case 0xD0:
                acc /= val;
                break;
            case 0xD4:
                acc &= val;
                break;
            case 0xD8:
                acc |= val;
                break;
            case 0xDC:
                acc ^= val;
                break;
            case 0xE0:
                acc %= val;
                break;
            }
            continue;
        }
        switch (op) {
        case 0xE4:
            acc = 0;
            break;
        case 0xE5:
            val = func_800C2C1C(arg0 + 1);
            if (val >= 0x80) {
                vars[0xFF - val] = acc;
            } else {
                arg3(val, acc);
            }
            arg0 += 2;
            break;
        case 0xE6:
            arg0 = func_800C2C44(1, arg0);
            break;
        case 0xE7:
            arg0 = func_800C2C44(acc > 0, arg0);
            break;
        case 0xE8:
            arg0 = func_800C2C44(acc >= 0, arg0);
            break;
        case 0xE9:
            arg0 = func_800C2C44(acc == 0, arg0);
            break;
        case 0xEA:
            arg0 = func_800C2C44(acc != 0, arg0);
            break;
        case 0xEB:
            arg0 = func_800C2C44(acc <= 0, arg0);
            break;
        case 0xEC:
            arg0 = func_800C2C44(acc < 0, arg0);
            break;
        case 0xED:
            arg0 = func_800C2C80(1, arg0);
            break;
        case 0xEE:
            arg0 = func_800C2C80(acc > 0, arg0);
            break;
        case 0xEF:
            arg0 = func_800C2C80(acc >= 0, arg0);
            break;
        case 0xF0:
            arg0 = func_800C2C80(acc == 0, arg0);
            break;
        case 0xF1:
            arg0 = func_800C2C80(acc != 0, arg0);
            break;
        case 0xF2:
            arg0 = func_800C2C80(acc <= 0, arg0);
            break;
        case 0xF3:
            arg0 = func_800C2C80(acc < 0, arg0);
            break;
        }
    }
    return arg0;
}
#else
INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object13", func_800C2CBC);
#endif

void func_800C3014(func_800C3418_arg0 *arg0, MATRIX *arg1, func_800BB1B4_arg1 *arg2, s32 arg3) {
    func_800BD1B4(&arg0->unkC->unk060, arg1);
    SetFarColor(0, 0, 0);
    DpqColor(&arg0->unk1C, arg3, &arg2->unk1C.cv);
    arg2->unk1C.byte.unk1F = 2;
    arg2->unk18 = 320;
    // unk28 to unk2B are cleared with one word store; the cast is needed for the match.
    *(s32 *)&arg2->unk28 = 0;
    // D_800F085C is a byte cursor reused here as this pointer type.
    arg2->unk04 = (func_800BB368_out *)D_800F085C;
    arg2->unk1A = 216;
    arg2->unk14 = 0;
    arg2->unk16 = 0;
    // The order of these two stores is needed for the match.
    arg2->unk20 = 1 << arg0->unk10;
    arg2->unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(arg0->unkC->unk060.mesh, arg2, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(&arg0->unkC->unk060);
}

s32 func_800C3104(func_800C3418_arg0 *arg0) {
    func_800C3418_buf *buf = func_800B3698(sizeof(func_800C3418_buf));
    EffectSkeleton *skeleton = arg0->unkC->unk060.mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;
    EffectJoint *parent;
    MATRIX *m;
    s32 i;
    u8 count;

    switch (arg0->unk12) {
    case 0:
        arg0->unkC->unk07C &= ~(1 << arg0->unk10);
        arg0->unk13 = 0;
        arg0->unk12++;
        D_800F1A70 = joints[arg0->unk11].mtx;
        /* fallthrough */
    case 1:
        joints[arg0->unk11].mtx = D_800F1A70;
        for (i = arg0->unk11 + 1; i < skeleton->count; i++) {
            joint = &joints[i];
            RotMatrixYXZ(&joint->unk004, &buf->unk0);
            parent = &joints[joint->unk000];
            buf->unk0.t[0] = 0;
            buf->unk0.t[1] = 0;
            buf->unk0.t[2] = parent->unk002;
            CompMatrix(&parent->mtx, &buf->unk0, &joint->mtx);
        }
        CompMatrix(&D_800F02C8, &arg0->unkC->mtx, &buf->unk0);
        func_800C3014(arg0, &buf->unk0, &buf->unk20, (arg0->unk13 << 12) / 15);
        if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
            m = &D_800F1A70;
            RotMatrixX(arg0->unk20, m);
            m->t[0] += arg0->unk14.vx;
            m->t[1] += arg0->unk14.vy;
            m->t[2] += arg0->unk14.vz;
            arg0->unk14.vx -= (arg0->unk14.vx * 512) >> 12;
            arg0->unk14.vy -= (arg0->unk14.vy * 512) >> 12;
            arg0->unk14.vz -= (arg0->unk14.vz * 512) >> 12;
            arg0->unk14.vy += 100;
        }
        break;
    }
    func_800B36B8(sizeof(func_800C3418_buf));
    count = arg0->unk13 + 1;
    arg0->unk13 = count;
    return (count >= 15) << 1;
}

s32 func_800C3418(func_800C3418_arg0 *arg0) {
    func_800C3418_buf *buf = func_800B3698(sizeof(func_800C3418_buf));
    u8 count;
    s32 value;

    switch (arg0->unk12) {
    case 0:
        arg0->unkC->unk07C &= ~(1 << arg0->unk10);
        arg0->unk13 = 0;
        arg0->unk12++;
        /* fallthrough */
    case 1:
        CompMatrix(&D_800F02C8, &arg0->unkC->mtx, &buf->unk0);
        value = (arg0->unk13 << 12) / 15;
        func_800C3014(arg0, &buf->unk0, &buf->unk20, value);
        break;
    }
    func_800B36B8(sizeof(func_800C3418_buf));
    count = arg0->unk13 + 1;
    arg0->unk13 = count;
    return (count >= 15) << 1;
}

/**
 * @brief Allocate a handler via func_800B2C58 and initialize its fields.
 *
 * Allocates a handler with func_800C3418 as callback, then stores
 * a0 at offset 0xC, a1 as byte at 0x10, zero at 0x12, and 0xFF at 0x1C.
 *
 * @param a0 Value stored at handler offset 0xC.
 * @param a1 Byte stored at handler offset 0x10.
 */
void func_800C3518(BattleEffectSlot *a0, s32 a1) {
    u8 *result = func_800B2C58(func_800C3418);
    *(BattleEffectSlot **)(result + 0xC) = a0;
    result[0x10] = a1;
    result[0x12] = 0;
    *(s32 *)(result + 0x1C) = 0xFF;
}

void func_800C3568(BattleEffectSlot *arg0, u8 arg1, SVECTOR *arg2, s32 arg3) {
    func_800C3418_arg0 *task;
    u32 *parts;
    s16 *entry;
    s32 lowest;
    s32 count;
    s32 i;
    s32 triples;

    task = func_800B2C58(func_800C3104);
    if (task != NULL) {
        lowest = 80;
        task->unkC = arg0;
        task->unk10 = arg1;
        parts = arg0->unk060.mesh->parts;
        entry = (s16 *)((u8 *)parts + parts[arg1 + 1]);
        count = *entry++;
        for (i = 0; i < count; i++) {
            if (*entry < lowest) {
                lowest = *entry;
            }
            entry++;
            triples = *entry++;
            entry += triples * 3;
        }
        task->unk11 = lowest;
        task->unk12 = 0;
        task->unk14 = *arg2;
        task->unk1C = D_800E3D10;
        task->unk20 = arg3;
    }
}

/**
 * @brief Increment progress counter and compute pitch ratio.
 *
 * Increments the byte at a0[0xC], divides (a0[0xC] << 10) by
 * a0[0xD] to get a ratio, passes it through rsin,
 * and stores the result in D_800F02E8. Returns 2 if the counter
 * has reached or exceeded the limit, 0 otherwise.
 *
 * @param a0 Pointer to state struct with counter at 0xC and limit at 0xD.
 * @return 2 if a0[0xC] >= a0[0xD], else 0.
 */
s32 func_800C3694(u8 *a0) {
    s32 result;
    a0[0xC]++;
    result = rsin((a0[0xC] << 10) / a0[0xD]);
    D_800F02E8 = result;
    return (a0[0xC] >= a0[0xD]) << 1;
}

/**
 * @brief Reset sound state: clear volume, set default pitch, and disable flag.
 *
 * Clears D_800F02F4, sets D_800F02E8 to 0x1000, and clears bit 15 of D_800EF724.
 */
void func_800C3704(void) {
    D_800F02F4.hw = 0;
    D_800F02E8 = ONE;
    D_800EF724 &= ~D_800EF724_FLAG_8000;
}

s32 func_800C372C(s16 arg0) {
    s32 count;
    s32 i;
    s32 mask;

    if (arg0 < 8) {
        return D_800F0290[arg0];
    }
    if (arg0 >= 0x78) {
        return D_800F1AA0[0x7F - arg0];
    }
    switch (arg0) {
    case 0x10:
        // The original reads only the low byte of this halfword.
        return D_800F02F4.b[0];
    case 0x11:
        return func_80023D04();
    case 0x12:
        break;
    case 0x13:
        count = 0;
        for (i = 0; i < 3; i++) {
            if ((D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) && !(D_800EF2D0[i].unk8 & BATTLE_SLOT_UNK8_FLAG_UNK02)) {
                count++;
            }
        }
        return count;
    case 0x14:
        break;
    case 0x15:
        return D_800EF2D0[D_800F1A24].unk91;
    case 0x16:
        mask = D_800EF2D0[D_800F1A24].unk8;
        if (D_800EF2D0[D_800F1A24].unk4 < 0x10) {
            if (mask & FUNC_800C372C_UNK8_FLAG_MASK) {
                mask |= BATTLE_SLOT_UNK8_FLAG_UNK01;
            }
        } else {
            mask &= ~BATTLE_SLOT_UNK8_FLAG_UNK01;
        }
        return mask;
    case 0x17:
        return func_800BD2D4();
    case 0x18:
        return D_800F1A2C;
    case 0x19:
        return D_800F1A24;
    case 0x1A:
        return D_800F1A2D;
    case 0x1B:
        count = 0;
        for (i = 0; i < 3; i++) {
            if ((D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) && D_800EF2D0[i].unk8 == 0) {
                count++;
            }
        }
        return count;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        // Unsigned so the compiler emits divu.
        return func_80023D04() % (u32)(arg0 - 0x1A);
    case 0x23:
        return func_8013EE04();
    }
    // Falling out here leaves v0 as the jump table target, which the match needs.
}

/**
 * @brief Store a value to one of several sound parameter tables.
 *
 * If a0 < 8, stores a1 to D_800F0290[a0] (low channel table).
 * If a0 >= 120, stores a1 to D_800F1AA0[127-a0] (high channel table).
 * If a0 == 16, stores a1 to D_800F02F4.
 * Otherwise does nothing.
 *
 * @param a0 Channel/register index (sign-extended to s16).
 * @param a1 Value to store.
 */
void func_800C3998(s16 a0, s32 a1) {
    if (a0 >= 0x78) {
        *(s16 *)((0x7F - a0) * 2 + (s32)D_800F1AA0) = a1;
    } else if (a0 < 8) {
        *(s16 *)(a0 * 2 + (s32)D_800F0290) = a1;
    } else if (a0 == 0x10) {
        D_800F02F4.hw = a1;
    }
}

s32 func_800C39F8(s32 arg0, u8 **arg1) {
    func_800C39F8_obj *temp;

    switch (arg0 & 0xFF) {
    case 0:
        func_800B789C(D_800F1A94, *(*arg1));
        (*arg1)++;
        return 0;
    case 1:
        return -1;
    case 2:
        *arg1 = NULL;
        return -1;
    case 3:
        func_800B67D4();
        D_800EF724 &= ~D_800EF724_FLAG_8000;
        return 0;
    case 4:
        temp = func_800B2C58(func_800C3694);
        temp->unkC = 0;
        temp->unkD = *(*arg1);
        (*arg1)++;
        return 0;
    case 5:
        func_800B789C(D_800F1A94, func_800C372C(*(*arg1)));
        (*arg1)++;
        return 0;
    case 6:
        D_800EF724 |= D_800EF724_FLAG_8000;
        break;
    case 7:
        D_800EF724 &= ~D_800EF724_FLAG_8000;
        break;
    case 8:
        D_800F02F4.hw = 0;
        D_800F02E8 = ONE;
        break;
    case 9:
        (*arg1)++;
        break;
    default:
        D_800F02F4.hw = 0;
        D_800F02E8 = ONE;
        *arg1 = NULL;
        return -1;
    }
    return 0;
}

/**
 * @brief Process D_800F1A90 if non-null, updating it with callback results.
 *
 * If the pointer stored in D_800F1A90 is non-null, calls func_800C2CBC
 * with it and three callback function pointers, storing the result back.
 */
void func_800C3B6C(void) {
    u8 *ptr = *(u8 **)D_800F1A90;
    if (ptr != NULL) {
        *(u8 **)D_800F1A90 = func_800C2CBC(ptr, func_800C39F8, func_800C372C, func_800C3998);
    }
}

/**
 * @brief Compute two pointers from halfword offsets and store to globals.
 *
 * Reads halfwords at a0+2 and a0+4, adds each to a0, and stores
 * the results to D_800F1A90 and D_800F1A94 respectively.
 *
 * @param base Base pointer.
 */
void func_800C3BBC(u8 *base) {
    *(u8 **)D_800F1A90 = base + *(u16 *)(base + 2);
    D_800F1A94 = (u16 *)(base + *(u16 *)(base + 4));
}

/**
 * @brief Wrapper for func_800C3BBC.
 *
 * Passes through @p base to func_800C3BBC.
 *
 * @param base Base pointer passed through.
 */
void func_800C3BE0(u8 *base) {
    func_800C3BBC(base);
}

/**
 * @brief Clear D_800F1A90 to zero.
 */
void func_800C3C00(void) {
    *(s32 *)D_800F1A90 = 0;
}

static s32 func_800C3C0C(func_800C3C0C_arg0 *arg0) {
    SVECTOR *buf;
    u8 id;

    buf = func_800B3698(0x10);
    if (arg0->unk14 == 0xFF) {
        buf[0].vx = arg0->unk10->pos.vx;
        buf[0].vy = arg0->unk10->pos.vy;
        buf[0].vz = arg0->unk10->pos.vz;
    } else {
        func_800B3960(arg0->unkC, arg0->unk14 & 0x7F, arg0->unk16, &buf[0]);
        if (arg0->unk15 != 0xFF) {
            func_800B3960(arg0->unkC, arg0->unk15, arg0->unk16, &buf[1]);
            buf[0].vx = (buf[0].vx + buf[1].vx) / 2;
            buf[0].vy = (buf[0].vy + buf[1].vy) / 2;
            buf[0].vz = (buf[0].vz + buf[1].vz) / 2;
        }
    }
    id = 0xF1;
    if (arg0->unk14 & FUNC_800C3C0C_UNK14_FLAG_80) {
        id = 0xF2;
    }
    func_800B3960(arg0->unk10, id, 0x800, &buf[1]);
    arg0->unk10->mtx.t[0] -= buf[1].vx - buf[0].vx;
    arg0->unk10->mtx.t[1] -= buf[1].vy - buf[0].vy;
    arg0->unk10->mtx.t[2] -= buf[1].vz - buf[0].vz;
    func_800B36B8(0x10);
    if (--arg0->unk18 == 0) {
        arg0->unk10->unk02 &= ~BATTLE_SLOT_UNK02_FLAG_UNK20;
        return 2;
    }
    return 0;
}

/**
 * @brief Allocate handler for func_800C3C0C and store five parameters.
 *
 * Registers func_800C3C0C as callback via func_800B2C58. If allocation
 * succeeds, stores a0-a4 to the handler struct and sets bit 5 in the
 * halfword at a1+2.
 *
 * @param a0 Word stored at handler offset 0xC.
 * @param a1 Word stored at handler offset 0x10; bit 5 set in halfword at a1+2.
 * @param a2 Byte stored at handler offset 0x14.
 * @param a3 Halfword stored at handler offset 0x16.
 * @param a4 Word stored at handler offset 0x18.
 */
void func_800C3DD4(BattleEffectSlot *a0, BattleEffectSlot *a1, s32 a2, s32 a3, s32 a4) {
    u8 *result = func_800B2C58(func_800C3C0C);
    if (result != 0) {
        *(BattleEffectSlot **)(result + 0xC) = a0;
        *(BattleEffectSlot **)(result + 0x10) = a1;
        *(u8 *)(result + 0x14) = a2;
        *(u8 *)(result + 0x15) = 0xFF;
        *(u16 *)(result + 0x16) = a3;
        *(s32 *)(result + 0x18) = a4;
        a1->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK20;
    }
}

/**
 * @brief Allocate handler for func_800C3C0C and store six parameters.
 *
 * Similar to func_800C3DD4 but stores a3 at +0x15 instead of 0xFF,
 * and has a 6th argument stored at +0x18 via a4, with a 5th halfword via a4.
 *
 * @param a0 Word stored at handler offset 0xC.
 * @param a1 Word stored at handler offset 0x10; bit 5 set in halfword at a1+2.
 * @param a2 Byte stored at handler offset 0x14.
 * @param a3 Byte stored at handler offset 0x15.
 * @param a4 Halfword stored at handler offset 0x16.
 * @param a5 Word stored at handler offset 0x18.
 */
void func_800C3E64(BattleEffectSlot *a0, BattleEffectSlot *a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    u8 *result = func_800B2C58(func_800C3C0C);
    if (result != 0) {
        *(BattleEffectSlot **)(result + 0xC) = a0;
        *(BattleEffectSlot **)(result + 0x10) = a1;
        *(u8 *)(result + 0x14) = a2;
        *(u8 *)(result + 0x15) = a3;
        *(u16 *)(result + 0x16) = a4;
        *(s32 *)(result + 0x18) = a5;
        a1->unk02 |= BATTLE_SLOT_UNK02_FLAG_UNK20;
    }
}

s32 func_800C3EFC(func_800C3EFC_arg0 *arg0) {
    // Writing D_800F02C0.unk2 directly doesn't match; the original loads the address once.
    func_800B7C48_vec *dst = &D_800F02C0;
    s16 count;
    s16 value;

    value = arg0->unkC + (((arg0->unkE - arg0->unkC) * ((arg0->unk12 << 12) / arg0->unk10)) >> 12);
    dst->unk2 = value;
    if (arg0->unk12 & 1) {
        dst->unk2 = -value;
    }
    count = arg0->unk12 + 1;
    arg0->unk12 = count;
    if (count >= arg0->unk10) {
        return FUNC_800C3EFC_UNK_RET_2;
    }
    return 0;
}

/**
 * @brief Allocate a handler for func_800C3EFC and store three halfword params.
 *
 * Calls func_800B2C58 with func_800C3EFC as callback. If allocation
 * succeeds, stores a0/a1/a2 as halfwords at offsets 0xC/0xE/0x10
 * and zeros offset 0x12.
 *
 * @param a0 First halfword value.
 * @param a1 Second halfword value.
 * @param a2 Third halfword value.
 */
void func_800C3F88(s32 a0, s32 a1, s32 a2) {
    u8 *result = func_800B2C58(func_800C3EFC);
    if (result != 0) {
        *(u16 *)(result + 0xC) = a0;
        *(u16 *)(result + 0xE) = a1;
        *(u16 *)(result + 0x10) = a2;
        *(u16 *)(result + 0x12) = 0;
    }
}

static s32 func_800C3FE8(func_800C3FE8_arg0 *arg0) {
    s16 count;
    s32 frac;

    count = arg0->unk16 + 1;
    frac = (count << 12) / arg0->unk14;
    arg0->unk16 = count;
    arg0->unkC->unk1C.vx = arg0->unkC->unk14 + (((arg0->unk10->unk1C.vx - arg0->unkC->unk14) * frac) >> 12);
    arg0->unkC->unk1C.vz = arg0->unkC->unk18 + (((arg0->unk10->unk1C.vz - arg0->unkC->unk18) * frac) >> 12);
    if (arg0->unk16 < arg0->unk14) {
        return 0;
    }
    arg0->unkC->unk14 = arg0->unkC->unk1C.vx;
    arg0->unkC->unk18 = arg0->unkC->unk1C.vz;
    return 2;
}

/**
 * @brief Allocate a handler for func_800C3FE8 and store two words + halfword.
 *
 * Calls func_800B2C58 with func_800C3FE8 as callback. If allocation
 * succeeds, stores a0/a1 as words at offsets 0xC/0x10, a2 as halfword
 * at 0x14, and zeros offset 0x16.
 *
 * @param a0 First word value.
 * @param a1 Second word value.
 * @param a2 Halfword value.
 */
void func_800C40B4(BattleEffectSlot *a0, BattleEffectSlot *a1, s32 a2) {
    u8 *result = func_800B2C58(func_800C3FE8);
    if (result != 0) {
        *(BattleEffectSlot **)(result + 0xC) = a0;
        *(BattleEffectSlot **)(result + 0x10) = a1;
        *(u16 *)(result + 0x14) = a2;
        *(u16 *)(result + 0x16) = 0;
    }
}

s32 func_800C4114(func_800C4228_work *work) {
    func_800C4114_buf *buf;
    u8 cmd;
    s32 kind;
    s32 r;
    u8 *p;

    work->unk14++;
    cmd = *work->unk18;
    if (work->unk14 == (cmd & 0x3F)) {
        buf = func_800B3698(sizeof(func_800C4114_buf));
        if (!(cmd & FUNC_800C4114_FLAG_40)) {
            buf->unk8.byte.unk0 = 3;
            buf->unk8.byte.unk1 = 0;
            buf->unk8.byte.unk2 = work->unk20;
            buf->unk8.byte.unk3 = 0;
            func_800C90D0(work->unk1C, work->unk10, -0x8000, &buf->unk8.unk0);
        }
        if (!(cmd & FUNC_800C4114_FLAG_80)) {
            func_800B3960(work->unk1C, work->unk10, 0, &buf->unk0);
            buf->unk0.vy = 0;
            r = func_800C438C(&buf->unk0);
            kind = 3;
            if (work->unkC & FUNC_800C4228_WORK_UNKC_FLAG_1) {
                kind = 2;
            }
            func_800C4900(kind, 0, r);
        }
        func_800B36B8(sizeof(func_800C4114_buf));
        p = work->unk18;
        work->unk18 = p + 1;
        if (p[1] == 0xFF) {
            return 2;
        }
    }
    return 0;
}

u8 *func_800C4228(BattleEffectSlot *arg0, s32 arg1, s32 arg2, u8 *arg3) {
    func_800C4228_work *work = func_800B2C58(func_800C4114);

    if (work != NULL) {
        work->unk1C = arg0;
        work->unkC = arg1;
        work->unk10 = arg2;
        work->unk18 = arg3;
        work->unk14 = 0;
        work->unk20 = (func_80023D04() & 7) + 9;
    }

    while (*arg3++ != 0xFF) {
    }

    return arg3;
}

/**
 * @brief Initialize three battle state globals.
 *
 * Sets D_800F1B70 to 0, D_800F1B74 to 0x10000, and D_800F1B80 to 0.
 */
void func_800C42DC(void) {
    D_800F1B70 = 0;
    D_800F1B74 = D_800F1B74_START;
    D_800F1B80 = 0;
}

/**
 * @brief Return the word value at D_800F1B80.
 *
 * @return Current value of D_800F1B80.
 */
s32 func_800C42FC(void) {
    return D_800F1B80;
}

/**
 * @brief Check callback completion and set done flag.
 *
 * Calls sndGetEngineState with the entity. If it returns non-zero (still busy),
 * returns 0. Otherwise, sets the byte at entity->0x14 to 1 and returns 2.
 *
 * @param a0 Entity pointer.
 * @return 0 if busy, 2 if done.
 */
s32 func_800C430C(s32 a0) {
    if (sndGetEngineState(a0) != 0) {
        return 0;
    }
    *(u8 *)(*(s32 *)(a0 + 0x14)) = 1;
    return 2;
}

/**
 * @brief Initialize sound request and register completion callback.
 *
 * Clears the byte at a1, calls sndSetPlaybackAddr to start sound with a1=0,
 * then allocates a handler via func_800B2C58 with func_800C430C as callback,
 * storing a1 pointer at handler offset 0x14.
 *
 * @param a0 Sound request parameter.
 * @param a1 Pointer to completion flag byte.
 */
void func_800C434C(u32 *a0, u8 *a1) {
    u8 *result;
    *a1 = 0;
    sndSetPlaybackAddr((s32)a0, 0); // sndSetPlaybackAddr takes the address as an integer
    result = func_800B2C58(func_800C430C);
    *(u8 **)(result + 0x14) = a1;
}

s32 func_800C438C(SVECTOR *v) {
    func_800C438C_work *work = func_800B3698(sizeof(func_800C438C_work));
    s32 x;

    func_800B6A9C();
    RotTransPers(v, &work->unk0.word, &work->unk4, &work->unk8);
    x = (work->unk0.half[0] - 160) * 96 / 320 + 128;
    if (x < 80) {
        x = 80;
    } else if (x >= 176) {
        x = 175;
    }
    func_800B36B8(sizeof(func_800C438C_work));
    return x;
}

static void func_800C443C(u8 *arg0, s32 arg1, s32 arg2) {
    D_800F1AB0_Type *entry;
    s32 count;
    s32 val;

    if ((D_800F1B78 & arg1) != 0) {
        return;
    }
    count = D_800F1B70;
    if (count >= D_800F1AB0_COUNT) {
        return;
    }
    D_800F1B70 = count + 1;
    entry = &D_800F1AB0[count];
    entry->unk0 = 0;
    val = D_800F1B74;
    entry->unk4 = arg1 | val;
    D_800F1B80 |= entry->unk4;
    D_800F1B78 |= entry->unk4;
    D_800F1B74 = (val == D_800F1B74_END) ? D_800F1B74_START : val * 2;
    entry->unk1 = arg2;
    entry->unk8.ptr = arg0;
}

/**
 * @brief Enqueue a type-1 command to the command table.
 *
 * If the command count (D_800F1B70) is under 15, increments it and
 * writes a 12-byte entry at D_800F1AB0 + count * 12 with type=1,
 * the three byte parameters, and the word parameter.
 *
 * @param a0 Word parameter stored at entry offset 8.
 * @param a1 Byte parameter stored at entry offset 1.
 * @param a2 Byte parameter stored at entry offset 2.
 * @param a3 Byte parameter stored at entry offset 3.
 */
void func_800C44E4(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 count = D_800F1B70;
    if (count < 15) {
        D_800F1AB0_Type *entry;
        D_800F1B70 = count + 1;
        entry = &D_800F1AB0[count];
        entry->unk0 = 1;
        entry->unk1 = a1;
        entry->unk2 = a2;
        entry->unk3 = a3;
        entry->unk8.word = a0;
    }
}

/**
 * @brief Enqueue a type-2 command to the command table.
 *
 * If the command count (D_800F1B70) is under 15, increments it and
 * writes a 12-byte entry at D_800F1AB0 + count * 12 with type=2
 * and the three byte parameters.
 *
 * @param a0 Byte parameter stored at entry offset 1.
 * @param a1 Byte parameter stored at entry offset 2.
 * @param a2 Byte parameter stored at entry offset 3.
 */
void func_800C4538(s32 a0, s32 a1, s32 a2) {
    s32 count = D_800F1B70;
    if (count < 15) {
        D_800F1AB0_Type *entry;
        D_800F1B70 = count + 1;
        entry = &D_800F1AB0[count];
        entry->unk0 = 2;
        entry->unk1 = a0;
        entry->unk2 = a1;
        entry->unk3 = a2;
    }
}

/**
 * @brief Enqueue a type-3 command to the command table and update bitmasks.
 *
 * If the command count (D_800F1B70) is under 15, increments it and
 * writes a 12-byte entry with type=3. Also ORs the arg1 bitmask into
 * both D_800F1B80 and D_800F1B78.
 *
 * @param arg0 Byte parameter stored at entry offset 3.
 * @param arg1 Bitmask stored at entry offset 4 and OR'd into globals.
 * @param arg2 Byte parameter stored at entry offset 1.
 */
void func_800C4588(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    D_800F1AB0_Type *temp_v1;

    temp_a1 = D_800F1B70;
    if (temp_a1 < 0xF) {
        D_800F1B70 = temp_a1 + 1;
        temp_v1 = &D_800F1AB0[temp_a1];
        temp_v1->unk3 = arg0;
        temp_v1->unk0 = 3;
        temp_v1->unk1 = arg2;
        temp_v1->unk4 = arg1;
        D_800F1B80 |= arg1;
        D_800F1B78 |= arg1;
    }
}

void func_800C45FC(void) {
    s32 i;
    s32 mask;
    s32 pending;
    D_800F1AB0_Type *entry = D_800F1AB0;

    for (i = 0; i < D_800F1B70; i++) {
        switch (entry->unk0) {
        case 0:
            sndPlayBankSfx(entry->unk8.word, entry->unk4, entry->unk1, 0x7F);
            break;
        case 1:
            sndCmdE4(entry->unk3);
            sndCmdE0(entry->unk8.word, entry->unk1, entry->unk2);
            break;
        case 2:
            sndCmdE4(entry->unk3);
            sndCmdED(entry->unk1, entry->unk2);
            break;
        case 3:
            sndPlaySfx(entry->unk3, entry->unk4, entry->unk1, 0x7F);
            break;
        }
        entry++;
    }

    D_800F1B70 = 0;
    mask = sndGatherKeyOnMask();
    pending = D_800F1B78;
    D_800F1B78 = 0;
    D_800F1B80 = (D_800F1B80 & FUNC_800C45FC_FLAG_UNK80000000) | pending | (mask & 0xFFFFFF);
}

/**
 * @brief Wrapper for func_800C443C.
 */
void func_800C4764(u8 *sequence, s32 arg1, s32 arg2) {
    func_800C443C(sequence, arg1, arg2);
}

void func_800C4784(u8 *sequence, s32 arg1, SVECTOR *arg2) {
    s32 result = func_800C438C(arg2);
    func_800C443C(sequence, arg1, result);
}

/**
 * @brief Wrapper for func_800C44E4.
 */
void func_800C47CC(s32 a0, s32 a1, s32 a2, s32 a3) {
    func_800C44E4(a0, a1, a2, a3);
}

/**
 * @brief Process animation: call func_800C438C then func_800C44E4.
 *
 * @param a0 Entity pointer (passed as 1st arg to func_800C44E4).
 * @param a1 Parameter (passed to func_800C438C).
 * @param a2 Parameter (passed as 3rd arg to func_800C44E4).
 * @param a3 Parameter (passed as 4th arg to func_800C44E4).
 */
void func_800C47EC(s32 a0, SVECTOR *a1, s32 a2, s32 a3) {
    s32 result = func_800C438C(a1);
    func_800C44E4(a0, result, a2, a3);
}

/**
 * @brief Look up a table entry and compute a pointer offset.
 *
 * Loads a table pointer from a0->0x84->0x28, reads a halfword at
 * table[a1*2 + 2], and returns table + offset.
 *
 * @param a0 Pointer to structure with nested table.
 * @param a1 Table index.
 * @return Pointer to the entry.
 */
u8 *func_800C4844(BattleEffectSlot *a0, s32 a1) {
    u8 *base = a0->unk084;
    u8 *table = *(u8 **)(base + 0x28);
    u16 offset = *(u16 *)(table + a1 * 2 + 2);
    return table + offset;
}

/**
 * @brief Look up table entry and process it.
 *
 * Calls func_800C4844 to get a table entry pointer from a0/a1,
 * then passes it to func_800C443C along with a2 and a3.
 *
 * @param a0 Entity pointer with nested table.
 * @param a1 Table index.
 * @param a2 Processing parameter.
 * @param a3 Processing parameter.
 */
void func_800C4864(BattleEffectSlot *a0, s32 a1, s32 a2, s32 a3) {
    u8 *entry = func_800C4844(a0, a1);
    func_800C443C(entry, a2, a3);
}

/**
 * @brief Process animation: call func_800C438C then func_800C4864.
 *
 * @param a0 Entity pointer (passed as 1st arg to func_800C4864).
 * @param a1 Table index (passed as 2nd arg to func_800C4864).
 * @param a2 Parameter (passed as 3rd arg to func_800C4864).
 * @param a3 Animation ID (passed to func_800C438C, result becomes 4th arg).
 */
void func_800C48A8(BattleEffectSlot *a0, s32 a1, s32 a2, SVECTOR *a3) {
    s32 result = func_800C438C(a3);
    func_800C4864(a0, a1, a2, result);
}

/**
 * @brief Wrapper for func_800C4588.
 */
void func_800C4900(s32 a0, s32 a1, s32 a2) {
    func_800C4588(a0, a1, a2);
}

/**
 * @brief Process animation: call func_800C438C then func_800C4588.
 *
 * @param a0 Entity pointer (passed as 1st arg to func_800C4588).
 * @param a1 Parameter (passed as 2nd arg to func_800C4588).
 * @param a2 Parameter (passed to func_800C438C, result becomes 3rd arg).
 */
void func_800C4920(s32 a0, s32 a1, SVECTOR *a2) {
    s32 result = func_800C438C(a2);
    func_800C4588(a0, a1, result);
}

/**
 * @brief Check callback completion and set done flag (duplicate).
 *
 * Same logic as func_800C430C: calls sndGetEngineState, returns 0 if busy,
 * otherwise sets the byte at entity->0x14 to 1 and returns 2.
 *
 * @param a0 Entity pointer.
 * @return 0 if busy, 2 if done.
 */
s32 func_800C4968(s32 a0) {
    if (sndGetEngineState(a0) != 0) {
        return 0;
    }
    *(u8 *)(*(s32 *)(a0 + 0x14)) = 1;
    return 2;
}

/**
 * @brief Start sound effect and register completion callback.
 *
 * Calls sndCmdE2 to set up the request, sndUploadSampleBank to start
 * the sound with D_800F1B7C as volume, then allocates a handler via
 * func_800B2C58 with func_800C4968 as callback, storing the completion
 * flag pointer.
 *
 * @param a0 Sound request parameter.
 * @param a1 Pointer to completion flag byte.
 */
void func_800C49A8(u8 *a0, u8 *a1) {
    u8 *result;
    sndCmdE2(a0);
    sndUploadSampleBank(a0, D_800F1B7C);
    result = func_800B2C58(func_800C4968);
    *(u8 **)(result + 0x14) = a1;
    *a1 = 0;
}

/**
 * @brief Wrapper for func_800C4538.
 */
void func_800C4A00(s32 a0, s32 a1, s32 a2) {
    func_800C4538(a0, a1, a2);
}

/**
 * @brief Process animation: call func_800C438C then func_800C4538.
 *
 * @param a0 Parameter (passed to func_800C438C, result becomes 1st arg).
 * @param a1 Entity pointer (passed as 2nd arg to func_800C4538).
 * @param a2 Parameter (passed as 3rd arg to func_800C4538).
 */
void func_800C4A20(SVECTOR *a0, s32 a1, s32 a2) {
    s32 result = func_800C438C(a0);
    func_800C4538(result, a1, a2);
}
