#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "item.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "stage/stage.h"
#include "stage/stage_142.h"

#define FUNC_8013E404_ROTATING_PART 3
#define FUNC_8013E7B4_FRAMES 5
#define D_8013F038_SIZE 0x400

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 tpage;
    /** 0x08 */ u32 code;
    /** 0x0C */ s16 x0;
    /** 0x0E */ s16 y0;
    /** 0x10 */ u8 u0;
    /** 0x11 */ u8 v0;
    /** 0x12 */ u16 clut;
    /** 0x14 */ s16 w;
    /** 0x16 */ s16 h;
} func_8013E9E8_sprite;

static void func_8013E1E0(func_8013E0BC_arg0 *arg0);
static void func_8013E394(u8 *arg0);
static void func_8013E3E0(func_8013E0BC_arg0 *arg0);
static void func_8013E404(void);
static void func_8013E664(s32 arg0, s32 arg1, s16 arg2);
static void func_8013E7B4(void);
static void func_8013E8B4(s32 arg0);
static void func_8013E9E8(void);
static void func_8013EACC(s32 arg0);
static s32 func_8013EBD4(func_8013E540_arg0 *arg0);

extern CVECTOR *D_8013EF78[];
extern CVECTOR *D_8013EF80[];
extern s16 *D_8013EF88[];
extern u16 D_8013EF90[];
extern u8 *D_8013EF94[];
extern CVECTOR D_8013EF9C;
extern CVECTOR D_8013EFA0;
extern s32 D_8013EFA4;
extern D_8013E594_entry D_8013EFA8[STAGE_PART_COUNT];
extern s32 D_8013EFC8;
extern RECT D_8013EFCC;
extern CVECTOR D_8013EFD4;
extern s32 D_8013EFD8;
extern s32 D_8013EFDC;
extern s32 D_8013EFE0;
extern s32 D_8013EFE4;
extern s32 D_8013EFF0;
extern s32 D_8013EFF4;
extern s32 D_8013EFF8;
extern func_8013E540_arg0 D_8013F008;
extern func_800B2A38_arg0 D_8013F018;
extern u16 *D_8013F028;
extern s16 D_8013F02C;
extern u8 D_8013F038[][D_8013F038_SIZE];
extern u8 *D_8013F838;
extern u8 D_8013F83C[];
extern func_8013E0BC_arg0 D_8013F980;
extern u8 *D_800EF7EC;
extern s16 D_800EF7F0;

void *func_8013E000(s32 arg0) {
    func_8013E540_arg0 *node;
    s32 i;

    switch (arg0) {
    case 0:
        func_8013E1E0(&D_8013F980);
        return NULL;
    case 1:
        func_8013E3E0(&D_8013F980);
        D_8013F028 = (u16 *)((u8 *)&D_8013F980.unk14 + D_8013F980.tim);
        func_800B91B4((s32)((u8 *)&D_8013F980 + 0x7000));
        return NULL;
    case 2:
        func_800B2A00(&D_8013F018, &D_8013F008, sizeof(D_8013F008), 1);
        node = func_800B2A84(&D_8013F018, func_8013EBD4);
        node->unkC = 0;
        func_8013E394(D_8013F83C);
        return &D_8013F018;
    case 3:
        for (i = 3; i < D_800EF2D0_COUNT; i++) {
            if ((D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) && D_800EF2D0[i].unk4 == 140) {
                D_8013EFA4 = ((D_800ED148.entities[i].currentHp << 12) / D_800ED148.entities[i].maxHp + 511) & 0xFE00;
                break;
            }
        }
        break;
    case 100:
        func_8013E8B4(2);
        break;
    case 101:
        func_8013E8B4(1);
        break;
    case 102:
        func_8013EACC(2);
        break;
    case 103:
        func_8013EACC(1);
        break;
    }
    // The other values return whatever $v0 holds; their callers ignore it.
}

static void func_8013E1E0(func_8013E0BC_arg0 *arg0) {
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
    D_800EF7F0 = 8;
    D_800EF7EC = (u8 *)arg0 + arg0->unk14;
    if ((u8 *)arg0 + arg0->tim == (u8 *)arg0 + arg0->unk14) {
        D_800EF7EC = NULL;
    }
    D_800E3D10 = D_8013EF9C;
    D_800E3E80 = D_8013EFA0;
    D_800E3E80.cd = 50;
    func_800B91B4((s32)((u8 *)arg0 + arg0->tim));
}

