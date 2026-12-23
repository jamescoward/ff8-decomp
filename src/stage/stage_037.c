#define STAGE_D_800EF7F0 8
#define STAGE_HAS_D_8013E9A0
#define STAGE_OWN_FUNC_8013E000
#define STAGE_OWN_FUNC_8013E540

#include "stage/stage_code_decl.h"
#include "ui/sprite.h"

#define FUNC_8013E000_SLOT_UNK4 140
#define FUNC_8013E9E4_STRIP_COUNT 5
#define FUNC_8013E9E4_STRIP_WIDTH 64
#define FUNC_8013E9E4_STRIP_HEIGHT 216
#define STAGE_037_STEPS 5
#define D_800FA5E8_OT (&D_800FA5E8->unk4064[264])

static void func_8013E664(s32 level, s32 tpage, s32 height);
static void func_8013E7B4(void);
static void func_8013E8B4(s32 arg0);
static void func_8013E9E4(void);
static void func_8013EAC8(s32 arg0);

extern s32 D_8013EC38;
extern RECT D_8013EC60;
extern CVECTOR D_8013EC68;
extern s32 D_8013EC6C;
extern s32 D_8013EC70;
extern s32 D_8013EC74;
extern s32 D_8013EC78;
extern s32 D_8013EC84;
extern s32 D_8013EC88;
extern s32 D_8013EC8C;

void *func_8013E000(s32 arg0) {
    func_8013E540_arg0 *node;
    s32 i;

    switch (arg0) {
    case 0:
        func_8013E0BC(&D_8013F37C);
        return NULL;
    case 1:
        func_8013E2BC(&D_8013F37C);
        D_8013E9A0 = ((func_8013E000_tim *)((u8 *)&D_8013F37C + D_8013F37C.tim))->clut;
        func_800B91B4((s32)(D_8013E9A0 + 256 * 16));
        return NULL;
    case 2:
        func_800B2A00(&D_8013E5C8, &D_8013E5B8, sizeof(D_8013E5B8), 1);
        node = func_800B2A84(&D_8013E5C8, func_8013E540);
        node->unkC = 0;
        func_8013E270(D_8013E5D8);
        return &D_8013E5C8;
    case 3:
        for (i = 3; i < 7; i++) {
            if ((D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) && D_800EF2D0[i].unk4 == FUNC_8013E000_SLOT_UNK4) {
                D_8013EC38 = ((D_800ED148.entities[i].currentHp << 12) / D_800ED148.entities[i].maxHp + 511) & 0xFE00;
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
        func_8013EAC8(2);
        break;
    case 103:
        func_8013EAC8(1);
        break;
    }
}

#include "stage/stage_code.h"

static void func_8013E664(s32 level, s32 tpage, s32 height) {
    TILE *prim;

    func_800BB024(&D_8013EC60, D_8013E9A0);
    prim = (TILE *)func_800C6AA4((P_TAG *)D_800FA5E8_OT, &D_800FA508[D_800E3F78 ^ 1].clip, (func_800C6AA4_arg2 *)D_800FA5F0);
    D_800FA5F0 = (s32)prim;
    prim->tag = 0x03000000;
    DpqColor(&D_8013EC68, level, (CVECTOR *)&prim->r0);
    prim->code = 0x62;
    prim->x0 = 1;
    prim->y0 = 0;
    prim->w = 255;
    prim->h = height;
    AddPrim(D_800FA5E8_OT, prim);
    D_800FA5F0 = (s32)func_800C6AA4((P_TAG *)D_800FA5E8_OT, &D_8013EC60, (func_800C6AA4_arg2 *)(prim + 1));
    SetDrawTPage((void *)D_800FA5F0, 1, 1, tpage);
    AddPrim(D_800FA5E8_OT, (void *)D_800FA5F0);
    D_800FA5F0 += sizeof(DR_TPAGE);
}

static void func_8013E7B4(void) {
    s32 t;

    if (D_8013EC70 != 0) {
        D_8013EC70--;
        t = (D_8013EC70 << 12) / STAGE_037_STEPS;
        SetFarColor(128, 128, 128);
        func_8013E664(ONE - (D_8013EC8C + ((D_8013EC6C - D_8013EC8C) * t >> 12)), 64, 2);
        if (D_8013EC70 == 0) {
            D_8013EC6C = D_8013EC8C;
        }
    } else if (D_8013EC38 < D_8013EC6C) {
        D_8013EC8C = D_8013EC38;
        D_8013EC70 = STAGE_037_STEPS;
    }
}

static void func_8013E8B4(s32 arg0) {
    s32 t;

    if (arg0 == 1) {
        D_8013EC74 = 0;
        D_800EF7F0 = 8;
        func_8013E664(0, 32, 16);
    } else if (arg0 == 2) {
        D_8013EC74 = 1;
    } else if (D_8013EC74 != 0) {
        t = (D_8013EC74 << 12) / STAGE_037_STEPS;
        D_800EF7F0 = (t * 48 >> 12) + 8;
        if (D_800FA504[1] == 0) {
            if (D_8013EC78 != 0) {
                D_800FA504[1] = 1;
            } else {
                D_800FA504[1] = -1;
            }
            D_8013EC78 = D_8013EC78 == 0;
        }
        SetFarColor(0, 16, 16);
        func_8013E664(t, 64, 16);
        if (D_8013EC74 < STAGE_037_STEPS) {
            D_8013EC74++;
        }
    }
}

static void func_8013E9E4(void) {
    TSPRT *prim;
    s32 i;
    s32 j;

    prim = (TSPRT *)D_800FA5F0;
    // The original loops, though only once.
    for (i = 0; i < 1; i++) {
        for (j = 0; j < FUNC_8013E9E4_STRIP_COUNT; j++) {
            prim->tag = 0x05000000;
            prim->x0 = j * FUNC_8013E9E4_STRIP_WIDTH;
            prim->y0 = 0;
            prim->w = FUNC_8013E9E4_STRIP_WIDTH;
            *(u32 *)&prim->r0 = 0x66808080;
            prim->u0 = 0;
            prim->v0 = 0;
            prim->h = FUNC_8013E9E4_STRIP_HEIGHT;
            prim->drawMode = 0xE1000600 + ((D_800E3F78 * 5 + j) | 0x100);
            AddPrim(&D_800FA5E8->unk0000[4], prim);
            prim++;
        }
    }
    D_800FA5F0 = (s32)prim;
}

static void func_8013EAC8(s32 arg0) {
    s32 t;

    if (arg0 == 1) {
        D_8013EC84 = 0;
        D_800EF7F0 = 8;
    } else if (arg0 == 2) {
        D_8013EC84 = 1;
    } else if (D_8013EC84 != 0) {
        t = (D_8013EC84 << 12) / STAGE_037_STEPS;
        D_800EF7F0 = (t * 392 >> 12) + 8;
        if (D_800FA504[1] == 0) {
            if (D_8013EC88 != 0) {
                D_800FA504[1] = 1;
            } else {
                D_800FA504[1] = -2;
            }
            D_8013EC88 = D_8013EC88 == 0;
        }
        func_8013E9E4();
        if (D_8013EC84 < STAGE_037_STEPS) {
            D_8013EC84++;
        }
    }
}

static s32 func_8013E540(func_8013E540_arg0 *arg0) {
    switch (arg0->unkC) {
    case 0:
        arg0->unkC++;
        break;
    case 1:
        func_8013E7B4();
        func_8013E8B4(0);
        func_8013EAC8(0);
        func_8013E2E0();
        break;
    }
    return 0;
}
