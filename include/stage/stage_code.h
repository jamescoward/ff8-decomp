#ifndef STAGE_STAGE_CODE_H
#define STAGE_STAGE_CODE_H

/**
 * The code of the battle stages that work like stage 6. What differs is defined by a stage's source file
 * before it includes this: STAGE_D_800EF7F0, the value for D_800EF7F0, and in some stages
 * STAGE_FUNC_8013E53C, the storage class and type of a function the others don't have. A stage that
 * defines STAGE_HAS_D_8013E9A0 keeps its texture's CLUT in memory, and one that defines
 * STAGE_OWN_FUNC_8013E540 has its own C for that function, after the include. The names are stage
 * 6's, and stage 8's for func_8013E53C: another stage's symbols file has them at that stage's own
 * addresses.
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object17.h"
#include "item.h"
#include "psxsdk/libgte.h"
#include "stage/stage_006.h"

#define STAGE_PART_COUNT 4
#define FUNC_8013E2E0_ROTATING_PART 3

/** The stage's model: byte offsets from its start. A part with no data starts where the next does. */
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 parts[STAGE_PART_COUNT];
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 tim;
    /** 0x1C */ u32 end;
} func_8013E0BC_arg0;

/** The stage's texture up to its CLUT, with the TIM's headers as one. Tim's nested sections don't match. */
typedef struct {
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ u16 clut[1];
} func_8013E000_tim;

/** One part of the model, with byte offsets from the part's start. */
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 skeleton;
    /** 0x08 */ u32 parts;
    /** 0x0C */ u32 unkC;
} func_8013E0BC_part;

/** An EffectAttachment without its unk00C, which has to be a field of its own in func_8013E0BC_entry for the match. */
typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 pad2[2];
    /** 0x04 */ struct EffectMesh *unk4;
    /** 0x08 */ struct EffectMesh *unk8;
} func_8013E0BC_attachment;

/** How this file sees an entry of D_800EF738 (BattleTint): the drawn model of a stage's part. */
typedef struct {
    /** 0x00 */ u32 unk0 : 8;
    /** 0x01 */ u32 unk1_0 : 1;
    /** 0x01 */ u32 unk1_1 : 1;
    /** 0x01 */ u32 unk1_2 : 1;
    /** 0x01 */ u32 unk1_3 : 5;
    /** 0x02 */ u32 level : 16;
    /** 0x04 */ struct EffectMesh mesh;
    /** 0x14 */ func_8013E0BC_attachment unk14;
    /** 0x20 */ struct EffectAttachment_unk00C unk20;
    /** 0x28 */ CVECTOR tint;
} func_8013E0BC_entry;

#define FUNC_8013E0BC_ENTRIES ((func_8013E0BC_entry *)D_800EF738)
#define FUNC_8013E0BC_ATTACHMENT(i) ((struct EffectAttachment *)&FUNC_8013E0BC_ENTRIES[i].unk14)

typedef struct {
    /** 0x00 */ SVECTOR rot;
    /** 0x08 */ MATRIX mtx;
    /** 0x28 */ func_800BB1B4_arg1 unk28;
} func_8013E2E0_work;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_8013E594_entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
#ifdef STAGE_HAS_FUNC_8013E620
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
#endif
} func_8013E540_arg0;

static void func_8013E0BC(func_8013E0BC_arg0 *arg0);
static void func_8013E270(u8 *arg0);
static void func_8013E2BC(func_8013E0BC_arg0 *arg0);
static void func_8013E2E0(void);
#ifdef STAGE_FUNC_8013E53C
STAGE_FUNC_8013E53C func_8013E53C(s32 arg0);
#endif
static s32 func_8013E540(func_8013E540_arg0 *arg0);
#ifdef STAGE_HAS_FUNC_8013E620
static s32 func_8013E620(func_8013E540_arg0 *arg0);
#endif

extern CVECTOR D_8013E58C;
extern CVECTOR D_8013E590;
extern D_8013E594_entry D_8013E594[STAGE_PART_COUNT];
extern s32 D_8013E5B4;
extern func_8013E540_arg0 D_8013E5B8;
extern func_800B2A38_arg0 D_8013E5C8;
extern u8 D_8013E5D8[];
extern func_8013E0BC_arg0 D_8013F37C;
extern u16 *D_800EF7EC;
extern s16 D_800EF7F0;
#ifdef STAGE_HAS_D_8013E9A0
extern u16 *D_8013E9A0;
#endif

void *func_8013E000(s32 arg0) {
    func_8013E540_arg0 *node;

    switch (arg0) {
    case 0:
        func_8013E0BC(&D_8013F37C);
        return NULL;
    case 1:
        func_8013E2BC(&D_8013F37C);
#ifdef STAGE_HAS_D_8013E9A0
        // The texture's CLUT and what follows it, 16 rows of 256 colours, stay in memory.
        D_8013E9A0 = ((func_8013E000_tim *)((u8 *)&D_8013F37C + D_8013F37C.tim))->clut;
        func_800B91B4((s32)(D_8013E9A0 + 256 * 16));
#endif
        return NULL;
    case 2:
        func_800B2A00(&D_8013E5C8, &D_8013E5B8, sizeof(D_8013E5B8), 1);
#ifdef STAGE_HAS_FUNC_8013E620
        if (g_battleConfig.battleSceneId != 1000 && g_battleConfig.battleSceneId != 136) {
            node = func_800B2A84(&D_8013E5C8, func_8013E540);
        } else {
            func_800D3090(0, 0);
            func_800D3090(2, 0);
            node = func_800B2A84(&D_8013E5C8, func_8013E620);
        }
#else
        node = func_800B2A84(&D_8013E5C8, func_8013E540);
#endif
        node->unkC = 0;
        func_8013E270(D_8013E5D8);
        return &D_8013E5C8;
    }
    // Any other value returns whatever $v0 holds; the caller that passes 3 ignores it.
}

