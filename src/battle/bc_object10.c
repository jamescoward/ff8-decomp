#include "common.h"
#include "battle.h"
#include "cpu.h"
#include "effect.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"

typedef struct {
    /** 0x000 */ s8 unk0;
    /** 0x001 */ u8 pad1[0x5];
    /** 0x006 */ s16 unk6;
    /** 0x008 */ u8 pad8[0x4];
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ s16 *unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ SVECTOR unk1C;
    /** 0x024 */ u8 pad24[0x500];
} func_800B7C48_entry;

typedef struct D_800E3DA8_entry {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 unk11;
} D_800E3DA8_entry;

extern D_800E3DA8_entry *D_800E3DA8;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_800B9078_arg0;

#define FUNC_800B9078_DONE 2

static s32 func_800B9078(func_800B9078_arg0 *arg0);

#define D_800EF828_COUNT 2
#define D_800F0290_CLEAR_COUNT 8
#define D_800EF728_COUNT 256
#define D_800EF728_FILL 0xC210
#define D_800EEC5C_FLAG_20 0x20
#define FUNC_800B51F8_UNK10001 10001
#define FUNC_800B6AF4_ARG3_UNKFB 0xFB
#define FUNC_800B6334_UNK0_FLAG_4 0x4
#define FUNC_800B6334_UNK0_FLAG_800 0x800
#define FUNC_800B6334_UNK0_FLAG_1000 0x1000
#define FUNC_800B6334_UNK0_FLAG_2000 0x2000
#define FUNC_800B6334_UNK0_FLAG_4000 0x4000
#define FUNC_800B6334_UNK2_FLAG_8 0x8
#define FUNC_800B6334_UNK8_FLAG_4 0x4
#define FUNC_800B6334_UNK8_FLAG_10 0x10
#define FUNC_800B6334_UNK8_FLAG_20 0x20
#define FUNC_800B6334_UNK8_FLAG_40 0x40
#define FUNC_800B6334_UNK8_FLAG_80 0x80
#define FUNC_800B6334_UNK8_FLAG_100 0x100
#define FUNC_800B6334_UNK8_FLAG_200 0x200
#define FUNC_800B6334_UNK8_FLAG_400 0x400
#define FUNC_800B6334_UNK8_FLAG_800 0x800
#define FUNC_800B6334_UNK8_FLAG_1000 0x1000
#define FUNC_800B6334_UNK8_FLAG_2000 0x2000
#define FUNC_800B6334_UNK8_FLAG_20000 0x20000
#define FUNC_800B6334_UNK8_FLAG_40000 0x40000
#define FUNC_800B6334_UNK8_FLAG_80000 0x80000
#define FUNC_800B6334_UNK8_FLAG_100000 0x100000
#define FUNC_800B6334_UNK8_FLAG_2000000 0x2000000
#define D_800EEC5C_FLAG_400 0x400
#define D_800F02F4_FLAG_2000 0x2000

extern func_800B2A84_List *D_800EF72C;
extern u16 *D_800EF728;
extern RECT D_800E3D68;
extern u8 D_800E3D2C[];
extern u8 D_800E3D3C[];
extern u8 D_800F05C8[];
extern s16 D_800F0290[];
extern u8 D_800F02F8[];
extern u8 D_800F0308[];
extern u8 D_800F0408[];
extern s16 D_800F02EA;
extern s16 D_800F02B8;
extern s16 D_800FA500;
extern SVECTOR D_800F02B0;
extern SVECTOR D_800F02A8;
extern SVECTOR D_800E3D80;
extern SVECTOR D_800E3D88;
extern u8 D_800F0578[];
extern u8 *D_800F082C;
extern func_800B2A84_List D_800F0830;
extern u8 D_800F0840[];
extern u8 D_800F1668[];
extern u16 D_800F0854;
extern u16 D_800F0856;
extern u8 D_800F0858;
extern u8 *D_800F0860;
extern u8 D_80170000[];
extern u8 D_801E8000[];
extern func_800B2A84_List D_800F0278;
extern u8 D_800EF7F8[];
extern func_800B7C48_entry D_800EF828[D_800EF828_COUNT];
extern func_800B7C48_entry *D_800F0288;
extern s32 D_800F02F0;
extern s16 D_800F02E8;
extern s8 D_800F02EC;
extern u16 D_800F02F4;
extern s16 D_800F1A1C;
extern s8 D_800F1A2C;

void func_800B8314(void);
void func_800B7D58(s16 *arg0, s16 *arg1, float *arg2, s32 arg3);
s32 func_800B7FD4(s16 arg0, s16 *arg1, s16 *arg2, float *arg3, s32 arg4);
void func_800BABC0(u8 *arg0, u32 arg1);
s32 func_800B8B60(s32 a0, s32 *a1);
void *func_8013E000(s32);
void func_800B5748(BattleEffectSlot *arg0, s32 arg1);
static void func_800B59CC(BattleEffectSlot *arg0, s32 arg1);
static void func_800B6858(s32 arg0);
static func_800B7C48_vec *func_800B8248(s16 arg0, s16 *arg1, s16 *arg2, s16 *arg3, s16 *arg4, s32 arg5,
                                         float *arg6, float *arg7, float *arg8, func_800B7C48_vec *arg9);

// Private typedefs/structs
typedef struct func_800B5B48_arg0 {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ s32 unk10;
} func_800B5B48_arg0;

static s32 func_800B5B48(func_800B5B48_arg0 *arg0);

typedef struct func_800B49D8_arg0 {
    /** 0x00 */ u8 pad0[0x10];
    /** 0x10 */ struct func_800B49D8_entry *unk10;
} func_800B49D8_arg0;

typedef struct func_800B49D8_entry {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ void (*unk4)(s16);
    /** 0x08 */ s16 unk8;
} func_800B49D8_entry;

typedef struct func_800B6334_arg0 {
    /** 0x00 */ union {
        u16 half;
        u32 word;
        struct {
            /** 0x00 */ u16 half;
            /** 0x02 */ u16 unk2;
        } halves;
    } unk0;
    /** 0x04 */ u8 pad4[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x16];
    /** 0x22 */ s16 unk22;
    /** 0x24 */ u8 pad24[4];
    /** 0x28 */ union {
        u32 word;
        CVECTOR cv;
    } unk28;
    /** 0x2C */ u8 pad2C[0x48];
    /** 0x74 */ EffectStruct *unk74;
    /** 0x78 */ u8 pad78[0x10];
    /** 0x88 */ u8 *unk88;
} func_800B6334_arg0;

void func_800B5CB8(func_800B6334_arg0 *arg0);
void func_800B5EC8(func_800B6334_arg0 *arg0);
void func_800B6100(func_800B6334_arg0 *arg0);
static void func_800B6270(func_800B6334_arg0 *arg0);

typedef struct func_800B872C_arg0 {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} func_800B872C_arg0;

typedef struct func_800B8A98_Node {
    /** 0x00 */ struct func_800B8A98_Node *unk0;
    /** 0x04 */ s32 unk4;
} func_800B8A98_Node;

typedef struct func_800B88A0_arg0 {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ func_800B8A98_Node unk8[1];
} func_800B88A0_arg0;

typedef struct func_800B8754_entry {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 pad2[0xA];
} func_800B8754_entry;

typedef struct func_800B8798_arg0 {
    /** 0x00 */ func_800B88A0_arg0 *unk0;
    /** 0x04 */ func_800B8A98_Node *unk4;
    /** 0x08 */ func_800B8754_entry *unk8;
    /** 0x0C */ s16 unkC;
} func_800B8798_arg0;

typedef struct func_800B8810_arg0 {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ func_800B8A98_Node *unk4;
} func_800B8810_arg0;

typedef struct func_800B789C_node {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ func_800B7C48_entry *unkC;
} func_800B789C_node;

