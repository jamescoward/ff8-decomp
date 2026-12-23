/**
 * @file effect_076.c
 * @brief Ultimecia Final Form Spawn
 */
#include "common.h"
#include "effect/effect_076.h"
#include "cdrom.h"
#include "psxsdk/libcd.h"
#include "snd_init.h"
#include "sound.h"

#define SECTOR_SIZE 0x800
// The data a sector of the stream carries after its headers, in words.
#define SECTOR_DATA_WORDS 0x1FE

/**
 * Each of the ten slots at D_801ABCC4 receives a frame's 'N' and 'R' sectors. The code indexes them as
 * bytes, as the movie player does.
 */
#define D_801ABCC4_SLOT_COUNT 10
#define D_801ABCC4_SLOT_SIZE 0x1000
#define D_801ABCC4_SLOT_N_SECTOR 0x8
#define D_801ABCC4_SLOT_R_SECTOR 0x808

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 volatile unkE;
} D_801ABC9C_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u32 unkC;
} D_801ABCAC_Struct;

typedef struct {
    /** 0x00 */ u8 unk0[2];
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3[5];
} D_801ABCBC_Struct;

typedef struct {
    /** 0x00 */ CdlLOC loc;
    /** 0x04 */ u8 unk4[8];
} func_801A0258_header;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 unk4[0x1C];
} D_801A970C_Struct;

#define D_801A970C_COUNT 100
#define D_801AA38C_COUNT 200

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ u8 unk10[0x14];
} D_801A969C_Node;

extern EffectAnimSet *D_801A885C;
extern s32 D_801A8860;
extern s32 D_801A8864;
extern u8 D_801A886C[];
extern func_800B2A84_List D_801A887C;
extern u8 D_801A888C[];
extern func_800B2A84_List D_801A969C;
extern u8 *D_801A96AC;
extern MATRIX D_801A96BC;
extern D_801A970C_Struct D_801A970C[D_801A970C_COUNT];
extern D_801A970C_Struct D_801AA38C[D_801AA38C_COUNT];
extern D_801ABC9C_Struct D_801ABC9C;
extern D_801ABCAC_Struct D_801ABCAC;
extern D_801ABCBC_Struct D_801ABCBC;
extern u8 *D_801ABCC4;
extern s32 D_801ABCC8;
extern u8 D_801CDA04[];

static s32 func_801A0188(void);
static void func_801A0258(u8 arg0, u8 *arg1);
static void func_801A0440(void);
static void func_801A04F8(void);
static void func_801A05FC(void);
static s32 func_801A0638(void);
static s32 func_801A074C(void);
s32 func_801A5970(D_801A969C_Node *arg0);
s32 func_801A5BCC(D_801A969C_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801A969C_Node *task;
    s32 i;

    D_801A96AC = D_801CDA04;
    D_801A885C = arg0;
    D_801A8860 = arg0->anims->parts->half[0].unk0;
    D_801A8864 = arg0->slot;
    func_800B2A00(&D_801A887C, D_801A886C, 0x10, 1);
    task = func_800B2A84(&D_801A887C, func_801A5BCC);
    task->unkC = 0;
    func_800B2A00(&D_801A969C, D_801A888C, sizeof(D_801A969C_Node), 100);
    task = func_800B2A84(&D_801A969C, func_801A5970);
    task->unkC = 0;
    for (i = 0; i < D_801A970C_COUNT; i++) {
        D_801A970C[i].unk0 = 0;
    }
    for (i = 0; i < D_801AA38C_COUNT; i++) {
        D_801AA38C[i].unk0 = 0;
    }
    func_800BB084(D_801CDA04);
    D_801A96BC = D_800EF2D0[D_801A8864].mtx;
    return &D_801A887C;
}

static s32 func_801A0188(void) {
    u8 param[4];
    CdlLOC loc;
    u8 mode;

    D_801ABCAC.unk4 = 0;
    CdSyncCallback(NULL);
    CdReadyCallback(NULL);
    mode = D_801ABCAC.unk0;
    param[0] = mode;
    if (mode != CdMode()) {
        if (CdControl(CdlSetmode, param, NULL) == 0) {
            return 0;
        }
    }
    CdFlush();
    CdIntToPos(D_801ABCAC.unkC, &loc);
    if (CdControl(CdlSetloc, (u8 *)&loc, NULL) == 0) {
        return 0;
    }
    CdReadyCallback(func_801A0258);
    CdControlF(CdlReadN, NULL);
    D_801ABCAC.unk4 = 1;
    return 1;
}

