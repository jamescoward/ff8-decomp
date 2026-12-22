#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object8.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "battle/bc_object15.h"

extern BattleSpriteAnim *D_800EBF24[];
extern u8 D_800FB408[];
extern void *D_800E6658[];
extern void *D_800EC96C[];
extern void *D_800EC980[];
extern BattleSpriteAnim *D_800EC924[];
extern MATRIX D_800EC99C;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18[5];
    /** 0x40 */ SVECTOR unk40[64];
} D_800FAD00_Struct;

extern D_800FAD00_Struct D_800FAD00;

/* GTE FLAG bits 17 and 18: divide overflow, SZ3/OTZ saturated -- out of range. */
#define BATTLE_SPRITE_GTE_OUT_OF_RANGE ((1 << 18) | (1 << 17))
/* GP0(E1h) draw mode: dither on, texture page blend mode 1 (additive). */
#define BATTLE_SPRITE_ADDITIVE_MODE (0xE1000000 | (1 << 9) | getTPage(0, 1, 0, 0))
/* Texture coordinates stop at the page edge. */
#define BATTLE_SPRITE_UV_MAX 0xFF

static void *func_800C97E4(BattleSpritePrim *prim, u32 *ot, s32 otShift, void *head);
static void func_800C76CC(BattleEffectSlot *arg0, MATRIX *arg1);
void func_800C7354(struct EffectAttachment *arg0, MATRIX *arg1);

// Private typedefs/structs
typedef s32 (*func_800C9628_handler)(struct BattleEffectSlot *arg0, s32 arg1, s32 arg2, BattleSpriteAnim *arg3);

extern func_800C9628_handler D_800EC994[];

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} D_800EC93C_entry;

extern D_800EC93C_entry D_800EC93C[];

typedef struct {
    /** 0x00 */ u8 pad00[0xE];
    /** 0x0E */ s16 unkE;
    /** 0x10 */ union {
        BattleEffectSlot *slot;
        SVECTOR sv;
    } unk10;
    /** 0x18 */ union {
        struct {
            s16 unk18;
            u16 unk1A;
        } word;
        BattleEffectSlot *slot;
    } unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s8 *unk20;
} func_800C8E54_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u8 pad10[0x20 - 0x10];
    /** 0x20 */ BattleEffectSlot *unk20;
} func_800C744C_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 pad0E[2];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleEffectSlot *unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s8 *unk20;
} func_800C8E54_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ u8 pad14[8];
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ BattleSpriteAnim *unk20;
} func_800C922C_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleEffectSlot *unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ BattleSpriteAnim *unk20;
} func_800C9014_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ u8 pad14[4];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ BattleSpriteAnim *unk20;
} func_800C90D0_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ u8 pad14[8];
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ BattleSpriteAnim *unk20;
} func_800C9424_entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
} func_800C9424_arg3;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
} func_800C9374_arg2;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[4];
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ BattleSpriteAnim *unk20;
} func_800C9374_entry;

typedef union {
    /** 0x00 */ s32 word;
    struct {
        /** 0x00 */ u8 unk0;
        /** 0x01 */ u8 unk1;
        /** 0x02 */ u8 unk2;
        /** 0x03 */ u8 unk3;
    } bytes;
} func_800C8D0C_tag;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ u16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ BattleEffectSlot *unk18;
    /** 0x1C */ func_800C8D0C_tag unk1C;
    /** 0x20 */ BattleSpriteAnim *unk20;
} func_800C9180_entry;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[2];
    /** 0x20 */ s16 unk20;
} func_800C8528_arg0;

static s32 func_800C8528(func_800C8528_arg0 *arg0);
static s32 func_800C74E0(func_800C8528_arg0 *arg0);
static s32 func_800C778C(func_800C8528_arg0 *arg0);

#define FUNC_800C8528_UNK_2 2
#define FUNC_800C8528_UNK_4 4
#define FUNC_800C8528_UNK_8 8

#define FUNC_800C87C8_UNK_4 4

#define FUNC_800C8E54_FLAG_8000 0x8000
#define FUNC_800C8D0C_UNK2_FLAG_80 0x80
#define FUNC_800C8D0C_UNK3_FLAG_80 0x80

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0xC];
    /** 0x18 */ s32 unk18;
    /** 0x1C */ u8 pad1C[4];
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u32 unk2C;
    /** 0x30 */ u32 unk30[3];
    /** 0x3C */ u32 unk3C[3];
    /** 0x48 */ SVECTOR unk48[3];
    /** 0x60 */ SVECTOR unk60[3];
    /** 0x78 */ VECTOR unk78;
    /** 0x88 */ VECTOR unk88;
    /** 0x98 */ VECTOR unk98;
    /** 0xA8 */ VECTOR unkA8;
    /** 0xB8 */ MATRIX unkB8;
    /** 0xD8 */ MATRIX unkD8;
} func_800C778C_work;

void func_800C7354(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    MATRIX m;
    VECTOR scale;
    s16 scaleValue;
    s32 i;

    skeleton = arg0->mesh->skeleton;
    m = *arg1;
    scaleValue = skeleton->unk002;
    scale.vz = scaleValue;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    joint = skeleton->joints;
    ScaleMatrix(&m, &scale);
    for (i = 0; i < skeleton->count; i++) {
        joint->mtx = m;
        joint++;
    }
}

/**
 * @brief Register a particle effect with a callback from D_800E6658 table.
 *
 * Looks up a callback function pointer from D_800E6658[idx], allocates
 * an entry from D_800FB408, clears initial fields, and stores the
 * source entity pointer.
 *
 * @param a0 Source entity pointer (stored at result offset 0x20).
 * @param idx Index into D_800E6658 callback table.
 */