typedef struct func_800B6954_work {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ MATRIX unk18;
} func_800B6954_work;

typedef struct func_800B6AF4_work {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
} func_800B6AF4_work;

typedef struct func_800B6C98_work {
    /** 0x00 */ union {
        SVECTOR sv;
        u16 half[4];
    } unk0;
    /** 0x08 */ union {
        SVECTOR sv;
        u16 half[4];
    } unk8;
} func_800B6C98_work;

s32 func_800B724C(func_800B789C_node *arg0);

func_800B8A98_Node *func_800B88A0(func_800B88A0_arg0 *arg0);
func_800B8A98_Node *func_800B890C(func_800B88A0_arg0 *arg0);
s32 func_800B8944(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2);
s32 func_800B89F4(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2, s32 arg3);

static func_800B8754_entry *func_800B8754(func_800B8798_arg0 *arg0);
static void func_800B8B98(s32 arg0, func_800B8A98_Node **arg1);

typedef struct D_800F05F0_Entry {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ union {
        struct {
            /** 0x0C */ u8 *unkC;
            /** 0x10 */ u8 *unk10;
            /** 0x14 */ u8 *unk14;
            /** 0x18 */ u8 *unk18;
        } ptr;
        /** 0x0C */ EffectMesh mesh;
    } unkC;
    /** 0x1C */ u8 *unk1C[2];
    /** 0x24 */ u8 unk24;
    /** 0x25 */ u8 pad25[0x3];
    /** 0x28 */ u8 *unk28;
    /** 0x2C */ u8 *unk2C;
    /** 0x30 */ u8 *unk30;
} D_800F05F0_Entry;

#define D_800F05F0_COUNT 11

extern D_800F05F0_Entry D_800F05F0[D_800F05F0_COUNT];

typedef struct func_800B96EC_arg1 {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 pad2[2];
    /** 0x4 */ u8 **unk4;
} func_800B96EC_arg1;

static D_800F05F0_Entry *func_800B96EC(D_800F05F0_Entry *arg0, func_800B96EC_arg1 *arg1);
static void func_800B6AF4(u16 *arg0, u16 *arg1, u16 *arg2, u8 arg3, u16 *arg4, u16 *arg5, u16 *arg6);
static void func_800B6C98(u16 *arg0, u8 arg1, u8 arg2, s32 arg3, SVECTOR *arg4);

typedef struct func_800B6764_arg0 {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[4];
    /** 0x08 */ s16 unk8;
} func_800B6764_arg0;

typedef struct func_800B6764_handler {
    /** 0x00 */ u8 pad0[0xD];
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ func_800B6764_arg0 *unk10;
} func_800B6764_handler;

s32 func_800B6584(func_800B6764_handler *arg0);
s32 func_800B66E0(func_800B6764_handler *arg0);
void *func_800B853C(void *task);

typedef struct func_800BAAC8_entry {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ BattleEntity *unk10;
} func_800BAAC8_entry;

s32 func_800B9BF8(func_800BAAC8_entry *arg0);
s32 func_800B9F34(func_800BAAC8_entry *arg0);
s32 func_800B97D8(func_800BAAC8_entry *arg0);
s32 func_800BA2D0(func_800BAAC8_entry *arg0);
s32 func_800BA640(func_800BAAC8_entry *arg0);
s32 func_800BA874(func_800BAAC8_entry *arg0);

s32 func_800B49D8(func_800B49D8_arg0 *arg0) {
    func_800B49D8_entry *entry;
    BattleEffectSlot *slot;

    entry = arg0->unk10;
    slot = &D_800EF2D0[entry->unk8];
    if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
        if (func_800C5A34(slot, 0x1A, 0x40) != 0) {
            return 0;
        }
    }
    if (entry->unk4 != NULL) {
        entry->unk4(entry->unk8);
    }
    entry->unk1 = 0xFF;
    return 2;
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B4A74);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B4BAC);

/**
 * @brief Set or clear a bit in an entity's flags word and update state.
 *
 * Takes the entity at D_800EF2D0[a0]. Creates a bitmask
 * from 1 << a1. Loads the word at entity+8, clears the bit. If a2 is
 * nonzero, sets the bit instead. Calls func_800B5C10 to update the
 * entity, then func_800B56B8 to finalize.
 *
 * @param a0 Entity index into D_800EF2D0.
 * @param a1 Bit position to modify.
 * @param a2 If nonzero, set the bit; if zero, clear it.
 */
void func_800B4DE8(s32 arg0, s32 arg1, s32 arg2) {
    BattleEffectSlot* effectSlot;
    s32 mask;
    s32 var_a1;

    effectSlot = &D_800EF2D0[arg0];
    mask = 1 << arg1;
    var_a1 = effectSlot->unk8 & ~mask;

    if (arg2 != 0) {
        var_a1 |= mask;
    }

    func_800B5C10(effectSlot, var_a1);
    func_800B56B8(effectSlot);
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B4E54);

s32 func_800B51F8(VECTOR *arg0, MATRIX *arg1) {
    // The declaration order is what puts the three vectors at the stack offsets the original uses.
    VECTOR perp;
    VECTOR cross;
    VECTOR vec;
    s32 length;

    vec.vx = arg0->vx;
    vec.vy = arg0->vy;
    vec.vz = arg0->vz;
    length = 1;
    while (ABS(vec.vx) >= FUNC_800B51F8_UNK10001 || ABS(vec.vy) >= FUNC_800B51F8_UNK10001 || ABS(vec.vz) >= FUNC_800B51F8_UNK10001) {
        vec.vx = (vec.vx & 1) + vec.vx / 2;
        vec.vy = (vec.vy & 1) + vec.vy / 2;
        vec.vz = (vec.vz & 1) + vec.vz / 2;
        length *= 2;
    }
    length *= SquareRoot0(VectorNormal(&vec, &vec));
    perp.vx = vec.vz;
    perp.vy = 0;
    perp.vz = -vec.vx;
    VectorNormal(&perp, &perp);
    OuterProduct12(&vec, &perp, &cross);
    VectorNormal(&cross, &cross);
    arg1->m[0][0] = perp.vx;
    arg1->m[0][1] = perp.vy;
    arg1->m[0][2] = perp.vz;
    arg1->m[1][0] = cross.vx;
    arg1->m[1][1] = cross.vy;
    arg1->m[1][2] = cross.vz;
    arg1->m[2][0] = vec.vx;
    arg1->m[2][1] = vec.vy;
    arg1->m[2][2] = vec.vz;
    return length;
}

s32 func_800B53F8(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR delta;
    s32 ret;

    delta.vx = arg1->vx - arg0->vx;
    delta.vy = arg1->vy - arg0->vy;
    delta.vz = arg1->vz - arg0->vz;
    ret = func_800B51F8(&delta, arg2);
    delta.vx = -arg0->vx;
    delta.vy = -arg0->vy;
    delta.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &delta, (VECTOR *)arg2->t);
    return ret;
}

/**
 * @brief Compute 3D vector differences and initialize transformation data.
 *
 * Computes differences of 3 words at offsets 0x14, 0x18, 0x1C between
 * a1 and a0, stores them in a2 at the same offsets. Then calls three
 * transformation functions to finalize the setup.
 *
 * @param a0 Source position data.
 * @param a1 Target position data.
 * @param a2 Output delta structure.
 */
void func_800B54A0(MATRIX* arg0, MATRIX* arg1, MATRIX* arg2) {
    arg2->t[0] = arg1->t[0] - arg0->t[0];
    arg2->t[1] = arg1->t[1] - arg0->t[1];
    arg2->t[2] = arg1->t[2] - arg0->t[2];
    
    TransposeMatrix(arg0, arg2);
    ApplyMatrixLV(arg2, arg2->t, arg2->t);
    MulMatrix(arg2, arg1);
}