static void func_801A0258(u8 arg0, u8 *arg1) {
    func_801A0258_header header;
    s32 last;
    s32 mask;

    // Masking through a local is needed for the match.
    mask = 0xFF;
    arg0 &= mask;
    if (arg0 == CdlDataReady && D_801ABCAC.unk4 != 0) {
        CdGetSector(&header, sizeof(header) / 4);
        if (CdPosToInt(&header.loc) != D_801ABCAC.unkC) {
            D_801ABCAC.unk4 = 0;
        }
        if (D_801ABCAC.unk4 != 0) {
            D_801ABC9C.unkE = arg0;
            CdGetSector(&D_801ABCBC, sizeof(D_801ABCBC) / 4);
            switch (D_801ABCBC.unk2) {
            case 'N':
                last = g_sndStream.unk34 - 1;
                if (last < 0) {
                    last = D_801ABCC4_SLOT_COUNT - 1;
                }
                if (last != D_801ABC9C.unkD) {
                    CdGetSector(&D_801ABCC4[D_801ABC9C.unkD * D_801ABCC4_SLOT_SIZE + D_801ABCC4_SLOT_N_SECTOR], SECTOR_DATA_WORDS);
                    D_801ABCAC.unkC++;
                } else {
                    D_801ABCAC.unk4 = 0;
                }
                break;
            case 'R':
                CdGetSector(&D_801ABCC4[D_801ABC9C.unkD * D_801ABCC4_SLOT_SIZE + D_801ABCC4_SLOT_R_SECTOR], SECTOR_DATA_WORDS);
                D_801ABCAC.unkC++;
                sndTickCounters();
                if (++D_801ABC9C.unkD >= D_801ABCC4_SLOT_COUNT) {
                    D_801ABC9C.unkD = 0;
                }
                D_801ABC9C.unkA++;
                break;
            }
        }
    } else {
        D_801ABCAC.unk4 = 0;
    }
    if (D_801ABCAC.unk4 == 0) {
        func_801A0188();
    }
    if (D_801ABCAC.unkC >= D_801ABC9C.unk4) {
        func_801A04F8();
    }
}

static void func_801A0440(void) {
    u8 param[4];
    u8 mode;

    D_801ABCAC.unk0 = CdlModeSpeed | CdlModeSize1;
    D_801ABCAC.unk4 = 0;
    D_801ABCAC.unkC = D_801ABC9C.unk0;
    if (CdStatus() & (CdlStatPlay | CdlStatSeek)) {
        CdControlB(CdlPause, NULL, NULL);
    }
    while (func_801A0188() == 0) {
    }
    mode = D_801ABCAC.unk0;
    param[0] = mode;
    if (mode != CdMode()) {
        while (CdControl(CdlSetmode, param, NULL) == 0) {
        }
    }
    D_801ABC9C.unkE = 1;
    setCdBusyFlag();
}

static void func_801A04F8(void) {
    CdSyncCallback(NULL);
    CdReadyCallback(NULL);
    CdFlush();
    CdControl(CdlPause, NULL, NULL);
}

u8 *func_801A0538(s32 arg0, s32 arg1, u8 *arg2) {
    D_801ABC9C.unkE = 0;
    D_801ABC9C.unk0 = arg0;
    D_801ABC9C.unk4 = arg0 + (arg1 + SECTOR_SIZE - 1) / SECTOR_SIZE;
    D_801ABC9C.unkC = 0;
    D_801ABC9C.unkD = 0;
    D_801ABC9C.unk8 = 0;
    D_801ABC9C.unkA = 0;
    D_801ABCAC.unk0 = 0;
    D_801ABCAC.unk4 = 0;
    D_801ABCAC.unk8 = -1;
    D_801ABCAC.unkC = 0;
    D_801ABCC4 = arg2;
    sndInitIrq(arg2, D_801ABCC4_SLOT_COUNT * D_801ABCC4_SLOT_SIZE);
    arg2 += D_801ABCC4_SLOT_COUNT * D_801ABCC4_SLOT_SIZE;
    sndCmdE4(0x7F);
    D_801ABCC8 = 0;
    func_800387F8(D_801ABC9C.unk0, func_801A0440);
    return arg2;
}

static void func_801A05FC(void) {
    func_801A04F8();
    clearCdBusyFlag();
    sndCmdE2();
    D_801ABC9C.unkE = 0;
}

static s32 func_801A0638(void) {
    u8 playing;

    playing = D_801ABC9C.unkE;
    if (playing != 0) {
        if (D_801ABCC8 != 0) {
            if (D_801ABCAC.unk4 != 0 && g_sndStream.tickCounter - g_sndStream.unk20 >= D_801ABCC4_SLOT_COUNT / 2) {
                sndDisableReverb(3);
                D_801ABCC8 = 0;
            }
            D_801ABCAC.unk4 = 0;
        } else if (D_801ABC9C.unkD == g_sndStream.unk34) {
            D_801ABCAC.unk4 = 0;
            sndEnableReverb(3);
            D_801ABCC8 = 1;
        }
        if (D_801ABCAC.unk4 == 0) {
            func_801A0188();
        }
        if (D_801ABCAC.unkC >= D_801ABC9C.unk4) {
            func_801A05FC();
        }
        playing = D_801ABC9C.unkE;
    }
    return playing;
}

static s32 func_801A074C(void) {
    func_801A0638();
    return g_sndStream.unk20;
}

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A0774);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A0B04);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A0EF8);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A12C8);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A1724);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A18B4);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A18E8);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A1938);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A1A30);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A2910);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A2980);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A29AC);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A2A18);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A2C6C);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A2EA8);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A2F04);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A34A8);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A38CC);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A3E1C);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A4018);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A4054);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A41F0);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A429C);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A4444);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A44A4);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A4640);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A46F0);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A4CA8);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A52E4);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A5348);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A538C);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A58F0);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A5970);

INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A5BCC);