void func_800C744C(BattleEffectSlot *a0, s32 idx) {
    func_800C744C_entry *entry = func_800B2A84(D_800FB408, D_800E6658[idx]);
    entry->unkC = 0;
    entry->unkE = 0;
    entry->unk20 = a0;
}

/**
 * @brief Initialize D_800FB408 buffer via func_800B2A00 and return it.
 *
 * Calls func_800B2A00 with D_800FB408, D_800FA5F8, size 0x24, and count 0x64.
 *
 * @return Pointer to D_800FB408.
 */
u8 *func_800C749C(void) {
    u8 *buf = D_800FB408;
    func_800B2A00(buf, D_800FA5F8, 0x24, 0x64);
    return buf;
}

static s32 func_800C74E0(func_800C8528_arg0 *arg0) {
    BattleSpritePrim *prim;
    void *head;
    u8 color;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(6);
    prim->frame = arg0->unkC / 5 + 7;
    prim->clutRow[0] = 4;
    prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT0;
    if (arg0->unkC >= 8) {
        color = 128 - (arg0->unkC - 8) * 16;
        prim->colour.b = color;
        prim->colour.g = color;
        prim->colour.r = color;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    head = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    D_800FA5F0 = (s32)head;
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & BATTLE_STATE_UNK001)) {
        arg0->unk10.vx += arg0->unk18;
        arg0->unk18 -= arg0->unk18 >> 3;
        arg0->unk10.vy += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A >> 3;
        arg0->unk10.vz += arg0->unk1C;
        arg0->unk1C -= arg0->unk1C >> 3;
        arg0->unk20 -= 64;
        arg0->unkC++;
        return (arg0->unkC > 14) ? 2 : 0;
    }
    return 0;
}