/**
 * @brief Compute coordinate differences and call ratan2.
 *
 * @param a0 First vector.
 * @param a1 Second vector.
 * @return Result of ratan2(dx, dy).
 */
s32 func_800B5528(SVECTOR *a0, SVECTOR *a1) {
    s32 dx = a0->vx - a1->vx;
    s32 dy = a0->vz - a1->vz;
    return ratan2(dx, dy);
}

static s32 func_800B555C(u16 arg0, u32 arg1) {
    s32 result;
    s32 i;

    result = 0;
    for (i = 0; i < 16; i++) {
        if ((arg0 >> i) & 1) {
            if (D_800E3D2C[i] != 0xFF) {
                result |= 1 << D_800E3D2C[i];
            }
        }
    }
    for (i = 0; i < 32; i++) {
        if (arg1 & (1 << i)) {
            if (D_800E3D3C[i] != 0xFF) {
                result |= 1 << D_800E3D3C[i];
            }
        }
    }
    return result;
}

s32 func_800B5604(BattleEffectSlot* arg0) {
    s32 mask;
    s32 ret;

    if (arg0->unk4 < 0x10) {
        mask = arg0->unk8;
        ret = 1;
        
        if (mask & 2) {
            ret = 3;
        } 
        
        else if (!(mask & 0x1000)) {
            if (mask & 0x01000000) {
                ret = 0x10;
            }
            
            else if (mask & 0x800000) {
                ret = 0x13;
            }
            
            else if (mask & 0x200000) {
                ret = 0x1D;
            }
            
            else if (mask & 0x41021) {
                   ret = 2;
            }
        }
        
        else {
            ret = 2;
        }
    } 
    
    else {
        ret = arg0->unk074->unk2;
    }
    
    return ret;
}

/**
 * @brief Update entity render state based on computed attribute.
 *
 * If entity byte at offset 4 is >= 16, returns immediately. Otherwise
 * calls func_800B5604 to compute the current attribute. Loads the
 * entity's render pointer at offset 0x74 and compares byte[3] and
 * byte[0] against the computed attribute:
 * - If byte[3] is non-zero and byte[0] matches, clears byte[3].
 * - If byte[3] is non-zero and byte[0] differs, sets byte[3] to attribute.
 * - If byte[3] is zero and byte[0] differs, calls func_800C2B88.
 *
 * @param a0 Pointer to entity structure.
 */
void func_800B56B8(BattleEffectSlot *a0) {
    EffectStruct *ptr;
    s32 attr;

    if (a0->unk4 >= 0x10) {
        return;
    }
    attr = func_800B5604(a0);
    ptr = a0->unk074;
    if (ptr->unk3 != 0) {
        if (ptr->unk0 == attr) {
            ptr->unk3 = 0;
        } else {
            ptr->unk3 = attr;
        }
    } else {
        if (ptr->unk0 != attr) {
            func_800C2B88(a0, attr);
        }
    }
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B5748);

static void func_800B59CC(BattleEffectSlot *arg0, s32 arg1) {
    s32 flags;
    s32 newBits;
    s32 oldBits;
    s32 i;
    s32 mask;

    flags = arg1;
    newBits = (arg0->unk8 ^ flags) & flags;
    oldBits = (arg0->unk8 ^ flags) & ~flags;
    for (i = 0; i < 32; i++) {
        mask = 1 << i;
        if (newBits & mask) {
            arg0->unk088[i] = 0;
        }
    }
    if (newBits & (BATTLE_SLOT_UNK8_FLAG_UNK02 | BATTLE_SLOT_UNK8_FLAG_UNK08)) {
        flags &= ~BATTLE_SLOT_UNK8_FLAG_UNK800000;
    }
    if (newBits & BATTLE_SLOT_UNK8_FLAG_UNK400000) {
        if (arg0->unk4 < 0x10) {
            arg0->flags &= ~BATTLE_SLOT_FLAG_UNK02;
        } else {
            arg0->flags |= BATTLE_SLOT_FLAG_UNK10;
            func_800C63D4(arg0, 5);
            flags &= ~BATTLE_SLOT_UNK8_FLAG_UNK400000;
        }
    }
    if (arg0->unk4 < 0x10) {
        if ((newBits | oldBits) & (BATTLE_SLOT_UNK8_FLAG_UNK10 | BATTLE_SLOT_UNK8_FLAG_UNK400)) {
            func_800B5748(arg0, flags);
        }
        if (oldBits & BATTLE_SLOT_UNK8_FLAG_UNK02) {
            func_800C550C(arg0, 0, 0);
            arg0->flags |= BATTLE_SLOT_FLAG_UNK400;
        }
        if (newBits & BATTLE_SLOT_UNK8_FLAG_UNK1000) {
            func_800C550C(arg0, 0, 1);
        } else if (oldBits & BATTLE_SLOT_UNK8_FLAG_UNK1000) {
            func_800C550C(arg0, 0, 0);
        }
    }
    arg0->unk8 = flags;
}

static s32 func_800B5B48(func_800B5B48_arg0 *arg0) {
    BattleEffectSlot *slot;
    BattleEffectSlot *end;
    s32 mask;
    s32 val;

    slot = arg0->unkC;
    func_800B59CC(slot, arg0->unk10);
    mask = BATTLE_SLOT_UNK8_FLAG_UNK10 | BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK40 |
           BATTLE_SLOT_UNK8_FLAG_UNK80 | BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK400 |
           BATTLE_SLOT_UNK8_FLAG_UNK1000 | BATTLE_SLOT_UNK8_FLAG_UNK2000 | BATTLE_SLOT_UNK8_FLAG_UNK20000 |
           BATTLE_SLOT_UNK8_FLAG_UNK40000 | BATTLE_SLOT_UNK8_FLAG_UNK80000 | BATTLE_SLOT_UNK8_FLAG_UNK100000 |
           BATTLE_SLOT_UNK8_FLAG_UNK2000000;
    if (slot->unk02 & BATTLE_SLOT_UNK02_FLAG_UNK40) {
        mask = BATTLE_SLOT_UNK8_FLAG_UNK20 | BATTLE_SLOT_UNK8_FLAG_UNK40 | BATTLE_SLOT_UNK8_FLAG_UNK80 |
               BATTLE_SLOT_UNK8_FLAG_UNK100 | BATTLE_SLOT_UNK8_FLAG_UNK1000 | BATTLE_SLOT_UNK8_FLAG_UNK2000 |
               BATTLE_SLOT_UNK8_FLAG_UNK80000;
    }
    val = arg0->unk10 & ~mask;
    end = slot;
    // Reading unkC again instead of using end is needed for the match.
    slot = arg0->unkC->unk08C;
    while (1) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            func_800B59CC(slot, (slot->unk8 & mask) | val);
        }
        slot = slot->unk08C;
        if (slot == end) {
            break;
        }
        if (slot == NULL) {
            break;
        }
    }
    return 2;
}

/**
 * @brief Register entity callback or call initialization routine.
 *
 * If the entity's word at offset 0x8C is zero, calls func_800B59CC.
 * Otherwise registers func_800B5B48 as a callback via func_800B2C58,
 * storing the entity pointer and a1 into the result structure.
 *
 * @param a0 Entity pointer.
 * @param a1 Value to store at result offset 0x10.
 */
void func_800B5C10(BattleEffectSlot *a0, s32 a1) {
    if (a0->unk08C == NULL) {
        func_800B59CC(a0, a1);
    } else {
        u8 *result = func_800B2C58(func_800B5B48);
        *(s32 *)(result + 0xC) = (s32)a0;
        *(s32 *)(result + 0x10) = a1;
    }
}