static void func_8013E0BC(func_8013E0BC_arg0 *arg0) {
    func_8013E0BC_part *part;
    s32 i;

    for (i = 0; i < STAGE_PART_COUNT; i++) {
        if ((u8 *)arg0 + arg0->parts[i + 1] != (u8 *)arg0 + arg0->parts[i]) {
            part = (func_8013E0BC_part *)((u8 *)arg0 + arg0->parts[i]);
            FUNC_8013E0BC_ENTRIES[i].mesh.skeleton = (void *)((u8 *)part + part->skeleton);
            FUNC_8013E0BC_ENTRIES[i].mesh.parts = (void *)((u8 *)part + part->parts);
            FUNC_8013E0BC_ENTRIES[i].mesh.unk008 = (void *)((u8 *)part + part->unkC);
            func_800B9174(FUNC_8013E0BC_ENTRIES[i].mesh.unk008);
            FUNC_8013E0BC_ENTRIES[i].unk1_0 = 1;
            FUNC_8013E0BC_ENTRIES[i].unk1_1 = 1;
            FUNC_8013E0BC_ENTRIES[i].unk1_2 = 1;
            func_800BCF6C(FUNC_8013E0BC_ATTACHMENT(i), &FUNC_8013E0BC_ENTRIES[i].unk20, 0);
        } else {
            FUNC_8013E0BC_ENTRIES[i].unk1_0 = 0;
            FUNC_8013E0BC_ENTRIES[i].unk1_1 = 0;
            FUNC_8013E0BC_ENTRIES[i].unk1_2 = 0;
        }
    }
    D_800EF7F0 = STAGE_D_800EF7F0;
    D_800EF7EC = (u16 *)((u8 *)arg0 + arg0->unk14);
    if ((u8 *)arg0 + arg0->tim == (u8 *)arg0 + arg0->unk14) {
        D_800EF7EC = NULL;
    }
    D_800E3D10 = D_8013E58C;
    D_800E3E80 = D_8013E590;
    D_800E3E80.cd = 50;
    func_800B91B4((s32)((u8 *)arg0 + arg0->tim));
}

static void func_8013E270(u8 *arg0) {
    D_800F0290[0] = D_800ED148.unkCDE[func_80023D04() & 1];
    func_800C3BBC(arg0);
}

static void func_8013E2BC(func_8013E0BC_arg0 *arg0) {
    func_800BB084((u8 *)arg0 + arg0->tim);
}

static void func_8013E2E0(void) {
    func_8013E2E0_work *work;
    s32 i;

    work = func_800B3698(sizeof(func_8013E2E0_work));
    work->unk28.unk18 = 320;
    work->unk28.unk1A = 216;
    work->unk28.unk14 = 0;
    work->unk28.unk16 = 0;
    work->unk28.unk20 = -1;
    work->unk28.unk04 = (func_800BB368_out *)D_800F085C;
    work->unk28.unk10 = D_800FA4FC;
    for (i = 0; i < STAGE_PART_COUNT; i++) {
        if (!(D_800EF734 & D_800EF734_FLAG_4)) {
            if (func_800BCA3C(FUNC_8013E0BC_ATTACHMENT(i), &FUNC_8013E0BC_ENTRIES[i].unk20) != 0) {
                func_800BCF6C(FUNC_8013E0BC_ATTACHMENT(i), &FUNC_8013E0BC_ENTRIES[i].unk20, 0);
            }
        }
        if (i != FUNC_8013E2E0_ROTATING_PART) {
            func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &D_800F02C8);
        } else {
            work->rot.vx = work->rot.vz = 0;
            work->rot.vy = D_8013E5B4 >> 3;
            RotMatrixYXZ(&work->rot, &work->mtx);
            MulMatrix2(&D_800F02C8, &work->mtx);
            work->mtx.t[0] = D_800F02C8.t[0];
            work->mtx.t[1] = D_800F02C8.t[1];
            work->mtx.t[2] = D_800F02C8.t[2];
            func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &work->mtx);
            if (!(D_800EF734 & D_800EF734_FLAG_1)) {
                D_8013E5B4 += D_800EF7F0;
            }
        }
        // Two ifs, because the compiler merges the bits into one test when they are joined with &&.
        if (FUNC_8013E0BC_ENTRIES[i].unk1_0) {
            if (FUNC_8013E0BC_ENTRIES[i].unk1_1) {
                work->unk28.unk1C.cv = FUNC_8013E0BC_ENTRIES[i].tint;
                work->unk28.unk24 = FUNC_8013E0BC_ENTRIES[i].level;
                D_800FA5F0 = func_800BB1B4(&FUNC_8013E0BC_ENTRIES[i].mesh, &work->unk28,
                                           &D_800FA5E8->unk0000[D_8013E594[i].unk0], D_8013E594[i].unk4, D_800FA5F0);
            }
        }
    }
    func_800B36B8(sizeof(func_8013E2E0_work));
}

#ifdef STAGE_FUNC_8013E53C
STAGE_FUNC_8013E53C func_8013E53C(s32 arg0) {
    if (!(D_800EF734 & D_800EF734_FLAG_2)) {
        func_800C599C(D_800EF7EC, arg0);
    }
}
#endif

#ifndef STAGE_OWN_FUNC_8013E540
static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
#ifdef STAGE_FUNC_8013E53C
        func_8013E53C(0);
#endif
        func_8013E2E0();
        break;
    }
    return 0;
}
#endif

#endif