static void func_800C76CC(BattleEffectSlot *arg0, MATRIX *arg1) {
    func_800BB1B4_arg1 *entry = func_800B3698(sizeof(func_800BB1B4_arg1));
    struct EffectAttachment *attach = arg0->unk078;

    entry->unk18 = 320;
    entry->unk1A = 216;
    entry->unk14 = 0;
    entry->unk16 = 0;
    entry->unk20 = -1;
    entry->unk24 = 0;
    // D_800F085C is a byte cursor reused here as this pointer type.
    entry->unk04 = (func_800BB368_out *)D_800F085C;
    entry->unk1C.word = arg0->unk028.word;
    func_800C7354(attach, arg1);
    D_800FA5F0 = func_800BB1B4(attach->mesh, entry, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800B36B8(sizeof(func_800BB1B4_arg1));
}

static s32 func_800C778C(func_800C8528_arg0 *arg0) {
    func_800C778C_work *w;
    D_800FAD00_Struct *p;
    func_800C71D8_arg1 *curve;
    POLY_G4 *pa;
    s32 i;
    s32 j;
    s32 n;
    POLY_G4 *pb;

    w = func_800B3698(sizeof(func_800C778C_work));
    p = &D_800FAD00;
    if (arg0->unkC < 4) {
        j = -(arg0->unkC << 7);
    } else if (arg0->unkC >= 15) {
        if (arg0->unkC == 15) {
            func_800B3960(&D_800EF2D0[p->unk4], 21, 0, &p->unk10);
            p->unk10.vy -= 80;
        }
        j = (arg0->unkC - 15) * 85 - 0x200;
        if (j > 0) {
            j = 0;
        }
    } else {
        j = -0x200;
    }
    w->unk78.vx = 0;
    w->unk78.vy = 0;
    w->unk78.vz = -ONE;
    w->unk88.vx = p->unk8.vx - p->unk10.vx;
    w->unk88.vy = p->unk8.vy - p->unk10.vy;
    w->unk88.vz = p->unk8.vz - p->unk10.vz;
    i = SquareRoot0(VectorNormal(&w->unk88, &w->unk88));
    func_800C6F88(func_800C6EAC(&w->unk78, &w->unk88, &w->unk98), &w->unkB8, &w->unk98);
    w->unkB8.t[0] = p->unk10.vx;
    w->unkB8.t[1] = p->unk10.vy;
    w->unkB8.t[2] = p->unk10.vz;
    func_800C6F88(j, &w->unkD8, &w->unk88);
    MulMatrix2(&w->unkD8, &w->unkB8);
    CompMatrix(&D_800F02C8, &w->unkB8, &w->unkD8);

    if (arg0->unkC == 0) {
        n = i / 3;
        p->unk18[0].vx = p->unk18[0].vy = p->unk18[0].vz = p->unk18[4].vx = p->unk18[4].vy = p->unk18[4].vz = 0;
        p->unk18[1].vx = -n;
        p->unk18[1].vy = 0;
        p->unk18[1].vz = -i;
        p->unk18[2].vx = 0;
        p->unk18[2].vy = 0;
        p->unk18[2].vz = -(i + n);
        p->unk18[3].vx = n;
        p->unk18[3].vy = 0;
        p->unk18[3].vz = -i;
        curve = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(5, p->unk18, curve->unk0);
        for (i = 0; i < 64; i++) {
            func_800C71D8(5, curve, &p->unk40[i], (i << 12) / 63);
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
    }

    i = arg0->unk18;
    n = i + arg0->unk1A;
    if (n >= 64) {
        n = i + 1;
    }
    if (n < 64) {
        D_800EF2D0[p->unk4].flags |= BATTLE_SLOT_FLAG_UNK200;
        w->unk78.vx = 0;
        w->unk78.vy = 0;
        w->unk78.vz = -ONE;
        w->unk88.vx = p->unk40[n].vx - p->unk40[i].vx;
        w->unk88.vy = 0;
        w->unk88.vz = p->unk40[n].vz - p->unk40[i].vz;
        VectorNormal(&w->unk88, &w->unk88);
        func_800C6F88(func_800C6EAC(&w->unk78, &w->unk88, &w->unk98), &w->unkB8, &w->unk98);
        w->unkB8.t[0] = p->unk40[i].vx;
        w->unkB8.t[1] = 0;
        w->unkB8.t[2] = p->unk40[i].vz;
        CompMatrix(&w->unkD8, &w->unkB8, &w->unkB8);
        func_800C76CC(&D_800EF2D0[p->unk4], &w->unkB8);
    } else {
        D_800EF2D0[p->unk4].flags &= ~BATTLE_SLOT_FLAG_UNK200;
        D_800EF2D0[p->unk4].flags |= arg0->unkE;
    }

    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    pa = (POLY_G4 *)D_800FA5F0;
    w->unk4 = n;
    w->unk0 = i;
    w->unk28 = 0x3A309090;
    w->unk2C = 0x3A286060;
    w->unk78.vx = 0;
    w->unk78.vy = 0;
    w->unk78.vz = -ONE;
    w->unkA8.vx = -ONE;
    w->unkA8.vy = 0;
    w->unkA8.vz = 0;
    w->unk8 = 100;
    pb = pa + 1;
    n = i - 5;
    if (n < 0) {
        n = 0;
    }
    // Counts down because each step reuses the previous step's points and the colours fade from the head of the trail.
    for (j = i; j >= n; j--) {
        w->unk48[0] = w->unk60[0];
        w->unk30[0] = w->unk3C[0];
        w->unk48[1] = w->unk60[1];
        w->unk30[1] = w->unk3C[1];
        w->unk48[2] = w->unk60[2];
        w->unk30[2] = w->unk3C[2];
        w->unk20 = w->unk28;
        w->unk24 = w->unk2C;
        w->unk28 -= 0x71414;
        w->unk2C -= 0x61010;
        if (j < 64) {
            w->unk88.vy = 0;
            if (j - 1 >= 0) {
                w->unk88.vx = p->unk40[j].vx - p->unk40[j - 1].vx;
                w->unk88.vz = p->unk40[j].vz - p->unk40[j - 1].vz;
            } else {
                w->unk88.vx = p->unk40[j + 1].vx - p->unk40[j].vx;
                w->unk88.vz = p->unk40[j + 1].vz - p->unk40[j].vz;
            }
            VectorNormal(&w->unk88, &w->unk88);
            w->unk0 = func_800C6EAC(&w->unk78, &w->unk88, &w->unk98);
            func_800C6F88(w->unk0, &w->unkB8, &w->unk98);
            ApplyMatrixLV(&w->unkB8, &w->unkA8, &w->unk98);
            w->unk60[0] = p->unk40[j];
            w->unk60[1].vx = w->unk60[0].vx + (w->unk8 * w->unk98.vx >> 12);
            w->unk60[1].vy = 0;
            w->unk60[1].vz = w->unk60[0].vz + (w->unk8 * w->unk98.vz >> 12);
            w->unk60[2].vx = w->unk60[0].vx + (-w->unk8 * w->unk98.vx >> 12);
            w->unk60[2].vy = 0;
            w->unk60[2].vz = w->unk60[0].vz + (-w->unk8 * w->unk98.vz >> 12);
            SetRotMatrix(&w->unkD8);
            SetTransMatrix(&w->unkD8);
            gte_ldv3(&w->unk60[0], &w->unk60[1], &w->unk60[2]);
            gte_rtpt();
            gte_stsxy3(&w->unk3C[0], &w->unk3C[1], &w->unk3C[2]);
            gte_avsz3();
            gte_stotz(&w->unk18);
            if (j != i && j != 63) {
                pa->tag = 8 << 24;
                pb->tag = 8 << 24;
                // The colour words carry the primitive code, and the GTE packs each x and y into one word.
                *(u32 *)&pa->r0 = *(u32 *)&pb->r1 = w->unk2C;
                *(u32 *)&pa->r1 = *(u32 *)&pb->r0 = w->unk28;
                *(u32 *)&pa->r2 = *(u32 *)&pb->r3 = w->unk24;
                *(u32 *)&pa->r3 = *(u32 *)&pb->r2 = w->unk20;
                *(u32 *)&pa->x0 = *(u32 *)&pb->x1 = w->unk3C[0];
                *(u32 *)&pa->x2 = *(u32 *)&pb->x3 = w->unk30[0];
                *(u32 *)&pa->x1 = w->unk3C[1];
                *(u32 *)&pa->x3 = w->unk30[1];
                *(u32 *)&pb->x0 = w->unk3C[2];
                *(u32 *)&pb->x2 = w->unk30[2];
                addPrim(&D_800FA5E8->ot[w->unk18 >> 2], pa);
                addPrim(&D_800FA5E8->ot[w->unk18 >> 2], pb);
                pa += 2;
                pb += 2;
            }
        }
    }
    D_800FA5F0 = (s32)pb;
    func_800B36B8(sizeof(func_800C778C_work));
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    arg0->unk18 = w->unk4;
    arg0->unkC++;
    return (arg0->unkC > 30) ? 2 : 0;
}

s32 func_800C8124(func_800C8528_arg0 *arg0) {
    VECTOR dir;
    func_800C8528_arg0 *entry;
    func_800C8528_arg0 *spark;
    s32 speed;
    s32 i;
    D_800FAD00_Struct *p;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    if (arg0->unkC == 0) {
        p = &D_800FAD00;
        p->unk0 = D_800F1A24;
        p->unk4 = D_800F1A2C;
        func_800C6DEC(&D_800EF2D0[p->unk0], &p->unk8);
        func_800B3960(&D_800EF2D0[p->unk4], 21, 0, &p->unk10);
        p->unk10.vy -= 50;
        entry = func_800B2A84(D_800FB408, func_800C778C);
        entry->unkC = 0;
        entry->unkE = D_800EF2D0[p->unk4].flags & BATTLE_SLOT_FLAG_UNK200;
        entry->unk18 = 0;
        entry->unk1A = 3;
        dir.vx = p->unk10.vx - p->unk8.vx;
        dir.vy = p->unk10.vy - p->unk8.vy;
        dir.vz = p->unk10.vz - p->unk8.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 8; i++) {
            spark = func_800B2A84(D_800FB408, func_800C74E0);
            spark->unkC = 0;
            spark->unk10 = p->unk10;
            speed = rand() % 40 + 35;
            spark->unk18 = (speed * dir.vx >> 12) + rand() % 40;
            spark->unk1A = (speed * dir.vy >> 12) + rand() % 40;
            spark->unk1C = (speed * dir.vz >> 12) + rand() % 40;
            spark->unk20 = rand() % 1024 + 2048;
        }
    }
    if (arg0->unkC == 11) {
        p = &D_800FAD00;
        func_800C9424(&D_800EF2D0[p->unk0], 20);
        func_800C48A8(&D_800EF2D0[p->unk4], 1, 0, &p->unk8);
        if (func_800BD2EC() != 0) {
            func_800C9424(&D_800EF2D0[p->unk0], 21);
            func_800C48A8(&D_800EF2D0[p->unk4], 2, 0, &p->unk8);
        }
        func_800BD260();
    }
    arg0->unkC++;
    return (arg0->unkC > 34) ? 2 : 0;
}

static s32 func_800C8528(func_800C8528_arg0 *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s16 frame;
    s16 scaleValue;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = arg0->unk1A;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scaleValue = arg0->unk1C;
    scale.vz = scaleValue;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = func_800C6B1C(arg0->unkE + 8);
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    frame = arg0->unkC;
    if (frame < FUNC_800C8528_UNK_2) {
        prim->depth = 0x1000 - (frame << 11);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (frame >= FUNC_800C8528_UNK_4) {
        prim->depth = (frame - FUNC_800C8528_UNK_4) << 10;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= FUNC_800C8528_UNK_8) {
        return 2;
    }
    return 0;
}

s32 func_800C86B4(func_800C9180_entry *arg0) {
    func_800C8D0C_tag tag;
    BattleEffectSlot *slot;
    BattleSpriteAnim *anim;
    func_800C8528_arg0 *entry;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    slot = arg0->unk18;
    if (slot != NULL) {
        tag = arg0->unk1C;
        anim = arg0->unk20;
        entry = func_800B2A84(D_800FB408, func_800C8528);
        entry->unkC = 0;
        entry->unkE = anim->unk000[0];
        entry->unk10 = arg0->unk10;
        entry->unk18 = slot->facing;
        entry->unk1A = rand() % 4096;
        // Taking the address keeps tag on the stack, which the match needs.
        entry->unk1C = (u32)((((&tag)->bytes.unk2 << 8) & 0x7FFF) * 5) >> 2;
        func_800C4920(0x72, 0x8000, &arg0->unk10);
    }
    return 2;
}

static s32 func_800C87C8(func_800C8528_arg0 *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    BattleSpritePrim *sprite;
    s16 scaleValue;
    s32 size;
    u32 *color;

    scaleValue = arg0->unk1C;
    scale.vy = scaleValue;
    scale.vx = scaleValue;
    scale.vz = arg0->unk20;
    if (arg0->unkC <= 0) {
        rot.vx = 0;
        rot.vy = arg0->unk18;
        rot.vz = arg0->unk1A;
        RotMatrix(&rot, &m);
        m.t[0] = arg0->unk10.vx;
        m.t[1] = arg0->unk10.vy;
        m.t[2] = arg0->unk10.vz;
        ScaleMatrix(&m, &scale);
        scale.vx = 0;
        scale.vy = 0;
        scale.vz = -ONE;
        ApplyMatrixLV(&m, &scale, &scale);
        CompMatrix(&D_800F02C8, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);

        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = func_800C6B1C(5);
        // Writing the word through a pointer is needed for the match.
        color = &prim->unk08.word;
        *color = 0;
        prim->depth = arg0->unkC * 0x555;
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    rot.vx = 0x400;
    rot.vy = 0;
    rot.vz = arg0->unk1A;
    RotMatrix(&rot, &m);
    m.t[0] = arg0->unk10.vx + (scale.vx * 200 >> 12);
    m.t[1] = 0;
    m.t[2] = arg0->unk10.vz + (scale.vz * 200 >> 12);
    scaleValue = arg0->unk1C;
    size = scaleValue + (scaleValue >> 1);
    scale.vz = size;
    scale.vy = size;
    scale.vx = size;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    sprite = func_800B3698(sizeof(BattleSpritePrim));
    sprite->anim = func_800C94B8(31);
    sprite->frame = arg0->unkC;
    sprite->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    D_800FA5F0 = (s32)func_800C9E10(sprite, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= FUNC_800C87C8_UNK_4) {
        return 2;
    }
    return 0;
}

s32 func_800C8A78(func_800C9180_entry *arg0) {
    func_800C8D0C_tag tag;
    BattleEffectSlot *slot;
    func_800C8528_arg0 *entry;
    s32 size;

    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    slot = arg0->unk18;
    if (slot != NULL) {
        tag = arg0->unk1C;
        entry = func_800B2A84(D_800FB408, func_800C87C8);
        entry->unkC = 0;
        entry->unk10 = arg0->unk10;
        entry->unk18 = slot->facing;
        entry->unk1A = rand() % 4096;
        // Taking the address of tag keeps the copy on the stack, which the match needs.
        size = ((&tag)->bytes.unk2 << 8) & 0x7FFF;
        entry->unk1C = size * (rand() % 768 + 1280) >> 12;
        entry->unk20 = rand() % 896 + 1536;
    }
    return 2;
}

s32 func_800C8BD4(func_800C9180_entry *arg0) {
    func_800C8D0C_tag tag;
    BattleSpritePrim *prim;
    s32 angle;
    s32 size;
    s16 scale;
    s32 next;

    tag = arg0->unk1C;
    // Taking the address keeps tag on the stack, which the match needs.
    size = ((&tag)->bytes.unk2 & 0x7F) << 8;
    scale = size;
    angle = arg0->unk10.pad;
    if (angle == 0) {
        angle = size >> 4;
    }
    func_800C96E4(&arg0->unk10, scale, -angle);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(5);
    prim->frame = arg0->unkC;
    prim->angle = tag.bytes.unk1 << 4;
    prim->scale.vx = (tag.bytes.unk2 & FUNC_800C8D0C_UNK2_FLAG_80) ? -ONE : ONE;
    prim->scale.vy = ONE;
    // The original stores flags twice, so the keep-CLUT bit is set in a second write.
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE | BATTLE_SPRITE_FLAG_SCALE;
    prim->clutRow[0] = 17;
    prim->flags |= BATTLE_SPRITE_FLAG_KEEP_CLUT0;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    // Reading the offset as signed tests its top bit the way the original code does.
    next = (s16)prim->nextOffset;
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    arg0->unkC++;
    return (next < 0) ? 2 : 0;
}

s32 func_800C8D0C(func_800C9180_entry *arg0) {
    func_800C8D0C_tag tag;
    BattleSpritePrim *prim;
    void *head;
    s32 angle;
    s32 size;
    s16 scale;
    s32 next;

    tag = arg0->unk1C;
    // Taking the address keeps tag on the stack, which the match needs.
    size = ((&tag)->bytes.unk2 & 0x7F) << 8;
    scale = size;
    angle = arg0->unk10.pad;
    if (angle == 0) {
        angle = size >> 4;
    }
    func_800C96E4(&arg0->unk10, scale, -angle);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk20;
    prim->frame = arg0->unkC;
    prim->angle = tag.bytes.unk1 << 4;
    prim->scale.vx = (tag.bytes.unk2 & FUNC_800C8D0C_UNK2_FLAG_80) ? -ONE : ONE;
    prim->scale.vy = ONE;
    prim->flags = BATTLE_SPRITE_FLAG_ROTATE | BATTLE_SPRITE_FLAG_SCALE;
    if (tag.bytes.unk3 & FUNC_800C8D0C_UNK3_FLAG_80) {
        prim->clutRow[0] = tag.bytes.unk3 & 0x7F;
        prim->flags |= BATTLE_SPRITE_FLAG_KEEP_CLUT0;
    }
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    head = func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    D_800FA5F0 = (s32)head;
    // Reading the offset as signed tests its top bit the way the original code does.
    next = (s16)prim->nextOffset;
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return 0;
    }
    arg0->unkC++;
    return (next < 0) ? 2 : 0;
}

s32 func_800C8E54(func_800C8E54_arg0 *arg0) {
    BattleEffectSlot *slot;
    SVECTOR vec;
    func_800C8E54_entry *entry;

    switch (arg0->unkE) {
    case 1:
        slot = arg0->unk10.slot;
        func_800C6DEC(slot, &vec);
        vec.pad = slot->unk026 * 125 >> 8;
        break;
    case 2:
        slot = NULL;
        vec = arg0->unk10.sv;
        vec.pad = 0;
        break;
    case 3:
        slot = arg0->unk10.slot;
        func_800B3960(slot, arg0->unk18.word.unk18, arg0->unk18.word.unk1A & ~FUNC_800C8E54_FLAG_8000, &vec);
        // The signed read of the flag bit is needed for the match.
        if ((s16)arg0->unk18.word.unk1A < 0) {
            vec.vy = 0;
        }
        vec.pad = 0;
        break;
    case 4:
        slot = arg0->unk18.slot;
        ApplyMatrixSV(&slot->mtx, &arg0->unk10.sv, &vec);
        vec.vx += slot->mtx.t[0];
        vec.vy += slot->mtx.t[1];
        vec.vz += slot->mtx.t[2];
        vec.pad = 0;
        break;
    }
    // The original has no default case, so any other value stores an unset slot and vec.
    entry = func_800B2A84(D_800FB408, D_800EC96C[arg0->unk20[3]]);
    entry->unkC = 0;
    entry->unk10 = vec;
    entry->unk18 = slot;
    entry->unk1C = arg0->unk1C;
    entry->unk20 = arg0->unk20;
    return 2;
}

void func_800C9014(BattleEffectSlot *arg0, SVECTOR *arg1, func_800C90D0_arg3 *arg2) {
    BattleSpriteAnim *anim;
    func_800C9014_entry *entry;

    anim = D_800EBF24[arg2->byte];
    entry = func_800B2A84(D_800FB408, D_800EC980[anim->flag]);
    entry->unkC = 0;
    entry->unkE = 4;
    entry->unk10 = *arg1;
    entry->unk18 = arg0;
    entry->unk1C = arg2->word;
    entry->unk20 = anim;
}

void func_800C90D0(BattleEffectSlot *arg0, s16 arg1, s16 arg2, func_800C90D0_arg3 *arg3) {
    BattleSpriteAnim *anim;
    func_800C90D0_entry *entry;

    anim = D_800EBF24[arg3->byte];
    entry = func_800B2A84(D_800FB408, D_800EC980[anim->flag]);
    entry->unkC = 0;
    entry->unkE = 3;
    entry->unk10 = arg0;
    entry->unk18 = arg1;
    entry->unk1A = arg2;
    entry->unk1C = arg3->word;
    entry->unk20 = anim;
}

void func_800C9180(SVECTOR *arg0, func_800C90D0_arg3 *arg1) {
    BattleSpriteAnim *anim;
    func_800C9180_entry *entry;

    anim = D_800EBF24[arg1->byte];
    entry = func_800B2A84(D_800FB408, D_800EC980[anim->flag]);
    entry->unkC = 0;
    entry->unkE = 2;
    entry->unk10 = *arg0;
    entry->unk1C.word = arg1->word;
    entry->unk20 = anim;
}

void func_800C922C(BattleEffectSlot *arg0, func_800C90D0_arg3 *arg1) {
    BattleSpriteAnim *anim;
    func_800C922C_entry *entry;

    anim = D_800EBF24[arg1->byte];
    entry = func_800B2A84(D_800FB408, D_800EC980[anim->flag]);
    entry->unkC = 0;
    entry->unkE = 1;
    entry->unk10 = arg0;
    entry->unk1C = arg1->word;
    entry->unk20 = anim;
}

void func_800C92BC(BattleEffectSlot *arg0, s16 arg1, s16 arg2, u32 arg3, s32 arg4) {
    BattleSpriteAnim *anim;
    func_800C90D0_entry *entry;
    func_800C9374_arg2 tag;

    tag.unk0 = arg4;
    tag.unk1 = 0;
    tag.unk2 = arg3 >> 8;
    tag.unk3 = 0;
    anim = D_800EBF24[arg4];
    entry = func_800B2A84(D_800FB408, D_800EC980[anim->flag]);
    entry->unkC = 0;
    entry->unk10 = arg0;
    entry->unkE = 3;
    entry->unk18 = arg1;
    entry->unk1A = arg2;
    entry->unk20 = anim;
    // The cast is needed for the match: it makes gcc keep the bytes in memory.
    entry->unk1C = *(s32 *)&tag;
}

void func_800C9374(SVECTOR *arg0, u32 arg1, s32 arg2) {
    BattleSpriteAnim *anim;
    func_800C9374_entry *entry;
    func_800C9374_arg2 tag;

    tag.unk0 = arg2;
    tag.unk1 = 0;
    tag.unk2 = arg1 >> 8;
    tag.unk3 = 0;
    anim = D_800EBF24[arg2];
    entry = func_800B2A84(D_800FB408, D_800EC980[anim->flag]);
    entry->unkC = 0;
    entry->unkE = 2;
    entry->unk10 = *arg0;
    entry->unk20 = anim;
    // The cast is needed for the match: it makes gcc keep the bytes in memory.
    entry->unk1C = *(s32 *)&tag;
}

void func_800C9424(BattleEffectSlot *arg0, s32 arg1) {
    BattleSpriteAnim *anim;
    func_800C9424_entry *entry;
    func_800C9424_arg3 arg3;

    arg3.unk0 = arg1;
    arg3.unk1 = 0;
    arg3.unk2 = 0x10;
    arg3.unk3 = 0;
    anim = D_800EBF24[arg1];
    entry = func_800B2A84(D_800FB408, D_800EC980[anim->flag]);
    entry->unkC = 0;
    entry->unk10 = arg0;
    entry->unkE = 1;
    entry->unk20 = anim;
    // The cast is needed for the match: it makes gcc keep the bytes in memory.
    entry->unk1C = *(s32 *)&arg3;
}

/**
 * @brief Look up a pointer from D_800EBF24 array with fallback.
 *
 * Loads the entry at D_800EBF24[index]. If the entry's flag byte is
 * non-zero, returns D_800EBF24[0] as fallback.
 *
 * @param index Array index.
 * @return Entry from D_800EBF24[index] or D_800EBF24[0] on fallback.
 */
BattleSpriteAnim *func_800C94B8(s32 index) {
    BattleSpriteAnim *entry = D_800EBF24[index];

    if (entry->flag == 0)
        return entry;

    return D_800EBF24[0];
}

s32 func_800C94EC(BattleEffectSlot *arg0, s32 arg1, s32 arg2, BattleSpriteAnim *arg3) {
    SVECTOR vec;
    D_800EC93C_entry *entry;
    MATRIX *m;
    BattleSpritePrim *prim;
    s16 angle;
    s16 next;

    func_800B3960(arg0, FUNC_800B3960_UNK_F0, FUNC_800B3960_ARG2_UNK1000, &vec);
    entry = &D_800EC93C[arg1];
    angle = (arg0->unk026 * 125) >> 8;
    vec.pad = angle;
    m = func_800C96E4(&vec, entry->unk6, -angle);
    m->t[0] += entry->unk0;
    m->t[1] += entry->unk2;
    SetTransMatrix(m);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg3;
    prim->frame = arg2;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    // D_800FA5F0 stays an s32 because other battle code adds byte counts to it and subtracts it from an address.
    D_800FA5F0 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_800FA5F0);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        return arg2;
    }
    // Reading the offset as signed tests its top bit the way the original code does.
    next = (s16)prim->nextOffset;
    if (next < 0) {
        return 0;
    }
    return arg2 + 1;
}