/**
 * @brief Compute sprite attributes and apply to entity.
 *
 * Calls func_800B555C with a 16-bit truncated a1 and a2, then
 * combines the result with bits 24-25 from the entity's word at +8,
 * and passes it to func_800B5C10.
 *
 * @param a0 Entity pointer.
 * @param a1 Sprite parameter (truncated to 16-bit).
 * @param a2 Second sprite parameter.
 */
void func_800B5C70(BattleEffectSlot *a0, s32 a1, s32 a2) {
    s32 result = func_800B555C((u16)a1, a2);
    s32 val = a0->unk8 & 0x01800000;
    func_800B5C10(a0, val | result);
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B5CB8);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B5EC8);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B5FD0);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B6100);

static void func_800B6270(func_800B6334_arg0 *arg0) {
    u8 angle;

    if (arg0->unk0.halves.unk2 & FUNC_800B6334_UNK2_FLAG_8) {
        return;
    }
    if (arg0->unk74->unk0 != arg0->unk74->unk2 && arg0->unk74->unk0 != 8) {
        return;
    }
    if (!(arg0->unk8 & FUNC_800B6334_UNK8_FLAG_200)) {
        return;
    }
    angle = arg0->unk88[9];
    arg0->unk88[9] = angle + 1;
    arg0->unk22 = (-((rsin(angle << 8) + 0x1000) / 2 * 100) >> 12) - 200;
}

void func_800B6334(func_800B6334_arg0 *arg0) {
    s32 i;

    arg0->unk22 = 0;
    if (!(arg0->unk0.half & FUNC_800B6334_UNK0_FLAG_800)) {
        if (arg0->unk8 & (FUNC_800B6334_UNK8_FLAG_10 | FUNC_800B6334_UNK8_FLAG_100 | FUNC_800B6334_UNK8_FLAG_400 | FUNC_800B6334_UNK8_FLAG_20000 | FUNC_800B6334_UNK8_FLAG_40000 | FUNC_800B6334_UNK8_FLAG_100000 | FUNC_800B6334_UNK8_FLAG_2000000)) {
            func_800B5CB8(arg0);
        } else {
            arg0->unk28.cv = D_800E3D10;
        }
    }
    if (!(arg0->unk0.half & FUNC_800B6334_UNK0_FLAG_2000) && (arg0->unk8 & (FUNC_800B6334_UNK8_FLAG_800 | FUNC_800B6334_UNK8_FLAG_4))) {
        func_800B5EC8(arg0);
    }
    if (!(arg0->unk0.half & FUNC_800B6334_UNK0_FLAG_1000) && (arg0->unk8 & FUNC_800B6334_UNK8_FLAG_200)) {
        func_800B6270(arg0);
    }
    if (!(D_800EEC5C & (D_800EEC5C_FLAG_400 | BATTLE_STATE_UNK010))) {
        if (!(arg0->unk0.word & (FUNC_800B6334_UNK0_FLAG_4000 | FUNC_800B6334_UNK0_FLAG_4)) && (arg0->unk8 & (FUNC_800B6334_UNK8_FLAG_2000 | FUNC_800B6334_UNK8_FLAG_80000))) {
            func_800B6100(arg0);
        }
        if (arg0->unk8 & (FUNC_800B6334_UNK8_FLAG_20 | FUNC_800B6334_UNK8_FLAG_40 | FUNC_800B6334_UNK8_FLAG_80 | FUNC_800B6334_UNK8_FLAG_100 | FUNC_800B6334_UNK8_FLAG_1000)) {
            if (!(arg0->unk0.half & FUNC_800B6334_UNK0_FLAG_4)) {
                for (i = 0; i < 32; i++) {
                    if (arg0->unk8 & (FUNC_800B6334_UNK8_FLAG_20 | FUNC_800B6334_UNK8_FLAG_40 | FUNC_800B6334_UNK8_FLAG_80 | FUNC_800B6334_UNK8_FLAG_100 | FUNC_800B6334_UNK8_FLAG_1000) & (1 << i)) {
                        arg0->unk88[i] = func_800C9628(arg0, i, arg0->unk88[i]);
                    }
                }
            }
        }
    }
}

/**
 * @brief Call func_800B2B68 if D_800EF72C pointer is non-null.
 *
 * Reads the pointer stored in D_800EF72C and calls func_800B2B68
 * with it if non-zero.
 */
void func_800B64E0(void) {
    func_800B2A84_List *pool = D_800EF72C;
    if (pool != NULL) {
        func_800B2B68(pool);
    }
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B650C);

s32 func_800B6584(func_800B6764_handler *arg0) {
    func_800B6764_arg0 *entry;
    s32 i;

    entry = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        FlushInstructionCache();
        func_800C5304(entry->unk8, func_8013E000);
        D_800EF738[0].unk000 = entry->unk8;
        arg0->unkD++;
        break;
    case 1:
        if (D_800F1B90 >= 0) {
            func_8013E000(0);
            func_80099FA0();
            D_800EEC5C |= BATTLE_STATE_UNK008;
            func_8013E000(1);
            D_800EF728 = (u16 *)D_800FA5F0; // D_800FA5F0 holds a pointer in a word
            D_800EF728[0] = 0;
            for (i = 1; i < D_800EF728_COUNT; i++) {
                D_800EF728[i] = D_800EF728_FILL;
            }
            D_800FA5F0 += D_800EF728_COUNT * sizeof(u16);
            func_800BB024(&D_800E3D68, D_800EF728);
            arg0->unkD++;
        }
        break;
    case 2:
        arg0->unkD++;
        break;
    case 3:
        entry->unk1 = 0xFF;
        return 2;
    }
    return 0;
}

s32 func_800B66E0(func_800B6764_handler *arg0) {
    func_800B6764_arg0 *entry;

    entry = arg0->unk10;
    switch (arg0->unkD) {
    case 0:
        D_800EF72C = func_8013E000(2);
        arg0->unkD++;
    case 1:
        entry->unk1 = 0xFF;
        func_800B8F4C(0xF);
        return 2;
    default:
        return 0;
    }
}

s32 func_800B6764(func_800B6764_arg0 *arg0) {
    func_800B6764_handler *handler;

    switch (arg0->unk2) {
    case 0x3EA:
        handler = func_800B853C(func_800B6584);
        break;
    case 0x3EB:
        handler = func_800B853C(func_800B66E0);
        break;
    }
    handler->unkD = 0;
    handler->unk10 = arg0;
    return 8;
}

void func_800B67D4(void) {
    D_800E3D80 = D_800E3D70;
    D_800E3D88 = D_800E3D78;
    D_800F02EA = D_800FA500;
    D_800F02B8 = D_800F02A0;
}

static void func_800B6858(s32 arg0) {
    VECTOR *vec;

    vec = func_800B3698(sizeof(VECTOR));
    vec->vx = D_800E3D70.vx - D_800E3D78.vx;
    vec->vy = D_800E3D70.vy - D_800E3D78.vy;
    vec->vz = D_800E3D70.vz - D_800E3D78.vz;
    VectorNormal(vec, vec);
    D_800E3D70.vx += (vec->vx * arg0) >> 12;
    D_800E3D70.vy += (vec->vy * arg0) >> 12;
    D_800E3D70.vz += (vec->vz * arg0) >> 12;
    func_800B36B8(sizeof(VECTOR));
}