static void func_8013E394(u8 *arg0) {
    D_800F0290[0] = D_800ED148.unkCDE[func_80023D04() & 1];
    func_800C3BBC(arg0);
}

static void func_8013E3E0(func_8013E0BC_arg0 *arg0) {
    func_800BB084((u8 *)arg0 + arg0->tim);
}

static void func_8013E404(void) {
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
        if (i != FUNC_8013E404_ROTATING_PART) {
            func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &D_800F02C8);
        } else {
            work->rot.vx = work->rot.vz = 0;
            work->rot.vy = D_8013EFC8 >> 3;
            RotMatrixYXZ(&work->rot, &work->mtx);
            MulMatrix2(&D_800F02C8, &work->mtx);
            work->mtx.t[0] = D_800F02C8.t[0];
            work->mtx.t[1] = D_800F02C8.t[1];
            work->mtx.t[2] = D_800F02C8.t[2];
            func_800BD1B4(FUNC_8013E0BC_ATTACHMENT(i), &work->mtx);
            if (!(D_800EF734 & D_800EF734_FLAG_1)) {
                D_8013EFC8 += D_800EF7F0;
            }
        }
        // Two ifs, because the compiler merges the bits into one test when they are joined with &&.
        if (FUNC_8013E0BC_ENTRIES[i].unk1_0) {
            if (FUNC_8013E0BC_ENTRIES[i].unk1_1) {
                work->unk28.unk1C.cv = FUNC_8013E0BC_ENTRIES[i].tint;
                work->unk28.unk24 = FUNC_8013E0BC_ENTRIES[i].level;
                D_800FA5F0 = func_800BB1B4(&FUNC_8013E0BC_ENTRIES[i].mesh, &work->unk28,
                                           &D_800FA5E8->unk0000[D_8013EFA8[i].unk0], D_8013EFA8[i].unk4, D_800FA5F0);
            }
        }
    }
    func_800B36B8(sizeof(func_8013E2E0_work));
}

static void func_8013E664(s32 arg0, s32 arg1, s16 arg2) {
    TILE *tile;

    func_800BB024(&D_8013EFCC, D_8013F028);
    tile = (TILE *)func_800C6AA4((P_TAG *)&D_800FA5E8->unk4064[264], &D_800FA508[D_800E3F78 ^ 1].clip, (func_800C6AA4_arg2 *)D_8013F838);
    D_8013F838 = (u8 *)tile;
    tile->tag = 0x03000000;
    DpqColor(&D_8013EFD4, arg0, (CVECTOR *)&tile->r0);
    setcode(tile, 0x62);
    tile->x0 = 1;
    tile->y0 = 0;
    tile->w = 255;
    tile->h = arg2;
    AddPrim(&D_800FA5E8->unk4064[264], tile);
    D_8013F838 = (u8 *)func_800C6AA4((P_TAG *)&D_800FA5E8->unk4064[264], &D_8013EFCC, (func_800C6AA4_arg2 *)(tile + 1));
    SetDrawTPage(D_8013F838, 1, 1, arg1);
    AddPrim(&D_800FA5E8->unk4064[264], D_8013F838);
    D_8013F838 += sizeof(DR_TPAGE);
}

static void func_8013E7B4(void) {
    s32 level;

    if (D_8013EFDC != 0) {
        D_8013EFDC--;
        level = (D_8013EFDC << 12) / FUNC_8013E7B4_FRAMES;
        SetFarColor(128, 128, 128);
        func_8013E664(ONE - (D_8013EFF8 + ((D_8013EFD8 - D_8013EFF8) * level >> 12)), 0x40, 3);
        if (D_8013EFDC == 0) {
            D_8013EFD8 = D_8013EFF8;
        }
    } else if (D_8013EFA4 < D_8013EFD8) {
        D_8013EFF8 = D_8013EFA4;
        D_8013EFDC = FUNC_8013E7B4_FRAMES;
    }
}

static void func_8013E8B4(s32 arg0) {
    s32 level;

    if (arg0 == 1) {
        D_8013EFE0 = 0;
        D_800EF7F0 = D_8013F02C;
        func_8013E664(0, 0x20, 16);
    } else if (arg0 == 2) {
        D_8013EFE0 = 1;
    } else if (D_8013EFE0 != 0) {
        level = (D_8013EFE0 << 12) / FUNC_8013E7B4_FRAMES;
        D_800EF7F0 = (level * 48 >> 12) + 8;
        if (D_800FA504[1] == 0) {
            if (D_8013EFE4 != 0) {
                D_800FA504[1] = 1;
            } else {
                D_800FA504[1] = -1;
            }
            D_8013EFE4 = D_8013EFE4 == 0;
        }
        SetFarColor(0, 16, 16);
        func_8013E664(level, 0x40, 16);
        if (D_8013EFE0 < FUNC_8013E7B4_FRAMES) {
            D_8013EFE0++;
        }
    }
}