s32 func_800C9628(struct BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    BattleSpriteAnim *anim;
    s32 index;
    s32 flag;

    switch (arg1) {
    case 5:
        index = 1;
        break;
    case 6:
        index = 2;
        break;
    case 7:
        index = 3;
        break;
    case 8:
        index = 4;
        break;
    case 12:
        index = 5;
        break;
    default:
        index = 0;
        break;
    }
    anim = D_800EC924[index];
    flag = anim->flag;
    if (flag >= 0) {
        flag = D_800EC994[flag](arg0, index, arg2, anim);
    }
    return flag;
}

MATRIX *func_800C96E4(SVECTOR *pos, s32 scale, s32 arg2) {
    MATRIX *m = &D_800EC99C;
    VECTOR vec;
    s32 flag;

    /* The diagonal stores go in this order for the match. */
    m->m[2][2] = scale;
    m->m[1][1] = scale;
    m->m[0][0] = scale;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    RotTrans(pos, (VECTOR *)m->t, &flag);
    VectorNormal((VECTOR *)m->t, &vec);
    m->t[0] += vec.vx * arg2 >> 12;
    m->t[1] += vec.vy * arg2 >> 12;
    m->t[2] += vec.vz * arg2 >> 12;
    SetRotMatrix(m);
    SetTransMatrix(m);
    return m;
}