void func_800B6954(void) {
    func_800B6954_work *work;

    if (D_800F02A0 != 0) {
        work = func_800B3698(0x38);
        work->unk0.vy = 0;
        work->unk0.vx = 0;
        work->unk0.vz = D_800F02A0;
        RotMatrixYXZ(&work->unk0, &work->unk18);
        ApplyMatrixSV(&work->unk18, &D_800E3D70, &work->unk8);
        ApplyMatrixSV(&work->unk18, &D_800E3D78, &work->unk10);
        D_800F02F0 = func_800B53F8(&work->unk8, &work->unk10, &D_800F02C8);
        MulMatrix0(&D_800F02C8, &work->unk18, &D_800F02C8);
        func_800B36B8(0x38);
    } else {
        D_800F02F0 = func_800B53F8(&D_800E3D70, &D_800E3D78, &D_800F02C8);
    }
    D_800F02C8.t[0] += D_800F02C0.unk0;
    D_800F02C8.t[1] += D_800F02C0.unk2;
    D_800F02C8.t[2] += D_800F02C0.unk4;
    D_800F02C0.unk4 = 0;
    D_800F02C0.unk2 = 0;
    D_800F02C0.unk0 = 0;
}

/**
 * @brief Call func_800B3650 with D_800F02C8 as the argument.
 */
void func_800B6A9C(void) {
    func_800B3650(&D_800F02C8);
}

/**
 * @brief Compose @c D_800F02C8 with @p a0 via stack buffer and submit.
 *
 * @param a0 Right-hand matrix passed to @c CompMatrix.
 */
static void func_800B6AC0(MATRIX *a0) {
    MATRIX m;
    CompMatrix(&D_800F02C8, a0, &m);
    func_800B3650(&m);
}

static void func_800B6AF4(u16 *arg0, u16 *arg1, u16 *arg2, u8 arg3, u16 *arg4, u16 *arg5, u16 *arg6) {
    func_800B6AF4_work *work;
    MATRIX *mtx;

    if (arg3 == FUNC_800B6AF4_ARG3_UNKFB) {
        *arg4 = *arg0;
        *arg5 = *arg1;
        *arg6 = *arg2;
        return;
    }
    work = func_800B3698(sizeof(func_800B6AF4_work));
    mtx = func_800C0AE4(arg3, &work->unk8);
    if (mtx != NULL) {
        if (!(D_800EEC5C & D_800EEC5C_FLAG_20)) {
            work->unk0.vx = *arg0;
        } else {
            work->unk0.vx = -*arg0;
        }
        work->unk0.vy = *arg1;
        work->unk0.vz = *arg2;
        ApplyMatrixSV(mtx, &work->unk0, &work->unk0);
        *arg4 = work->unk0.vx + mtx->t[0];
        *arg5 = work->unk0.vy + mtx->t[1];
        *arg6 = work->unk0.vz + mtx->t[2];
    } else {
        *arg4 = *arg0;
        *arg5 = *arg1;
        if (!(D_800EEC5C & D_800EEC5C_FLAG_20)) {
            *arg6 = *arg2;
        } else {
            *arg6 = -*arg2;
        }
    }
    func_800B36B8(sizeof(func_800B6AF4_work));
}

static void func_800B6C98(u16 *arg0, u8 arg1, u8 arg2, s32 arg3, SVECTOR *arg4) {
    func_800B6C98_work *work;

    work = func_800B3698(sizeof(func_800B6C98_work));
    func_800B6AF4(arg0, arg0 + 1, arg0 + 2, arg1, work->unk0.half, &work->unk0.half[1], &work->unk0.half[2]);
    func_800B6AF4(arg0, arg0 + 1, arg0 + 2, arg2, work->unk8.half, &work->unk8.half[1], &work->unk8.half[2]);
    LoadAverageShort12(&work->unk0.sv, &work->unk8.sv, 0x1000 - arg3, arg3, arg4);
    func_800B36B8(sizeof(func_800B6C98_work));
}

/**
 * @brief Decode a compressed index value.
 *
 * If bit 12 of a0 is set, uses the lower 12 bits as an index into the
 * D_800F0290 halfword table. Otherwise sign-extends a0 to 16 bits.
 *
 * @param a0 Compressed value with bit 12 as format flag.
 * @return Decoded signed 16-bit value.
 */
s16 func_800B6D88(s32 a0) {
    if (a0 & 0x1000) {
        return D_800F0290[a0 & 0xFFF];
    }
    return (s16)a0;
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B6DBC);

s32 func_800B717C(s32 arg0, func_800B717C_arg1 arg1) {
    s32 result = arg0;
    s32 i;

    if (arg1.unk1 > 0) {
        for (i = 0; i < arg1.unk1; i++) {
            result = rsin(result / 4);
        }
        return result;
    } else if (arg1.unk1 < 0) {
        // the loop counts down to match the original
        for (i = 0; i > arg1.unk1; i--) {
            result = ONE - rcos(result / 4);
        }
    }
    return result;
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B724C);

void func_800B789C(u16 *arg0, s32 arg1) {
    func_800B789C_node *task;
    func_800B7C48_entry *entry;
    s16 *base;
    s32 idx;
    s32 i;

    if (arg0 != NULL) {
        idx = (arg1 >> 4) & 0xF;
        if (idx < *arg0) {
            arg1 &= 7;
            // arg0 holds a halfword count, then byte offsets to halfword tables.
            base = (s16 *)((u8 *)arg0 + arg0[idx + 1]);
            if ((D_800F02F4 & 0xFF00) == 0) {
                D_800EF724 |= D_800EF724_FLAG_8000;
            }
            task = func_800B2A84(&D_800F0278, func_800B724C);
            if (task != NULL) {
                entry = D_800EF828;
                for (i = 0; i < D_800EF828_COUNT; i++) {
                    if (entry->unk0 == -1) {
                        break;
                    }
                    entry++;
                }
                task->unkC = entry;
                entry->unk0 = arg1;
                D_800F0288 = entry;
                entry->unkE = 0;
                entry->unkC = 0;
                D_800F02E8 = 0;
                entry->unk10 = base + base[arg1];
                D_800F02F4 |= 1 << arg1;
            }
        }
    }
}

void func_800B79B8(void) {
    if (!(D_800EEC5C & (BATTLE_STATE_UNK100 | BATTLE_STATE_UNK001))) {
        func_800C3B6C();
    }
    func_800B2B68(&D_800F0278);
    if (D_800F02F4 != 0 && !(D_800EF724 & D_800EF724_FLAG_8000) && func_800CECC8() == 1) {
        D_800F02E8 = 0x1000;
    }
    if (D_800F02E8 == 0) {
        if (D_800F02F4 & ~D_800F02F4_FLAG_2000) {
            D_800F02B0 = D_800F0288->unk14;
            D_800E3D70 = D_800F02B0;
            D_800F02A8 = D_800F0288->unk1C;
            D_800E3D78 = D_800F02A8;
        }
    } else if (D_800F02E8 < 0x1000) {
        LoadAverageShort12(&D_800F0288->unk14, &D_800E3D80, 0x1000 - D_800F02E8, D_800F02E8, &D_800E3D70);
        LoadAverageShort12(&D_800F0288->unk1C, &D_800E3D88, 0x1000 - D_800F02E8, D_800F02E8, &D_800E3D78);
        D_800FA500 = D_800F0288->unk6 + ((D_800F02EA - D_800F0288->unk6) * D_800F02E8 >> 12);
    } else {
        D_800E3D70 = D_800E3D80;
        D_800E3D78 = D_800E3D88;
        D_800F02E8 = 0;
        D_800FA500 = D_800F02EA;
        D_800F02A0 = D_800F02B8;
    }
}

void func_800B7C48(void) {
    s32 i;

    func_800C3C00();
    func_800B2A00(&D_800F0278, D_800EF7F8, 16, 2);
    for (i = 0; i < D_800EF828_COUNT; i++) {
        D_800EF828[i].unk0 = -1;
    }
    for (i = 0; i < D_800F0290_CLEAR_COUNT; i++) {
        D_800F0290[i] = 0;
    }
    D_800F02F4 = 0;
    D_800F0288 = NULL;
    D_800F02E8 = 0x1000;
    D_800F1A1C = 0;
    D_800F1A24 = 0;
    D_800F1A2C = 0;
    // Stored from the last field to the first because the forward order does not match.
    D_800F02C0.unk4 = 0;
    D_800F02C0.unk2 = 0;
    D_800F02C0.unk0 = 0;
    D_800F02A0 = 0;
    D_800F02EC = 1;
}