static void func_8013E9E8(void) {
    func_8013E9E8_sprite *sprite;
    s32 i;
    s32 j;

    sprite = (func_8013E9E8_sprite *)D_8013F838;
    for (i = 0; i < 1; i++) {
        for (j = 0; j < 5; j++) {
            sprite->tag = 0x05000000;
            sprite->code = 0x66808080;
            sprite->u0 = 0;
            sprite->v0 = 0;
            sprite->x0 = j * 64;
            sprite->y0 = 0;
            sprite->w = 64;
            sprite->h = 216;
            sprite->tpage = 0xE1000600 + ((D_800E3F78 * 5 + j) | 0x100);
            AddPrim(&D_800FA5E8->unk0000[4], sprite);
            sprite++;
        }
    }
    D_8013F838 = (u8 *)sprite;
}

static void func_8013EACC(s32 arg0) {
    s32 level;

    if (arg0 == 1) {
        D_8013EFF0 = 0;
        D_800EF7F0 = D_8013F02C;
    } else if (arg0 == 2) {
        D_8013EFF0 = 1;
    } else if (D_8013EFF0 != 0) {
        level = (D_8013EFF0 << 12) / FUNC_8013E7B4_FRAMES;
        D_800EF7F0 = (level * 392 >> 12) + 8;
        if (D_800FA504[1] == 0) {
            if (D_8013EFF4 != 0) {
                D_800FA504[1] = 1;
            } else {
                D_800FA504[1] = -2;
            }
            D_8013EFF4 = D_8013EFF4 == 0;
        }
        func_8013E9E8();
        if (D_8013EFF0 < FUNC_8013E7B4_FRAMES) {
            D_8013EFF0++;
        }
    }
}

static s32 func_8013EBD4(func_8013E540_arg0 *arg0) {
    D_8013F838 = D_8013F038[D_800E3F78];
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
        func_8013E7B4();
        if (!(D_800EF734 & D_800EF734_FLAG_8)) {
            func_8013E8B4(0);
            func_8013EACC(0);
        }
        if (!(D_800EF734 & D_800EF734_FLAG_2) && D_800EF7EC != NULL) {
            func_800C599C((u16 *)D_800EF7EC, 0);
        }
        func_8013E404();
        break;
    }
    return 0;
}

void func_8013ECA8(s32 arg0, u8 *arg1) {
    func_800C5304(D_8013EF90[arg0], arg1);
}

void func_8013ECDC(s32 arg0, u8 *arg1) {
    func_8013E0BC_arg0 *model;
    func_8013E0BC_part *part;
    s32 i;

    // arg1 holds another stage's file, whose model D_8013EF94 points to at the address the file is made for.
    model = (func_8013E0BC_arg0 *)(arg1 - (u8 *)func_8013E000 + (u32)D_8013EF94[arg0]);
    func_800B3574(&D_8013F980, model, (u8 *)model + model->tim + 0x2020 - (u8 *)model);
    for (i = 0; i < STAGE_PART_COUNT; i++) {
        // Reading the array through pointers is needed for the match, here and below.
        if (*(D_8013F980.parts + i + 1) != *(D_8013F980.parts + i)) {
            part = (func_8013E0BC_part *)(*(D_8013F980.parts + i) + (u8 *)&D_8013F980);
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
    D_800EF7EC = (u8 *)&D_8013F980 + *&D_8013F980.unk14;
    if (D_8013F980.tim == *&D_8013F980.unk14) {
        D_800EF7EC = NULL;
    }
    D_8013F028 = (u16 *)((u8 *)&D_8013F980.unk14 + D_8013F980.tim);
    // Adding and subtracting model is needed for the match.
    func_800BB084((u8 *)model + ((u8 *)model + model->tim - (u8 *)model));
    D_800E3D10 = *D_8013EF78[arg0];
    D_800E3E80 = *D_8013EF80[arg0];
    D_800E3E80.cd = 50;
    D_8013F02C = D_800EF7F0 = *D_8013EF88[arg0];
}

void func_8013EF2C(s32 arg0) {
    if (arg0 == 0) {
        func_8013E8B4(1);
    } else {
        func_8013EACC(1);
    }
}