/**
 * @brief Emit one POLY_FT4 per sprite of the frame @p prim holds.
 *
 * Each sprite's own rotation, scale and position are composed onto the set's
 * matrix on the GTE, its corners projected, and the packet filled in between
 * the GTE ops. The set's depth comes from its first sprite: until that one
 * projects @p otShift is the shift from the averaged Z to the OT index, and
 * afterwards it holds the index itself. A sprite the GTE flags as out of
 * range is skipped, and a set drawn additively gets its draw-mode packet
 * linked with the first sprite.
 *
 * @param prim    The packet @ref func_800C9E10 prepared.
 * @param ot      Ordering table.
 * @param otShift Shift from depth to OT index, then the index (see above).
 * @param head    Prim buffer cursor.
 * @return The cursor past the packets emitted.
 *
 * @note The draw-mode packet is reached through @c next before @c tp takes
 *       it: that copy is what keeps @c tp in a0 while the OT slot takes a1.
 *       The depth test is spelled with the known-depth case first so the
 *       plain link is one block.
 */
static void *func_800C97E4(BattleSpritePrim *prim, u32 *ot, s32 otShift, void *head) {
    POLY_FT4 *p = head;
    POLY_FT4 *next;
    BattleSprite *sprite = prim->sprites;
    s32 count = prim->spriteCount;
    s32 i;
    s32 flags;
    s32 value; /* angle, then each scale: one local, the target keeps all three in s0 */
    s32 w;
    s32 h;
    s32 uv;
    u32 shade;
    DR_MODE *tp;

    for (i = 0; i < count; i++, sprite++) {
        prim->m.m[2][1] = 0;
        prim->m.m[2][0] = 0;
        prim->m.m[1][2] = 0;
        prim->m.m[1][0] = 0;
        prim->m.m[0][2] = 0;
        prim->m.m[0][1] = 0;
        prim->m.m[2][2] = ONE;
        flags = sprite->flags;
        if (flags & BATTLE_SPRITE_TRANSFORMED) {
            value = sprite->angle;
            if (value == 0) {
                prim->cos = ONE;
                prim->sin = 0;
                prim->lastAngle = 0;
            } else if (value != prim->lastAngle) {
                prim->cos = rcos(value);
                prim->sin = rsin(value);
                prim->lastAngle = value;
            }
            value = sprite->scaleX;
            prim->m.m[0][0] = prim->cos * value >> 12;
            prim->m.m[1][0] = prim->sin * value >> 12;
            value = sprite->scaleY;
            prim->m.m[0][1] = -prim->sin * value >> 12;
            prim->m.m[1][1] = prim->cos * value >> 12;
        } else {
            prim->m.m[1][1] = ONE;
            prim->m.m[0][0] = ONE;
        }
        w = sprite->w;
        h = sprite->h;
        prim->corners[2].vx = -(w << 3);
        prim->corners[0].vx = -(w << 3);
        prim->corners[3].vx = w << 3;
        prim->corners[1].vx = w << 3;
        prim->corners[1].vy = -(h << 3);
        prim->corners[0].vy = -(h << 3);
        prim->corners[3].vy = h << 3;
        prim->corners[2].vy = h << 3;
        prim->m.t[0] = (sprite->x << 4) + (w << 3);
        prim->m.t[1] = (sprite->y << 4) + (h << 3);
        prim->m.t[2] = 0;
        /* m = mtx * m, a column at a time, with the packet filled in the GTE's shadow. */
        gte_SetRotMatrix(&prim->mtx);
        gte_ldclmv(&prim->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        /* One word each: w, shade, h, code and u, v, clut are laid out as the packet's. */
        *(u32 *)&p->r0 = *(u32 *)&sprite->w;
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&prim->m.m[0][0]);
        gte_ldclmv(&prim->m.m[0][1]);
        gte_rtir();
        p->r0 = p->b0 = p->g0;
        shade = p->r0 * prim->colour.r;
        p->r0 = shade >> 7;
        gte_stclmv(&prim->m.m[0][1]);
        gte_ldclmv(&prim->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        shade = p->g0 * prim->colour.g;
        p->g0 = shade >> 7;
        gte_stclmv(&prim->m.m[0][2]);
        gte_SetTransMatrix(&prim->mtx);
        gte_ldlv0(prim->m.t);
        gte_rt();
        p->v1 = sprite->v;
        shade = p->b0 * prim->colour.b;
        p->b0 = shade >> 7;
        gte_stlvnl(prim->m.t);
        gte_SetRotMatrix(&prim->m);
        gte_SetTransMatrix(&prim->m);
        gte_ldv3(&prim->corners[0], &prim->corners[1], &prim->corners[2]);
        gte_rtpt();
        uv = sprite->u + w - prim->uvInset;
        if (uv > BATTLE_SPRITE_UV_MAX) {
            uv = BATTLE_SPRITE_UV_MAX;
        }
        p->u3 = uv;
        p->u1 = uv;
        /* The row select is the flag word's top nibble, unsigned. */
        p->clut += getClut(0, prim->clutRow[(u16)flags >> BATTLE_SPRITE_CLUT_ROW_SHIFT]);
        gte_stflg(&prim->gteFlag);
        if (!(prim->gteFlag & BATTLE_SPRITE_GTE_OUT_OF_RANGE)) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&prim->corners[3]);
            gte_rtps();
            uv = sprite->v + h - prim->uvInset;
            if (uv > BATTLE_SPRITE_UV_MAX) {
                uv = BATTLE_SPRITE_UV_MAX;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            if (prim->otz >= 0) {
                addPrim(&ot[otShift], p);
                p++;
            } else {
                gte_avsz4();
                gte_stotz(&prim->otz);
                otShift = prim->otz >> otShift;
                if (prim->flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                    next = p + 1;
                    setlen(next, 1);
                    tp = (DR_MODE *)next;
                    next = (POLY_FT4 *)(tp + 1);
                    tp->code[0] = BATTLE_SPRITE_ADDITIVE_MODE;
                    addPrim(&ot[otShift], tp);
                    addPrim(&ot[otShift], p);
                    p = next;
                } else {
                    addPrim(&ot[otShift], p);
                    p++;
                }
            }
        }
    }
    return p;
}