/** @brief Raise @ref BATTLE_STATE_UNK100 when @p on, lower it otherwise. */
void func_800B7D20(s32 on) {
    if (on != 0) {
        D_800EEC5C |= BATTLE_STATE_UNK100;
    } else {
        D_800EEC5C &= ~BATTLE_STATE_UNK100;
    }
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B7D58);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B7FD4);

void func_800B81B4(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, s32 arg4, float *arg5, float *arg6,
                   float *arg7) {
    func_800B7D58(arg0, arg1, arg5, arg4);
    func_800B7D58(arg0, arg2, arg6, arg4);
    func_800B7D58(arg0, arg3, arg7, arg4);
}

static func_800B7C48_vec *func_800B8248(s16 arg0, s16 *arg1, s16 *arg2, s16 *arg3, s16 *arg4, s32 arg5,
                                         float *arg6, float *arg7, float *arg8, func_800B7C48_vec *arg9) {
    arg9->unk0 = func_800B7FD4(arg0, arg1, arg2, arg6, arg5);
    arg9->unk2 = func_800B7FD4(arg0, arg1, arg3, arg7, arg5);
    arg9->unk4 = func_800B7FD4(arg0, arg1, arg4, arg8, arg5);
    return arg9;
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B8314);

/**
 * @brief Initialize sound system buffers and register playback handler.
 *
 * Calls func_800B86C0 to set up the primary audio buffer, func_800B2A00
 * to initialize D_800F05C8 with D_800F0578 entries, and func_800B2A84 to
 * register func_800B8314 as the playback callback.
 *
 * @return Pointer to D_800F05C8 buffer.
 */
u8 *func_800B84C8(void) {
    u8 *buf;
    func_800B86C0(D_800F02F8, D_800F0308, D_800F0408, 0x1E);
    buf = D_800F05C8;
    func_800B2A00(buf, D_800F0578, 0x14, 4);
    func_800B2A84(buf, func_800B8314);
    return buf;
}

/**
 * @brief Allocate from D_800F05C8 and clear byte at offset 0xD.
 *
 * @param task Per-frame step installed on the new task.
 */
void *func_800B853C(void *task) {
    u8 *result = func_800B2A84(D_800F05C8, task);
    result[0xD] = 0;
    return result;
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B8564);

/**
 * @brief Initialize a linked list structure and clear data entries.
 *
 * Sets up the header fields (head pointer, zero field, data pointer,
 * count), calls func_800B8870 to initialize the list, then clears
 * byte at offset 1 for each entry (stride 0xC).
 *
 * @param a0 Pointer to the list header structure.
 * @param a1 Head pointer to store and pass to func_800B8870.
 * @param a2 Data array pointer.
 * @param a3 Number of entries.
 */
void func_800B86C0(u8 *a0, u8 *a1, u8 *a2, s32 a3) {
    *(s32 *)a0 = (s32)a1;
    *(s32 *)(a0 + 4) = 0;
    *(s32 *)(a0 + 8) = (s32)a2;
    *(u16 *)(a0 + 0xC) = a3;
    func_800B8870(a1, a3);
    if (a3 > 0) {
        s32 i = 0;
        u8 *ptr = a2;
        do {
            ptr[1] = 0;
            i++;
            ptr += 0xC;
        } while (i < a3);
    }
}


void func_800B8BEC(s32 arg0);
void func_800B8E2C(s32 arg0);

int func_800B872C(func_800B872C_arg0 *arg0) {
    return func_800B8B60(arg0->unk0, &arg0->unk4);
}


static func_800B8754_entry *func_800B8754(func_800B8798_arg0 *arg0) {
    func_800B8754_entry *entry;
    s32 count;
    s32 i;

    count = arg0->unkC;
    i = 0;
    if (count > 0) {
        entry = arg0->unk8;
        // The count check has to sit at the bottom of the loop for the match.
        do {
            if (entry->unk1 == 0) {
                return entry;
            }
            i++;
            entry++;
        } while (i < count);
    }
    return NULL;
}

/**
 * @brief Check availability and register entity with tag byte.
 *
 * Calls func_800B8754 to check availability. If non-zero, calls
 * func_800B8944 with the word at a0, a0+4, and the return value,
 * then stores a1 as a byte at offset 1 of the result.
 *
 * @param a0 Pointer to entity data.
 * @param a1 Tag byte to store at result offset 1.
 */
void func_800B8798(func_800B8798_arg0 *a0, s32 a1) {
    func_800B8754_entry *entry = func_800B8754(a0);

    if (entry != NULL) {
        u8 *result = (u8 *)func_800B8944(a0->unk0, &a0->unk4, (s32)entry); // The list node keeps the entry pointer in an integer field.
        result[1] = a1;
    }
}

/**
 * @brief Unpack a pointer pair and call func_800B8B28 with mode 1.
 *
 * @param a0 Pointer to a structure with a word at +0 and data at +4.
 */
int func_800B87E4(s32 *a0) {
    return func_800B8B28(*a0, (s32)a0 + 4, 1);
}

/**
 * @brief Unpack a pointer pair and call func_800B8B98.
 *
 * @param a0 Pointer to a structure with a word at +0 and data at +4.
 */
void func_800B8810(func_800B8810_arg0 *arg0) {
    func_800B8B98(arg0->unk0, &arg0->unk4);
}

/**
 * @brief Unpack a pointer pair, call func_800B8A98, and clear result byte.
 *
 * @param a0 Pointer to a structure with a word at +0 and data at +4.
 */
void func_800B8838(s32 *a0) {
    u8 *result = (u8 *)func_800B8A98(*a0, (s32)a0 + 4, 1);
    if (result != 0) {
        result[1] = 0;
    }
}

/**
 * @brief Initialize a linked list array structure.
 *
 * Clears the head, stores count, then zeroes the data field of each entry (stride 8).
 *
 * @param a0 Pointer to the list structure.
 * @param count Number of entries to initialize.
 */
void func_800B8870(u8 *a0, s32 count) {
    s32 i = 1;
    *(s32 *)a0 = 0;
    *(s32 *)(a0 + 4) = count;
    if (count > 0) {
        a0 += 8;
        do {
            *(s32 *)(a0 + 4) = 0;
            i++;
            a0 += 8;
        } while (i <= count);
    }
}

func_800B8A98_Node *func_800B88A0(func_800B88A0_arg0 *arg0) {
    func_800B8A98_Node *node;
    s32 count;
    s32 i;

    count = arg0->unk4;
    // Counting from 1 instead of 0 is needed for the match.
    for (i = 1; i <= count; i++) {
        node = &arg0->unk8[i - 1];
        if (node->unk4 == 0) {
            return node;
        }
    }
    return NULL;
}

/**
 * @brief Walk a linked list, following count links.
 *
 * @param node Starting node pointer.
 * @param count Number of links to follow.
 * @return The node reached after traversal, or NULL if a null link is hit.
 */
func_800B8A98_Node *func_800B88E0(func_800B8A98_Node *node, s32 count) {
    s32 i = 0;
    if (count <= 0) goto end;
loop:
    if (node == NULL) goto end;
    node = node->unk0;
    i++;
    if (i < count) goto loop;
end:
    return node;
}

/**
 * @brief Allocate a linked list node and initialize it.
 *
 * Calls func_800B88A0 to allocate. If successful, clears the first word
 * (next pointer) and sets the second word to 1 (active flag).
 *
 * @return Pointer to the allocated node, or NULL if allocation failed.
 */
func_800B8A98_Node *func_800B890C(func_800B88A0_arg0 *arg0) {
    func_800B8A98_Node *node = func_800B88A0(arg0);
    if (node != NULL) {
        node->unk0 = NULL;
        node->unk4 = 1;
    }
    return node;
}

s32 func_800B8944(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2) {
    func_800B8A98_Node *node;
    func_800B8A98_Node *tail;

    if (*arg1 == NULL) {
        *arg1 = func_800B890C(arg0);
        if (*arg1 == NULL) {
            return 0;
        }
    }
    node = func_800B88A0(arg0);
    if (node != NULL) {
        tail = *arg1;
        while (tail->unk0 != NULL) {
            tail = tail->unk0;
        }
        node->unk0 = NULL;
        node->unk4 = arg2;
        tail->unk0 = node;
        return arg2;
    }
    return 0;
}

s32 func_800B89F4(func_800B88A0_arg0 *arg0, func_800B8A98_Node **arg1, s32 arg2, s32 arg3) {
    func_800B8A98_Node *node;
    func_800B8A98_Node *prev;

    if (*arg1 == NULL) {
        *arg1 = func_800B890C(arg0);
        if (*arg1 == NULL) {
            return 0;
        }
    }
    node = func_800B88A0(arg0);
    if (node != NULL) {
        prev = func_800B88E0(*arg1, arg2 - 1);
        node->unk0 = prev->unk0;
        node->unk4 = arg3;
        prev->unk0 = node;
        return arg3;
    }
    return 0;
}

s32 func_800B8A98(s32 arg0, func_800B8A98_Node **arg1, s32 arg2) {
    func_800B8A98_Node *prev;
    func_800B8A98_Node *victim;
    s32 result;

    prev = func_800B88E0(*arg1, arg2 - 1);
    if (prev != NULL) {
        victim = prev->unk0;
        if (victim != NULL) {
            prev->unk0 = victim->unk0;
            result = victim->unk4;
            victim->unk4 = 0;
        }
    } else {
        result = 0;
    }
    if ((*arg1)->unk0 == NULL) {
        (*arg1)->unk4 = 0;
        *arg1 = NULL;
    }
    return result;
}

/**
 * @brief Look up entity via func_800B88E0 and return field at +4.
 *
 * Dereferences a1 as a pointer to get the search key, calls func_800B88E0
 * with that key and a2 as arguments. If a match is found, returns the
 * word at offset 4 of the result; otherwise returns 0.
 *
 * @param a0 Unused (passed from caller context).
 * @param a1 Pointer to search key word.
 * @param a2 Mode parameter for func_800B88E0.
 * @return Word at result+4 if found, or 0.
 */
s32 func_800B8B28(s32 a0, func_800B8A98_Node **a1, s32 a2) {
    func_800B8A98_Node *result = func_800B88E0(*a1, a2);
    if (result != NULL) {
        return result->unk4;
    }
    return 0;
}

/**
 * @brief Count nodes in a linked list after skipping the first two.
 *
 * Dereferences the pointer at *a1 twice to skip two header nodes,
 * then walks the list counting nodes until NULL.
 *
 * @param a0 Unused first parameter.
 * @param a1 Pointer to the start of the linked list (double indirection).
 * @return Number of nodes after the first two, or 0 if list is too short.
 */
s32 func_800B8B60(s32 a0, s32 *a1) {
    s32 count = 0;
    a1 = *(s32 **)a1;
    if (a1 == 0) {
        return count;
    }
    a1 = *(s32 **)a1;
    if (a1 == 0) {
        return count;
    }
    do {
        a1 = *(s32 **)a1;
        count++;
    } while (a1 != 0);
    return count;
}

static void func_800B8B98(s32 arg0, func_800B8A98_Node **arg1) {
    func_800B8A98_Node *head;
    func_800B8A98_Node *next;
    func_800B8A98_Node *tail;

    head = *arg1;
    if (head != NULL) {
        next = head->unk0;
        if (next != NULL) {
            head->unk0 = next->unk0;
            next->unk0 = NULL;
            tail = *arg1;
            while (tail->unk0 != NULL) {
                tail = tail->unk0;
            }
            tail->unk0 = next;
        }
    }
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B8BEC);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B8E2C);

/**
 * @brief Allocate handler for func_800B8BEC and store initial params.
 *
 * Registers func_800B8BEC as callback via func_800B2C58. If allocation
 * succeeds, clears halfword at +0xC, stores a0 at +0xE, clears +0x10,
 * and sets +0x11 to 0x80.
 *
 * @param a0 Value stored as halfword at handler offset 0xE.
 */
void func_800B8F4C(s32 a0) {
    u8 *result = func_800B2C58(func_800B8BEC);
    if (result != 0) {
        *(u16 *)(result + 0xC) = 0;
        *(u16 *)(result + 0xE) = a0;
        *(u8 *)(result + 0x10) = 0;
        *(u8 *)(result + 0x11) = 0x80;
    }
}

/**
 * @brief Allocate handler for func_800B8BEC with inverted byte layout.
 *
 * Same as func_800B8F4C but with +0x10 set to 0x80 and +0x11 cleared.
 *
 * @param a0 Value stored as halfword at handler offset 0xE.
 */
void func_800B8F98(s32 a0) {
    u8 *result = func_800B2C58(func_800B8BEC);
    if (result != 0) {
        *(u16 *)(result + 0xC) = 0;
        *(u16 *)(result + 0xE) = a0;
        *(u8 *)(result + 0x10) = 0x80;
        *(u8 *)(result + 0x11) = 0;
    }
}

void func_800B8FE4(s32 arg0) {
    D_800E3DA8_entry *entry;
    D_800E3DA8_entry *entry2;

    if (D_800E3DA8 == NULL) {
        entry = func_800B2C58(func_800B8E2C);
        D_800E3DA8 = entry;
        entry->unkC = 1;
        entry->unk10 = 0;
        entry2 = D_800E3DA8;
        entry->unkE = arg0;
        entry2->unk11 = 0xFF;
    }
}


/**
 * @brief Initialize sound entry fields if D_800E3DA8 pointer is non-null.
 *
 * Loads the pointer from D_800E3DA8. If non-null, sets byte at +0x10
 * to 0xFF, clears halfword at +0xC, stores a0 as halfword at +0xE,
 * and clears byte at +0x11 (re-reading the pointer for the last store).
 *
 * @param a0 Value to store at entry offset 0xE.
 */
void func_800B9048(s32 a0) {
    D_800E3DA8_entry *entry = D_800E3DA8;
    if (entry != NULL) {
        D_800E3DA8_entry *entry2;
        entry->unk10 = 0xFF;
        entry2 = D_800E3DA8;
        entry->unkC = 0;
        entry->unkE = a0;
        entry2->unk11 = 0;
    }
}

static s32 func_800B9078(func_800B9078_arg0 *arg0) {
    s16 level;
    s32 i;
    s32 angle;

    angle = (arg0->unkC << 12) / arg0->unkE;
    angle = (ONE - angle) / 4;
    level = rsin(angle);
    for (i = 0; i < 4; i++) {
        D_800EF738[i].level = level;
    }
    return (arg0->unkC++ >= arg0->unkE) ? FUNC_800B9078_DONE : 0;
}

/**
 * @brief Black out the screen tint and start the task that animates it.
 *
 * @param a0 Stored at offset 0xE of the task's storage.
 *
 * @note The colour stores are volatile: without it the three bytes are merged
 *       into one halfword and a byte.
 */
void func_800B9114(s32 a0) {
    BattleTint *tint;
    s32 i = 0;
    tint = D_800EF738;
    for (; i < 4; i++) {
        *(volatile u8 *)&tint->r = 0;
        *(volatile u8 *)&tint->g = 0;
        *(volatile u8 *)&tint->b = 0;
        tint++;
    }
    {
        u8 *result = func_800B2C58(func_800B9078);
        *(u16 *)(result + 0xC) = 0;
        *(u16 *)(result + 0xE) = a0;
    }
}