/**
 * @brief Draw one frame of a sprite animation.
 *
 * Resolves the frame out of the animation, carries the frame's flag bit into
 * the packet, takes the GTE's current rotation and translation as the base
 * matrix and rolls and scales it as the flags ask, applies the animation's
 * default CLUT rows, then hands the packet to the emitter.
 *
 * @param prim    Packet the caller filled (see @ref BattleSpritePrim).
 * @param ot      Ordering table the sprites are linked into.
 * @param otShift Shift from the set's averaged depth to its OT index.
 * @param head    Prim buffer cursor.
 * @return The cursor past the sprites emitted.
 */
void *func_800C9E10(BattleSpritePrim *prim, u32 *ot, s32 otShift, void *head) {
    BattleSpriteAnim *anim = prim->anim;
    u16 *offsets = anim->offsets;
    u8 *frame;

    prim->frameCount = anim->frameCount;
    /* Frames are byte offsets into the table; each starts with its count. */
    frame = (u8 *)anim + offsets[prim->frame];
    /* A byte cursor bumped past the count word; re-reading it through the
     * field (not frame + 4) is what the codegen wants. */
    prim->sprites = (BattleSprite *)frame;
    prim->spriteCount = *(s32 *)frame;
    prim->sprites = (BattleSprite *)((s32 *)prim->sprites + 1);
    prim->nextOffset = offsets[prim->frame + 1];
    if (prim->spriteCount < 0) {
        prim->spriteCount &= ~BATTLE_SPRITE_COUNT_FLAG;
        prim->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
    }
    prim->corners[3].vz = 0;
    prim->corners[2].vz = 0;
    prim->corners[1].vz = 0;
    prim->corners[0].vz = 0;
    gte_ReadRotMatrix(&prim->mtx);
    if (prim->flags & BATTLE_SPRITE_FLAG_ROTATE) {
        RotMatrixZ(prim->angle - D_800F02A0, &prim->mtx);
    } else if (!(prim->flags & BATTLE_SPRITE_FLAG_NO_ROLL)) {
        RotMatrixZ(-D_800F02A0, &prim->mtx);
    }
    if (prim->flags & BATTLE_SPRITE_FLAG_SCALE) {
        prim->scale.vz = ONE;
        ScaleMatrixL(&prim->mtx, &prim->scale);
    }
    if (!(prim->flags & BATTLE_SPRITE_FLAG_COLOUR)) {
        /* One word: the reset does not touch the four channels separately. */
        *(u32 *)&prim->colour = BATTLE_SPRITE_COLOUR_DEFAULT;
    }
    if (!(prim->flags & BATTLE_SPRITE_FLAG_KEEP_CLUT0)) {
        prim->clutRow[0] = anim->clutRow[0];
    }
    if (!(prim->flags & BATTLE_SPRITE_FLAG_KEEP_CLUT1)) {
        prim->clutRow[1] = anim->clutRow[1];
    }
    if (!(prim->flags & BATTLE_SPRITE_FLAG_KEEP_CLUT2)) {
        prim->clutRow[2] = anim->clutRow[2];
    }
    if (!(prim->flags & BATTLE_SPRITE_FLAG_KEEP_CLUT3)) {
        prim->clutRow[3] = anim->clutRow[3];
    }
    if (prim->flags & BATTLE_SPRITE_FLAG_UV_INSET) {
        prim->uvInset = 1;
    } else {
        prim->uvInset = 0;
    }
    prim->cos = ONE;
    prim->lastAngle = 0;
    prim->sin = 0;
    prim->otz = -1;
    return func_800C97E4(prim, ot, otShift, head);
}