/**
 * @brief Update max frame count and recompute buffer address.
 *
 * Reads the word at a0-4. If it exceeds D_800F0854, updates D_800F0854
 * and recomputes D_800F085C as D_80170000 minus the new value times 8.
 *
 * @param a0 Pointer (the word at a0-4 is the frame count).
 */
void func_800B9174(u8 *a0) {
    s32 val = *(s32 *)(a0 - 4);
    if (D_800F0854 < val) {
        D_800F0854 = val;
        D_800F085C = D_80170000 - D_800F0854 * 8;
    }
}

/**
 * @brief Align a size up to 4 bytes and store to D_800F082C.
 *
 * @param size Byte count to align.
 */
void func_800B91B4(s32 size) {
    D_800F082C = (u8 *)((size + 3) & ~3); // The aligned byte count serves as the next block's address.
}

/**
 * @brief Compute the difference between D_800F085C and D_800F082C.
 *
 * @return D_800F085C - D_800F082C.
 */
s32 func_800B91CC(void) {
    return D_800F085C - D_800F082C;
}

/**
 * @brief Find the first free slot in D_800F05F0 array.
 *
 * Scans 11 entries at stride 0x34 in D_800F05F0. Returns a pointer to the
 * first entry where byte at offset 1 is zero, or NULL if all occupied.
 *
 * @return Pointer to free slot, or 0 if none found.
 */
D_800F05F0_Entry *func_800B91E4(void) {
    s32 i;

    for (i = 0; i < D_800F05F0_COUNT; i++) {
        if (D_800F05F0[i].unk1 == 0) {
            return &D_800F05F0[i];
        }
    }
    return NULL;
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B921C);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B9518);

static D_800F05F0_Entry *func_800B96EC(D_800F05F0_Entry *arg0, func_800B96EC_arg1 *arg1) {
    D_800F05F0_Entry *entry;

    entry = func_800B91E4();
    *entry = *arg0;
    entry->unk1 = 3;
    func_800B3574(D_800F082C, arg0->unkC.ptr.unkC, arg0->unk4);
    entry->unkC.ptr.unkC = D_800F082C;
    D_800F082C = (u8 *)(((u32)D_800F082C + arg0->unk4 + 3) & ~3); // The pointer goes through an integer to mask it; pointers are 32 bits wide.
    arg1->unk0 = entry->unk0;
    arg1->unk1 = 2;
    arg1->unk4 = &entry->unkC.ptr.unkC;
    return entry;
}

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B97D8);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B9BF8);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800B9F34);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800BA2D0);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800BA640);

INCLUDE_ASM("asm/ovl/battle/nonmatchings/bc_object10", func_800BA874);

/**
 * @brief Call func_800B2B68 with D_800F0830.
 */
s32 func_800BAAA4(void) {
    return func_800B2B68(&D_800F0830);
}

void func_800BAAC8(s32 arg0, s32 arg1, BattleEntity *arg2) {
    func_800BAAC8_entry *entry;
    s32 (*handler)(func_800BAAC8_entry *node);

    func_800B2A00(&D_800F0830, D_800F0840, 0x14, 1);
    if (arg0 < 0x10) {
        if (arg0 != 7) {
            handler = func_800B9BF8;
        } else {
            handler = func_800B9F34;
        }
    } else if (arg0 < 0x1000) {
        if (arg0 == 0x8F) {
            handler = func_800BA874;
        } else {
            handler = func_800B97D8;
        }
    } else {
        arg0 -= 0x1000;
        if (arg0 == 7) {
            return;
        }
        if (arg0 != 1 && arg0 != 9) {
            handler = func_800BA2D0;
        } else {
            handler = func_800BA640;
        }
    }
    entry = func_800B2A84(&D_800F0830, handler);
    entry->unkC = arg0;
    entry->unkF = arg1;
    entry->unkE = 0;
    entry->unkD = 0;
    entry->unk10 = arg2;
}

void func_800BABC0(u8 *arg0, u32 arg1) {
    s32 i;
    s32 j;

    func_800B3574(arg0, arg0 + arg1, D_800F082C - arg0 - arg1);
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        if (D_800F05F0[i].unk1 == 3) {
            if (arg0 < D_800F05F0[i].unkC.ptr.unkC) {
                D_800F05F0[i].unkC.ptr.unkC -= arg1;
            }
            if (arg0 < D_800F05F0[i].unkC.ptr.unk10) {
                D_800F05F0[i].unkC.ptr.unk10 -= arg1;
            }
            if (arg0 < D_800F05F0[i].unkC.ptr.unk14) {
                D_800F05F0[i].unkC.ptr.unk14 -= arg1;
            }
            if (arg0 < D_800F05F0[i].unkC.ptr.unk18) {
                D_800F05F0[i].unkC.ptr.unk18 -= arg1;
            }
            for (j = 0; j < 2; j++) {
                if (arg0 < D_800F05F0[i].unk1C[j]) {
                    D_800F05F0[i].unk1C[j] -= arg1;
                }
            }
            if (arg0 < D_800F05F0[i].unk28) {
                D_800F05F0[i].unk28 -= arg1;
            }
            if (arg0 < D_800F05F0[i].unk2C) {
                D_800F05F0[i].unk2C -= arg1;
            }
            if (arg0 < D_800F05F0[i].unk30) {
                D_800F05F0[i].unk30 -= arg1 / 2 * 2;
            }
        }
    }
    D_800F082C -= arg1;
}

void func_800BAD28(EffectMesh *arg0) {
    D_800F05F0_Entry *entry;
    D_800F05F0_Entry *scan;
    s32 i;

    entry = D_800F05F0;
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        if (&entry->unkC.mesh == arg0) {
            break;
        }
        // The match needs the pointer walk; indexing rebuilds the pointer after the loop.
        entry++;
    }
    if (entry->unk1 != 3) {
        return;
    }
    func_800BABC0(entry->unkC.ptr.unkC, entry->unk4);
    entry->unk1 = 0;
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        scan = &D_800F05F0[i];
        if (scan->unk1 == 3 && scan->unk0 == entry->unk0) {
            return;
        }
    }
    func_800BABC0(entry->unkC.ptr.unk10, entry->unk8);
    D_800F0856 &= ~entry->unk2;
    if (entry->unk24 != 0xFF) {
        D_800F0858 &= ~(1 << entry->unk24);
    }
}

/**
 * @brief Clear the active byte of entries matching a given ID.
 *
 * Iterates 11 entries at stride 0x34 from D_800F05F0. If an entry's
 * first byte matches a0 or a0 + 0x1000, clears byte[1] of that entry.
 *
 * @param a0 ID to match against (also checks a0 + 0x1000).
 */
void func_800BAE28(s32 a0) {
    D_800F05F0_Entry *entry = D_800F05F0;
    s32 i = 0;
    s32 match2 = a0 + 0x1000;

    do {
        if (entry->unk0 == a0 || entry->unk0 == match2) {
            entry->unk1 = 0;
        }
        i++;
        entry++;
    } while (i < D_800F05F0_COUNT);
}

void func_800BAE6C(void) {
    s32 i;

    // The buffer starts where func_8013E000's code sits, so that code memory is reused as data.
    D_800F082C = (u8 *)func_8013E000;
    D_800F085C = D_80170000;
    for (i = 0; i < D_800F05F0_COUNT; i++) {
        D_800F05F0[i].unk1 = 0;
    }
    D_800F0854 = 0;
    D_800F0856 = 0x3F;
    D_800F0858 = 0;
    D_800F0860 = D_801E8000;
}

/**
 * @brief Clear the global D_800F1668 to zero.
 */
void func_800BAEDC(void) {
    *(s32 *)D_800F1668 = 0;
}
