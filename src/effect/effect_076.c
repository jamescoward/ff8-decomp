/**
 * @file effect_076.c
 * @brief Ultimecia Final Form Spawn
 */
#include "common.h"
#include "effect/effect_076.h"
#include "battle/bc_object1.h"
#include "battle/bc_object5.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "battle/bc_object17.h"
#include "cdrom.h"
#include "effect/lib/emit_mode.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libcd.h"
#include "psxsdk/libgpu.h"
#include "snd_init.h"
#include "sound.h"
#include "stage/stage_142.h"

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
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4[16];
} D_801ABCC8_Struct;

typedef struct {
    /** 0x00 */ CdlLOC loc;
    /** 0x04 */ u8 unk4[8];
} func_801A0258_header;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ SVECTOR unk18;
} D_801A970C_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
    /** 0x68 */ VECTOR unk68;
} func_801A2F04_scratch;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ MATRIX unk48;
    /** 0x68 */ VECTOR unk68;
    /** 0x78 */ VECTOR unk78;
    /** 0x88 */ VECTOR unk88;
} func_801A38CC_scratch;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ MATRIX unk28;
    /** 0x48 */ VECTOR unk48;
    /** 0x58 */ VECTOR unk58;
} func_801A4CA8_scratch;

#define D_801A970C_COUNT 100
#define D_801AA38C_COUNT 200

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
} D_801A969C_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_801A1A30_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ SVECTOR unk2C[8];
} D_801ABCEC_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_801A1A30_scratch;

// Bits of a command word of the script func_801A1A30 runs.
#define FUNC_801A1A30_FLAG_40 0x40
#define FUNC_801A1A30_FLAG_80 0x80

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 code;
    /** 0x08 */ s16 x0;
    /** 0x0A */ s16 y0;
    /** 0x0C */ u8 u0;
    /** 0x0D */ u8 v0;
    /** 0x0E */ u16 clut;
    /** 0x10 */ s16 w;
    /** 0x12 */ s16 h;
} func_801A2A18_sprite;

/** The library's build record, with the draw mode at its end. */
typedef struct {
    /** 0x00 */ EffectPrimBuild build;
    /** 0x34 */ u8 pad34[0x24];
    /** 0x58 */ u32 unk58;
} func_801A1724_arg0;

extern s32 D_801A5C90[];
extern s32 D_801A69B8[];
extern s32 D_801A6B30[];
extern s32 D_801A6D38[];
extern s32 D_801A7328[];
extern s32 D_801A7400[];
extern s32 D_801A7CF0[];
extern u8 D_801A8538[];
extern u8 D_801A8690[];
extern VECTOR D_801A8788;
extern s16 D_801A8798[];
extern EffectAnimSet *D_801A885C;
extern s32 D_801A8860;
extern s32 D_801A8864;
extern u8 D_801A886C[];
extern func_800B2A84_List D_801A887C;
extern u8 D_801A888C[];
extern func_800B2A84_List D_801A969C;
extern u8 *D_801A96AC;
extern s32 D_801A96B0;
extern SVECTOR D_801A96B4;
extern MATRIX D_801A96BC;
extern MATRIX D_801A96DC;
extern SVECTOR D_801A96FC;
extern D_801A970C_Struct D_801A970C[D_801A970C_COUNT];
extern D_801A970C_Struct D_801AA38C[D_801AA38C_COUNT];
extern s32 D_801ABC8C;
extern u8 D_801ABC90;
extern D_801ABC9C_Struct D_801ABC9C;
extern D_801ABCAC_Struct D_801ABCAC;
extern D_801ABCBC_Struct D_801ABCBC;
extern u8 *D_801ABCC4;
extern D_801ABCC8_Struct D_801ABCC8;
extern D_801ABCEC_Struct D_801ABCEC;
extern D_801ABCEC_Struct D_801ABD5C;
extern D_801ABCEC_Struct *D_801ABDC8;
extern D_801ABCEC_Struct *D_801ABDCC;
extern s32 D_801ABDD0;
extern SVECTOR D_801ABDD4;
extern SVECTOR D_801ABDDC;
extern func_800B3270_arg0 D_801ABDE4;
extern u8 D_801CDA04[];

static s32 func_801A0188(void);
static void func_801A0258(u8 arg0, u8 *arg1);
static void func_801A0440(void);
static void func_801A04F8(void);
static void func_801A05FC(void);
static s32 func_801A0638(void);
static s32 func_801A074C(void);
static EffectTri *func_801A0774(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A0B04(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A0EF8(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
static EffectTri *func_801A12C8(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);
s32 func_801A1A30(func_801A1A30_arg0 *arg0);
static void func_801A2980(s32 (*arg0)(D_801A969C_Node *));
static void func_801A29AC(CVECTOR arg0);
static s32 func_801A2A18(D_801A969C_Node *arg0);
static s32 func_801A2C6C(D_801A969C_Node *arg0);
static s32 func_801A3E1C(D_801A969C_Node *arg0);
static s32 func_801A4054(D_801A969C_Node *arg0);
static s32 func_801A429C(D_801A969C_Node *arg0);
static s32 func_801A44A4(D_801A969C_Node *arg0);
static s32 func_801A46F0(D_801A969C_Node *arg0);
static s32 func_801A4CA8(D_801A969C_Node *arg0);
static s32 func_801A52E4(D_801A969C_Node *arg0);
s32 func_801A5348(D_801A969C_Node *arg0);
static s32 func_801A538C(D_801A969C_Node *arg0);
static s32 func_801A58F0(D_801A969C_Node *arg0);
static s32 func_801A5970(D_801A969C_Node *arg0);
static s32 func_801A5BCC(D_801A969C_Node *arg0);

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
    D_801ABCC8.unk0 = 0;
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
        if (D_801ABCC8.unk0 != 0) {
            if (D_801ABCAC.unk4 != 0 && g_sndStream.tickCounter - g_sndStream.unk20 >= D_801ABCC4_SLOT_COUNT / 2) {
                sndDisableReverb(3);
                D_801ABCC8.unk0 = 0;
            }
            D_801ABCAC.unk4 = 0;
        } else if (D_801ABC9C.unkD == g_sndStream.unk34) {
            D_801ABCAC.unk4 = 0;
            sndEnableReverb(3);
            D_801ABCC8.unk0 = 1;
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

static EffectTri *func_801A0774(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexTri *tri;
    EffectTexTri *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectTexTri *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    tri = (EffectEmitTexTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 8);
            colour = tri->colour;
            prim->rgb = colour;
            if (arg0->build.flags & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->build.unk018;
            prim->uv1.word = tri->uv1 + arg0->build.unk018;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->build.unk018;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                        (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->build.depth);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        prim->unk020 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            tri++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A0B04(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *quad;
    EffectTexQuad *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectTexQuad *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    quad = (EffectEmitTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 0xA);
            colour = quad->colour;
            prim->rgb = colour;
            if (arg0->build.flags & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->build.unk018;
            prim->uv1.word = quad->uv1 + arg0->build.unk018;
            uv = quad->uv23 + (arg0->build.unk018 + (arg0->build.unk018 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&verts[quad->idx3]);
                    gte_rtps();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X3;
                    }
                    if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y3;
                    }
                    if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                        (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->build.depth);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        prim->unk028 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            quad++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)quad;
    return (EffectTri *)prim;
}

static EffectTri *func_801A0EF8(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *tri;
    EffectGouraudTexTri *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectGouraudTexTri *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    tri = (EffectEmitGouraudTexTri *)next;
    if (count > 0) {
        do {
            do {
                gte_ldv3(&verts[tri->idx0], &verts[tri->idx1],
                         &verts[(u16)tri->idx2uv2]);
            } while (0);
            gte_rtpt();
            setlen(prim, 0xA);
            colour = tri->colour0;
            prim->rgb0 = colour;
            if (arg0->build.flags & EFFECT_EMIT_G_SEMITRANS) {
                prim->rgb0 = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_G_OPAQUE) {
                prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = tri->uv0 + arg0->build.unk018;
            prim->uv1.word = tri->uv1 + arg0->build.unk018;
            prim->uv2.word = (tri->idx2uv2 >> 16) + arg0->build.unk018;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_avsz3();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                        (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&tri->colour1, &tri->colour2,
                                       &prim->rgb0);
                            gte_lddp(arg0->build.depth);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb0);
                        } else {
                            prim->rgb1 = tri->colour1;
                            prim->rgb2 = tri->colour2;
                        }
                        prim->unk028 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            tri++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)tri;
    return (EffectTri *)prim;
}

static EffectTri *func_801A12C8(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (EffectGouraudTexQuad *)arg3;
    cursor = arg0->build.cursor;
    verts = arg0->build.verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->build.cursor = next;
    quad = (EffectEmitGouraudTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 0xD);
            colour = quad->colour0;
            prim->rgb0 = colour;
            if (arg0->build.flags & EFFECT_EMIT_G_SEMITRANS) {
                prim->rgb0 = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->build.flags & EFFECT_EMIT_G_OPAQUE) {
                prim->rgb0 &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->build.unk018;
            prim->uv1.word = quad->uv1 + arg0->build.unk018;
            uv = quad->uv23 + (arg0->build.unk018 + (arg0->build.unk018 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            gte_stflg(&arg0->build.gteFlag);
            if (!(arg0->build.gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->build.flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->build.tpage;
                } else if (arg0->build.flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->build.tpage;
                }
                if (arg0->build.flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->build.clut;
                } else if (arg0->build.flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->build.clut;
                }
                reject = 0;
                gte_stopz(&arg0->build.nclip);
                if (arg0->build.nclip != 0 &&
                    (arg0->build.nclip >= 0 || (arg0->build.flags & EFFECT_EMIT_G_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&verts[quad->idx3]);
                    gte_rtps();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X3;
                    }
                    if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y3;
                    }
                    if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                        (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                        gte_stotz(&arg0->build.otz);
                        if (arg0->build.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                            gte_ldrgb3(&quad->colour1, &quad->colour2,
                                       &quad->colour3);
                            gte_lddp(arg0->build.depth);
                            gte_dpct();
                            gte_strgb3(&prim->rgb1, &prim->rgb2, &prim->rgb3);
                            gte_ldrgb(&prim->rgb0);
                            gte_dpcs();
                            gte_strgb(&prim->rgb0);
                        } else {
                            prim->rgb1 = quad->colour1;
                            prim->rgb2 = quad->colour2;
                            prim->rgb3 = quad->colour3;
                        }
                        prim->unk034 = arg0->unk58;
                        addPrim(&arg1[arg0->build.otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            quad++;
        } while (i < count);
    }
    arg0->build.cursor = (s32 *)quad;
    return (EffectTri *)prim;
}

EffectTri *func_801A1724(func_801A1724_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->build.flags & EFFECT_EMIT_UNK2000)) {
        arg0->build.verts = (u32 *)(arg0->build.stream + 2);
    }
    arg0->build.cursor = (s32 *)((u8 *)arg0->build.stream + arg0->build.stream[0]);
    if (!(arg0->build.flags & EFFECT_EMIT_UNK1000)) {
        arg0->build.unk018 = 0;
    }
    arg0->unk58 = _get_mode(0, 1, 0x20);
    gte_SetFarColor(arg0->build.r, arg0->build.g, arg0->build.b);
    // The first two counts, of untextured triangles and quads, are skipped.
    arg0->build.cursor += 2;
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A0774(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A0B04(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    // As are those of the untextured gouraud ones.
    arg0->build.cursor += 2;
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A0EF8(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    if (*arg0->build.cursor != 0) {
        arg3 = func_801A12C8(arg0, arg1, arg2, arg3);
    } else {
        arg0->build.cursor++;
    }
    return arg3;
}

s32 func_801A18B4(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        // -1 is the first entry. Written as unk4[-value - 1], the load gets an offset and doesn't match.
        value = (D_801ABCC8.unk4 - 1)[-value];
    }
    return value;
}

void func_801A18E8(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_801ABDD0;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_801A1938(s32 arg0, s32 arg1) {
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

// The C has the original's instructions, but gcc gives count and value each other's register.
#ifdef NON_MATCHING
s32 func_801A1A30(func_801A1A30_arg0 *arg0) {
    MATRIX m;
    func_801A1A30_scratch *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_801A1A30_scratch));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_801ABCEC.unk2 = D_801ABD5C.unk2 = 0;
        }
        while (D_801ABCEC.unk2 == 0 || D_801ABD5C.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_801A1A30_FLAG_40) {
                D_801ABDC8 = &D_801ABCEC;
                D_801ABDCC = &D_801ABD5C;
            } else {
                D_801ABDC8 = &D_801ABD5C;
                D_801ABDCC = &D_801ABCEC;
            }
            D_801ABDC8->unk0 = command & (u16)~(FUNC_801A1A30_FLAG_40 | FUNC_801A1A30_FLAG_80);
            switch (D_801ABDC8->unk0) {
            case 0:
                D_801ABDC8->unk2 = func_801A18B4(&arg0->unk14);
                break;
            case 1:
                func_801A18E8(&arg0->unk14, &D_801ABDC8->unk10);
                break;
            case 2:
                D_801ABDC8->unk2 = func_801A18B4(&arg0->unk14);
                func_801A18E8(&arg0->unk14, &work->unk0);
                D_801ABDC8->unk20.vx = (work->unk0.vx - D_801ABDC8->unk10.vx) / D_801ABDC8->unk2;
                D_801ABDC8->unk20.vy = (work->unk0.vy - D_801ABDC8->unk10.vy) / D_801ABDC8->unk2;
                D_801ABDC8->unk20.vz = (work->unk0.vz - D_801ABDC8->unk10.vz) / D_801ABDC8->unk2;
                break;
            case 3:
                D_801ABDC8->unk2 = func_801A18B4(&arg0->unk14);
                D_801ABDC8->unk28 = *arg0->unk14++;
                D_801ABDC8->unk8 = ONE / D_801ABDC8->unk2;
                D_801ABDC8->unk4 = 0;
                D_801ABDC8->unk18.vx = D_801ABDC8->unk10.vx;
                D_801ABDC8->unk18.vy = D_801ABDC8->unk10.vy;
                D_801ABDC8->unk18.vz = D_801ABDC8->unk10.vz;
                func_801A18E8(&arg0->unk14, &work->unk0);
                D_801ABDC8->unk20.vx = work->unk0.vx - D_801ABDC8->unk10.vx;
                D_801ABDC8->unk20.vy = work->unk0.vy - D_801ABDC8->unk10.vy;
                D_801ABDC8->unk20.vz = work->unk0.vz - D_801ABDC8->unk10.vz;
                break;
            case 4:
                D_801ABDC8->unk2 = func_801A18B4(&arg0->unk14);
                i = *arg0->unk14++;
                D_801ABDC8->unk28 = i & 0xFFF0;
                D_801ABDC8->unk2A = i & 0xF;
                D_801ABDC8->unk8 = ONE / D_801ABDC8->unk2;
                D_801ABDC8->unk4 = 0;
                D_801ABDC8->unk2C[0] = D_801ABDC8->unk10;
                for (i = 1; i <= D_801ABDC8->unk2A; i++) {
                    func_801A18E8(&arg0->unk14, &D_801ABDC8->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_801ABDCC->unk10.vx - D_801ABDC8->unk10.vx;
                work->unk0.vy = D_801ABDCC->unk10.vy - D_801ABDC8->unk10.vy;
                work->unk0.vz = D_801ABDCC->unk10.vz - D_801ABDC8->unk10.vz;
                D_801ABDC8->unk4 = SquareRoot0(work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz);
                D_801ABDC8->unk18 = D_801ABDC8->unk10;
                D_801ABDC8->unk2 = func_801A18B4(&arg0->unk14);
                func_801A18E8(&arg0->unk14, &work->unk0);
                D_801ABDC8->unk20.vx = (work->unk0.vx - D_801ABDC8->unk10.vx) / D_801ABDC8->unk2;
                D_801ABDC8->unk20.vy = (work->unk0.vy - D_801ABDC8->unk10.vy) / D_801ABDC8->unk2;
                D_801ABDC8->unk20.vz = (work->unk0.vz - D_801ABDC8->unk10.vz) / D_801ABDC8->unk2;
                switch (D_801ABDCC->unk0) {
                case 2:
                    other->vx = D_801ABDCC->unk10.vx + D_801ABDCC->unk20.vx * D_801ABDC8->unk2;
                    other->vy = D_801ABDCC->unk10.vy + D_801ABDCC->unk20.vy * D_801ABDC8->unk2;
                    other->vz = D_801ABDCC->unk10.vz + D_801ABDCC->unk20.vz * D_801ABDC8->unk2;
                    break;
                case 3:
                    other->vx = D_801ABDCC->unk18.vx + D_801ABDCC->unk20.vx;
                    other->vy = D_801ABDCC->unk18.vy + D_801ABDCC->unk20.vy;
                    other->vz = D_801ABDCC->unk18.vz + D_801ABDCC->unk20.vz;
                    break;
                case 4:
                    *other = D_801ABDC8->unk2C[D_801ABDC8->unk2A];
                    break;
                default:
                    *other = D_801ABDCC->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                D_801ABDC8->unk8 = (SquareRoot0(work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz) - D_801ABDC8->unk4) / D_801ABDC8->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_801ABDC8->unk2 = func_801A18B4(&arg0->unk14);
                D_801ABDC8->unk4 = *arg0->unk14++ - D_800FA500;
                D_801ABDC8->unk28 = D_800FA500;
                D_801ABDC8->unk8 = D_801ABDC8->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_801ABDD0;
                break;
            case 9:
                D_801ABDC8->unk2 = func_801A18B4(&arg0->unk14);
                D_801ABDC8->unk4 = *arg0->unk14++ * D_801ABDD0 - D_800F02A0;
                D_801ABDC8->unk28 = D_800F02A0;
                D_801ABDC8->unk8 = D_801ABDC8->unk2;
                break;
            case 10:
                D_801ABDC8->unk10 = (command & FUNC_801A1A30_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_801ABDC8->unk10.vx -= arg0->unk18->t[0];
                D_801ABDC8->unk10.vy -= arg0->unk18->t[1];
                D_801ABDC8->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_801ABDC8->unk10, &D_801ABDC8->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_801A1A30_scratch));
                return 2;
            }
        }
        D_801ABDC8 = &D_801ABCEC;
        D_801ABDCC = &D_801ABD5C;
        for (i = 0; i < 2; i++) {
            switch (D_801ABDC8->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_801ABDC8->unk10.vx += D_801ABDC8->unk20.vx;
                D_801ABDC8->unk10.vy += D_801ABDC8->unk20.vy;
                D_801ABDC8->unk10.vz += D_801ABDC8->unk20.vz;
                break;
            case 3:
                D_801ABDC8->unk4 += D_801ABDC8->unk8;
                value = func_801A1938(D_801ABDC8->unk4, D_801ABDC8->unk28);
                D_801ABDC8->unk10.vx = D_801ABDC8->unk18.vx + (D_801ABDC8->unk20.vx * value >> 12);
                D_801ABDC8->unk10.vy = D_801ABDC8->unk18.vy + (D_801ABDC8->unk20.vy * value >> 12);
                D_801ABDC8->unk10.vz = D_801ABDC8->unk18.vz + (D_801ABDC8->unk20.vz * value >> 12);
                break;
            case 4:
                D_801ABDC8->unk4 += D_801ABDC8->unk8;
                value = func_801A1938(D_801ABDC8->unk4, D_801ABDC8->unk28);
                count = D_801ABDC8->unk2A + 1;
                func_800C7134(count, D_801ABDC8->unk2C, points->unk0);
                func_800C71D8(count, points, &D_801ABDC8->unk10, value);
                break;
            case 5:
                D_801ABDC8->unk18.vx += D_801ABDC8->unk20.vx;
                D_801ABDC8->unk18.vy += D_801ABDC8->unk20.vy;
                D_801ABDC8->unk18.vz += D_801ABDC8->unk20.vz;
                D_801ABDC8->unk4 += D_801ABDC8->unk8;
                delta->vx = D_801ABDCC->unk10.vx - D_801ABDC8->unk18.vx;
                delta->vy = D_801ABDCC->unk10.vy - D_801ABDC8->unk18.vy;
                delta->vz = D_801ABDCC->unk10.vz - D_801ABDC8->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_801ABDC8->unk10.vx = D_801ABDCC->unk10.vx - (work->unk0.vx * D_801ABDC8->unk4 >> 12);
                D_801ABDC8->unk10.vy = D_801ABDCC->unk10.vy - (work->unk0.vy * D_801ABDC8->unk4 >> 12);
                D_801ABDC8->unk10.vz = D_801ABDCC->unk10.vz - (work->unk0.vz * D_801ABDC8->unk4 >> 12);
                break;
            case 7:
                value = D_801ABDC8->unk4 * (D_801ABDC8->unk8 - D_801ABDC8->unk2 + 1) / D_801ABDC8->unk8;
                D_800FA500 = D_801ABDC8->unk28 + value;
                break;
            case 9:
                value = D_801ABDC8->unk4 * (D_801ABDC8->unk8 - D_801ABDC8->unk2 + 1) / D_801ABDC8->unk8;
                D_800F02A0 = D_801ABDC8->unk28 + value;
                break;
            }
            D_801ABDC8->unk2--;
            D_801ABDC8 = &D_801ABD5C;
            D_801ABDCC = &D_801ABCEC;
        }
    }
    D_801ABDD4 = D_800E3D70;
    D_801ABDDC = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_801ABCEC.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_801ABD5C.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_801A1A30_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_076/nonmatchings/effect_076", func_801A1A30);
#endif

void func_801A2910(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_801A1A30_arg0 *task;

    task = func_800B2A84(&D_801A969C, func_801A1A30);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801ABDD0 = 1;
}

static void func_801A2980(s32 (*arg0)(D_801A969C_Node *)) {
    D_801A969C_Node *task;

    task = func_800B2A84(&D_801A969C, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801A29AC(CVECTOR arg0) {
    s32 i;

    D_800E3E80 = arg0;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].unk02C.cv = arg0;
        }
    }
}

static s32 func_801A2A18(D_801A969C_Node *arg0) {
    DR_MOVE *move;
    DR_TPAGE *prim;
    func_801A2A18_sprite *sprite;
    s32 i;
    s32 j;

    move = (DR_MOVE *)D_800FA5F0;
    SetDrawMove(move, &D_800FA5C0[D_800E3F78].disp, 576, 256);
    AddPrim(D_800FA5E8->ot, move);
    move++;
    D_800FA5F0 = (s32)move;
    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)move;
        prim->tag = 0x01000000;
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801A2A18_sprite *)(prim + 1);
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 7; j++) {
                sprite->tag = 0x04000000;
                sprite->code = 0x66808080;
                sprite->x0 = i * 32;
                sprite->y0 = j * 32;
                if (i & 1) {
                    sprite->u0 = 32;
                } else {
                    sprite->u0 = 0;
                }
                sprite->v0 = j * 32;
                sprite->w = sprite->h = 32;
                addPrim(D_800FA5E8->ot, sprite);
                sprite++;
            }
            j = i / 2 + 0x119;
            prim = (DR_TPAGE *)sprite;
            prim->tag = 0x01000000;
            prim->code[0] = _get_mode(0, 1, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801A2A18_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

static s32 func_801A2C6C(D_801A969C_Node *arg0) {
    DR_TPAGE *prim;
    func_801A2A18_sprite *sprite;
    s32 i;
    s32 j;
    s32 base;
    DISPENV *disp;

    if (arg0->unkC > 0) {
        prim = (DR_TPAGE *)D_800FA5F0;
        prim->tag = 0x01000000;
        prim->code[0] = _get_mode(0, 1, 0x20);
        addPrim(D_800FA5E8->ot, prim);
        sprite = (func_801A2A18_sprite *)(prim + 1);
        disp = &D_800FA5C0[D_800E3F78 ^ 1];
        base = GetTPage(2, 0, disp->disp.x, disp->disp.y);
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 7; j++) {
                sprite->tag = 0x04000000;
                sprite->code = 0x66808080;
                sprite->x0 = i * 32;
                sprite->y0 = j * 32;
                if (i & 1) {
                    sprite->u0 = 32;
                } else {
                    sprite->u0 = 0;
                }
                sprite->v0 = j * 32;
                sprite->w = sprite->h = 32;
                addPrim(D_800FA5E8->ot, sprite);
                sprite++;
            }
            j = base + i / 2;
            prim = (DR_TPAGE *)sprite;
            prim->tag = 0x01000000;
            prim->code[0] = _get_mode(0, 1, j);
            addPrim(D_800FA5E8->ot, prim);
            sprite = (func_801A2A18_sprite *)(prim + 1);
        }
        D_800FA5F0 = (s32)sprite;
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC >= arg0->unkE) * 2;
    }
    return 0;
}

void func_801A2EA8(s32 arg0, s16 arg1) {
    D_801A969C_Node *task;

    if (arg0 != 0) {
        task = func_800B2A84(&D_801A969C, func_801A2C6C);
    } else {
        task = func_800B2A84(&D_801A969C, func_801A2A18);
    }
    task->unkC = 0;
    task->unkE = arg1;
}

static s32 func_801A2F04(D_801A969C_Node *arg0) {
    func_801A2F04_scratch *work;
    BattleEffectPrim *prim;
    D_801A970C_Struct *entry;
    D_801A970C_Struct *entries = D_801A970C;
    s32 i;
    s32 live;
    s32 head;
    s16 size;
    s32 j;
    s32 count;
    s32 speed;

    work = func_800B3698(sizeof(func_801A2F04_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 51) {
        count = arg0->unkC / 20 + 1;
        for (j = 0; j < count; j++) {
            for (i = 0; i < D_801A970C_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801A970C_COUNT) {
                break;
            }
            entries[i].unk0 = 1;
            entries[i].unk4 = 0;
            entries[i].unk6 = rand() % 1664 + 512;
            work->unk48.vx = rand() % 4096 - 2048;
            work->unk48.vy = -(rand() % 1536 + 2560);
            work->unk48.vz = rand() % 4096 - 2048;
            VectorNormal(&work->unk48, &work->unk48);
            speed = rand() % 1000 + 2500;
            entries[i].unk8 = speed * work->unk48.vx >> 12;
            entries[i].unkA = speed * work->unk48.vy >> 12;
            entries[i].unkC = speed * work->unk48.vz >> 12;
            speed = rand() % 200 + 20;
            entries[i].unk10 = speed * work->unk48.vx >> 12;
            entries[i].unk12 = speed * work->unk48.vy >> 12;
            entries[i].unk14 = speed * work->unk48.vz >> 12;
            entries[i].unk18.vx = work->unk48.vx;
            entries[i].unk18.vy = work->unk48.vy;
            entries[i].unk18.vz = work->unk48.vz;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    live = 0;
    prim->dispatch = D_801A7328;
    prim->unk08.word = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = D_801A96FC.vx;
    work->unk8.t[1] = 4000;
    work->unk8.t[2] = D_801A96FC.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    work->unk68.vz = 0;
    for (i = 0; i < D_801A970C_COUNT; i++) {
        entry = &entries[i];
        if (entry->unk0 & 1) {
            work->unk48.vx = entry->unk18.vx;
            work->unk48.vy = entry->unk18.vy;
            work->unk48.vz = entry->unk18.vz;
            func_800C6F88(func_800C6EAC(&D_801A8788, &work->unk48, &work->unk58), &work->unk28, &work->unk58);
            work->unk28.t[0] = entry->unk8;
            work->unk28.t[1] = entry->unkA;
            work->unk28.t[2] = entry->unkC;
            size = entry->unk6;
            work->unk68.vy = size;
            work->unk68.vx = size >> 1;
            ScaleMatrix(&work->unk28, &work->unk68);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entry->unk4 >= 16) {
                prim->depth = (entry->unk4 - 16) << 9;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            head = D_800FA5F0;
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entry->unk4 >= 24) {
                    entry->unk0 = 0;
                } else {
                    live++;
                    entry->unk4++;
                    entry->unk8 += entry->unk10;
                    entry->unkA += entry->unk12;
                    entry->unkC += entry->unk14;
                    entry->unk10 += entry->unk10 >> 3;
                    entry->unk12 += entry->unk12 >> 3;
                    entry->unk14 += entry->unk14 >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801A2F04_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (live == 0) * 2;
    }
    return 0;
}

static s32 func_801A34A8(D_801A969C_Node *arg0) {
    func_801A2F04_scratch *work;
    BattleEffectPrim *prim;
    D_801A970C_Struct *entries = D_801A970C;
    s32 i;
    s32 live;
    s32 head;

    work = func_800B3698(sizeof(func_801A2F04_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 51 && arg0->unkC % 4 == 0) {
        for (i = 0; i < D_801A970C_COUNT; i++) {
            if (entries[i].unk0 == 0) {
                break;
            }
        }
        if (i < D_801A970C_COUNT) {
            entries[i].unk0 = 2;
            entries[i].unk4 = 0;
            entries[i].unk6 = rand() % 4096 + 1024;
            entries[i].unk14 = 0;
            entries[i].unk16 = rand() % 4 + 2;
            if (entries[i].unk16 & 1) {
                entries[i].unk16 = -entries[i].unk16;
            }
            work->unk0.vx = rand() % 4096 - 2048;
            work->unk0.vy = -(rand() % 1536 + 2560);
            work->unk0.vz = rand() % 4096 - 2048;
            VectorNormalSS(&work->unk0, &entries[i].unk18);
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    live = 0;
    prim->dispatch = D_801A7400;
    prim->unk08.word = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = D_801A96FC.vx;
    work->unk8.t[1] = 4000;
    work->unk8.t[2] = D_801A96FC.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    work->unk68.vy = 0x6000;
    for (i = 0; i < D_801A970C_COUNT; i++) {
        if (entries[i].unk0 & 2) {
            work->unk48.vx = entries[i].unk18.vx;
            work->unk48.vy = entries[i].unk18.vy;
            work->unk48.vz = entries[i].unk18.vz;
            func_800C6F88(func_800C6EAC(&D_801A8788, &work->unk48, &work->unk58) + entries[i].unk14, &work->unk28, &work->unk58);
            work->unk28.t[0] = work->unk28.t[1] = work->unk28.t[2] = 0;
            work->unk68.vx = work->unk68.vz = entries[i].unk6;
            ScaleMatrix(&work->unk28, &work->unk68);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entries[i].unk4 < 8) {
                prim->depth = ONE - (entries[i].unk4 << 9);
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            } else if (entries[i].unk4 >= 16) {
                prim->depth = (entries[i].unk4 - 16) << 9;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            head = D_800FA5F0;
            D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entries[i].unk4 >= 24) {
                    entries[i].unk0 = 0;
                } else {
                    live++;
                    entries[i].unk4++;
                    entries[i].unk14 += entries[i].unk16;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801A2F04_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (live == 0) * 2;
    }
    return 0;
}

static s32 func_801A38CC(D_801A969C_Node *arg0) {
    func_801A38CC_scratch *work;
    BattleEffectPrim *prim;
    D_801A970C_Struct *entry;
    D_801A970C_Struct *entries = D_801AA38C;
    s32 i;
    s32 live;
    s32 head;
    s32 speed;

    work = func_800B3698(sizeof(func_801A38CC_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 91 && arg0->unkC % 3 == 0) {
        for (i = 0; i < D_801AA38C_COUNT; i++) {
            if (entries[i].unk0 == 0) {
                break;
            }
        }
        if (i < D_801AA38C_COUNT) {
            entries[i].unk0 = 1;
            entries[i].unk4 = 0;
            work->unk68.vx = rand() % 4608 - 2304;
            work->unk68.vy = -(rand() % 1536 + 2560);
            work->unk68.vz = rand() % 4608 - 2304;
            VectorNormal(&work->unk68, &work->unk68);
            speed = rand() % 500 + 2500;
            entries[i].unk8 = speed * work->unk68.vx >> 12;
            entries[i].unkA = speed * work->unk68.vy >> 12;
            entries[i].unkC = speed * work->unk68.vz >> 12;
            entries[i].unk10 = rand() % 4096 + 1536;
            entries[i].unk14 = (entries[i].unk10 & 1) << 11;
            entries[i].unk12 = entries[i].unk16 = (rand() % 2048 + 4096) / 6;
            entries[i].unk18.vx = work->unk68.vx;
            entries[i].unk18.vy = work->unk68.vy;
            entries[i].unk18.vz = work->unk68.vz;
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    live = 0;
    prim->dispatch = D_801A6B30;
    prim->unk08.word = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = D_801A96FC.vx;
    work->unk8.t[1] = 3000;
    work->unk8.t[2] = D_801A96FC.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    work->unk0.vx = work->unk0.vz = 0;
    work->unk88.vz = 0;
    for (i = 0; i < D_801AA38C_COUNT; i++) {
        entry = &entries[i];
        if (entry->unk0 & 1) {
            work->unk0.vy = entry->unk14;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk68.vx = entry->unk18.vx;
            work->unk68.vy = entry->unk18.vy;
            work->unk68.vz = entry->unk18.vz;
            func_800C6F88(func_800C6EAC(&D_801A8788, &work->unk68, &work->unk78), &work->unk48, &work->unk78);
            MulMatrix2(&work->unk48, &work->unk28);
            work->unk28.t[0] = entry->unk8;
            work->unk28.t[1] = entry->unkA;
            work->unk28.t[2] = entry->unkC;
            work->unk88.vx = entry->unk10;
            work->unk88.vy = entry->unk12;
            ScaleMatrix(&work->unk28, &work->unk88);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
            if (entry->unk4 >= 12) {
                prim->depth = (entry->unk4 - 12) << 9;
                prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
            }
            head = D_801A96B0;
            D_801A96B0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entry->unk4 >= 20) {
                    entry->unk0 = 0;
                } else {
                    entry->unk4++;
                    entry->unk12 += entry->unk16;
                    entry->unk16 -= entry->unk16 / 8;
                    live++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801A38CC_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (live == 0) * 2;
    }
    return 0;
}

static s32 func_801A3E1C(D_801A969C_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0;
    RotMatrixYXZ(&pos, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800B3960(&D_800EF2D0[D_801A8864], 0xF0, 0x800, &pos);
    func_800C96E4(&pos, arg0->unk1C, -300);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A6D38;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    if (arg0->unkC < 6) {
        prim->depth = ONE - arg0->unkC * 682;
    } else if (arg0->unkC >= 344) {
        prim->depth = 0;
    } else {
        prim->depth = (arg0->unkC & 1) ? 0x800 : 0x100;
    }
    head = D_801A96B0;
    D_801A96B0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    head = D_801A96B0;
    D_801A96B0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC >= 344) {
            arg0->unk1C += arg0->unk1E;
            arg0->unk1E -= arg0->unk1E / 4;
        }
        arg0->unkC++;
        return (arg0->unkC >= 360) * 2;
    }
    return 0;
}

void func_801A4018(void) {
    D_801A969C_Node *task;

    task = func_800B2A84(&D_801A969C, func_801A3E1C);
    task->unkC = 0;
    task->unk1C = 0x800;
    task->unk1E = 0x1800;
}

static s32 func_801A4054(D_801A969C_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0;
    RotMatrixYXZ(&pos, &m);
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&m, &scale);
    func_800B3960(&D_800EF2D0[D_801A8864], 0xF0, 0x800, &pos);
    func_800C96E4(&pos, arg0->unk1C, -1000);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A6D38;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 18) {
        prim->depth = (arg0->unkC - 18) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801A96B0;
    D_801A96B0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 6;
        arg0->unkC++;
        return (arg0->unkC >= 26) * 2;
    }
    return 0;
}

void func_801A41F0(void) {
    D_801A969C_Node *task;

    func_800B3960(&D_800EF2D0[D_801A8864], 0xF0, 0x800, &D_801A96B4);
    task = func_800B2A84(&D_801A969C, func_801A4054);
    task->unkC = 0;
    task->unk10 = D_801A96B4;
    task->unk1C = task->unk1E = 0xC00;
    task->unk20 = 0xA0;
}

static s32 func_801A429C(D_801A969C_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0;
    RotMatrixYXZ(&pos, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, arg0->unk1C, -1000);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A7CF0;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 2) {
        prim->depth = ONE - arg0->unkC * 0x800;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 14) {
        prim->depth = (arg0->unkC - 14) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801A96B0;
    D_801A96B0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 5;
        arg0->unkC++;
        return (arg0->unkC >= 20) * 2;
    }
    return 0;
}

void func_801A4444(void) {
    D_801A969C_Node *task;

    task = func_800B2A84(&D_801A969C, func_801A429C);
    task->unkC = 0;
    task->unk10 = D_801A96B4;
    task->unk1C = task->unk1E = 0x255;
}

static s32 func_801A44A4(D_801A969C_Node *arg0) {
    SVECTOR pos;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = arg0->unk18;
    RotMatrixYXZ(&pos, &m);
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    func_800C96E4(&arg0->unk10, 0, 2000);
    SetRotMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801A5C90;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 63) {
        prim->depth = (arg0->unkC - 63) << 8;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801A96B0;
    D_801A96B0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        if (arg0->unkC < 16) {
            arg0->unk1C += arg0->unk1E;
            arg0->unk1E -= arg0->unk1E / 6;
        } else {
            arg0->unk1C += arg0->unk1E >> 6;
        }
        arg0->unkC++;
        return (arg0->unkC >= 79) * 2;
    }
    return 0;
}

void func_801A4640(void) {
    D_801A969C_Node *task;

    task = func_800B2A84(&D_801A969C, func_801A44A4);
    task->unkC = 0;
    func_800B3960(&D_800EF2D0[D_801A8864], 0xF1, 0, &task->unk10);
    task->unk18 = rand() % 2048;
    task->unk1A = 0x10;
    task->unk1C = task->unk1E = 0x680;
}

static s32 func_801A46F0(D_801A969C_Node *arg0) {
    func_801A2F04_scratch *work;
    BattleEffectPrim *prim;
    D_801A970C_Struct *entry;
    D_801A970C_Struct *entries = D_801A970C;
    s32 i;
    s32 live;
    s32 head;
    s32 j;
    s32 speed;
    s32 angle;

    work = func_800B3698(sizeof(func_801A2F04_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC == 0) {
        for (j = 0; j < 10; j++) {
            for (i = 0; i < D_801A970C_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801A970C_COUNT) {
                break;
            }
            entries[i].unk0 = 4;
            entries[i].unk4 = 0;
            entries[i].unk6 = j + rand() % 4;
            angle = rand() % 3400 + 348;
            work->unk48.vx = rsin(angle);
            work->unk48.vy = 0;
            work->unk48.vz = rcos(angle);
            speed = rand() % 100 + 1400;
            entries[i].unk8 = speed * work->unk48.vx >> 12;
            entries[i].unkA = 0;
            entries[i].unkC = speed * work->unk48.vz >> 12;
            entries[i].unk10 = rand() % 4096 + 2048;
            entries[i].unk14 = 0;
            entries[i].unkE = rand() % 16 + 8;
            entries[i].unk12 = entries[i].unk16 = 0xA00;
            speed = rand() % 1024 + 256;
            work->unk0.vx = speed * work->unk48.vx >> 12;
            work->unk0.vy = -(rand() % 1536 + 2560);
            work->unk0.vz = speed * work->unk48.vz >> 12;
            VectorNormalSS(&work->unk0, &entries[i].unk18);
        }
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    live = 0;
    prim->dispatch = D_801A7400;
    prim->unk08.word = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = D_801A96FC.vx;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = D_801A96FC.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    for (i = 0; i < D_801A970C_COUNT; i++) {
        entry = &entries[i];
        if (entry->unk0 & 4) {
            if (entry->unk6 == 0) {
                work->unk48.vx = entry->unk18.vx;
                work->unk48.vy = entry->unk18.vy;
                work->unk48.vz = entry->unk18.vz;
                func_800C6F88(func_800C6EAC(&D_801A8788, &work->unk48, &work->unk58) + entry->unk14, &work->unk28, &work->unk58);
                work->unk28.t[0] = entry->unk8;
                work->unk28.t[1] = entry->unkA;
                work->unk28.t[2] = entry->unkC;
                work->unk68.vx = work->unk68.vz = entry->unk10;
                work->unk68.vy = entry->unk12;
                ScaleMatrix(&work->unk28, &work->unk68);
                CompMatrix(&work->unk8, &work->unk28, &work->unk28);
                SetRotMatrix(&work->unk28);
                SetTransMatrix(&work->unk28);
                prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
                if (entry->unk4 >= 54) {
                    prim->depth = (entry->unk4 - 54) << 8;
                    prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
                }
                head = D_801A96B0;
                D_801A96B0 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
            }
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entry->unk4 >= 70) {
                    entry->unk0 = 0;
                } else {
                    if (entry->unk6 > 0) {
                        entry->unk6--;
                    } else {
                        entry->unk4++;
                        if (entry->unk4 < 8) {
                            entry->unk12 += entry->unk16;
                            entry->unk16 -= entry->unk16 / 6;
                        }
                        if (entry->unk4 >= 16) {
                            entry->unk14 += entry->unkE;
                        }
                    }
                    live++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleEffectPrim));
    func_800B36B8(sizeof(func_801A2F04_scratch));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC < 32 || live != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A4CA8(D_801A969C_Node *arg0) {
    func_801A4CA8_scratch *work;
    func_801A1724_arg0 *prim;
    D_801A970C_Struct *entry;
    D_801A970C_Struct *entries = D_801AA38C;
    s32 i;
    s32 live;
    s32 head;
    s32 j;
    s32 angle;
    s32 speed;

    work = func_800B3698(sizeof(func_801A4CA8_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 43) {
        for (j = 0; j < 10; j++) {
            for (i = 0; i < D_801AA38C_COUNT; i++) {
                if (entries[i].unk0 == 0) {
                    break;
                }
            }
            if (i >= D_801AA38C_COUNT) {
                break;
            }
            entries[i].unk0 = 1;
            entries[i].unk4 = 0;
            entries[i].unk6 = rand() % 2048 + 256;
            angle = rand() % 4096;
            work->unk48.vx = rsin(angle);
            work->unk48.vz = rcos(angle);
            speed = rand() % 1000 + 800;
            entries[i].unk8 = speed * work->unk48.vx >> 12;
            entries[i].unkA = -(rand() % 300 + 100);
            entries[i].unkC = speed * work->unk48.vz >> 12;
            speed = rand() % 390 + 80;
            entries[i].unk10 = speed * work->unk48.vx >> 12;
            entries[i].unk12 = -(rand() % 96 + 4);
            entries[i].unk14 = speed * work->unk48.vz >> 12;
            entries[i].unk18.vx = rand() % 4096 - 2048;
            entries[i].unk18.vy = rand() % 24 + 16;
            if (entries[i].unk18.vy & 1) {
                entries[i].unk18.vy = -entries[i].unk18.vy;
            }
            entries[i].unk18.vz = rand() % 4096 - 2048;
            entries[i].unk18.pad = rand() % 32 + 12;
            if (entries[i].unk18.pad & 1) {
                entries[i].unk18.pad = -entries[i].unk18.pad;
            }
        }
    }
    prim = func_800B3698(sizeof(func_801A1724_arg0));
    live = 0;
    prim->build.stream = D_801A69B8;
    *(u32 *)&prim->build.r = 0;
    work->unk0.vx = 0;
    work->unk0.vy = 0;
    work->unk0.vz = 0;
    RotMatrixYXZ(&work->unk0, &work->unk8);
    work->unk8.t[0] = D_801A96FC.vx;
    work->unk8.t[1] = 0;
    work->unk8.t[2] = D_801A96FC.vz;
    CompMatrix(&D_800F02C8, &work->unk8, &work->unk8);
    for (i = 0; i < D_801AA38C_COUNT; i++) {
        entry = &entries[i];
        if (entry->unk0 & 1) {
            work->unk0.vx = entry->unk18.vx;
            work->unk0.vy = entry->unk18.vz;
            work->unk0.vz = entry->unk18.vz;
            RotMatrixYXZ(&work->unk0, &work->unk28);
            work->unk28.t[0] = entry->unk8;
            work->unk28.t[1] = entry->unkA;
            work->unk28.t[2] = entry->unkC;
            work->unk48.vx = work->unk48.vy = work->unk48.vz = entry->unk6;
            ScaleMatrix(&work->unk28, &work->unk48);
            CompMatrix(&work->unk8, &work->unk28, &work->unk28);
            SetRotMatrix(&work->unk28);
            SetTransMatrix(&work->unk28);
            prim->build.flags = EFFECT_EMIT_SEMITRANS | EFFECT_EMIT_G_SEMITRANS | EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
            if (entry->unk4 < 4) {
                prim->build.depth = ONE - (entry->unk4 << 10);
                prim->build.flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            } else if (entry->unk4 >= 24) {
                prim->build.depth = (entry->unk4 - 24) << 9;
                prim->build.flags |= EFFECT_EMIT_DEPTH_CUE | EFFECT_EMIT_G_DEPTH_CUE;
            }
            head = D_800FA5F0;
            D_800FA5F0 = (s32)func_801A1724(prim, D_800FA5E8->ot, 2, (EffectTri *)head);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                if (entry->unk4 >= 32) {
                    entry->unk0 = 0;
                } else {
                    live++;
                    entry->unk4++;
                    entry->unk8 += entry->unk10;
                    entry->unkA += entry->unk12;
                    entry->unkC += entry->unk14;
                    entry->unk10 -= entry->unk10 >> 3;
                    entry->unk12 += entry->unk12 >> 4;
                    entry->unk14 -= entry->unk14 >> 3;
                    entry->unk18.vx += entry->unk18.vy;
                    entry->unk18.vy += entry->unk18.vy >> 4;
                    entry->unk18.vz += entry->unk18.pad;
                    entry->unk18.pad += entry->unk18.pad >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(func_801A1724_arg0));
    func_800B36B8(sizeof(func_801A4CA8_scratch));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (live == 0) * 2;
    }
    return 0;
}

static s32 func_801A52E4(D_801A969C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8((s32)(D_801A96AC + 0x18000), (u8 *)&arg0->unkE);
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

s32 func_801A5348(D_801A969C_Node *arg0) {
    arg0->unkC++;
    if (func_801A0638() == 0) {
        func_801A2980(func_801A52E4);
        return 2;
    }
    return 0;
}

static s32 func_801A538C(D_801A969C_Node *arg0) {
    s32 frame;

    CompMatrix(&D_800F02C8, &D_801A96BC, &D_801A96DC);
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            func_801A2910(D_801A8798, &D_801A96BC, &D_800EF2D0[D_801A8864]);
            func_800BD594();
            D_801ABC8C = startVibration(D_801A8538, 1, 0x80);
        }
        frame = arg0->unkC;
        if (frame >= 40) {
            frame -= 40;
            if (frame < 50) {
                if (frame == 0) {
                    func_800C2AB0(&D_800EF2D0[D_801A8864], 15);
                    D_800EF2D0[D_801A8864].flags &= ~BATTLE_SLOT_FLAG_UNK04;
                }
                if (frame >= 34) {
                    func_800C6DB4(ONE - ((frame - 34) << 8), 0);
                }
                if (frame == 0) {
                    func_801A2980(func_801A2F04);
                }
                if (frame == 10) {
                    func_801A2980(func_801A34A8);
                }
            } else {
                frame -= 50;
                if (frame < 90) {
                    if (frame == 70) {
                        func_800C2AB0(&D_800EF2D0[D_801A8864], 16);
                    }
                    D_800EF2D0[D_801A8864].pos.vy -= 55;
                    if (frame == 1) {
                        func_801A2980(func_801A38CC);
                    }
                    if (frame == 60) {
                        func_801A4018();
                    }
                } else {
                    frame -= 90;
                    if (frame < 60) {
                        if (frame == 0) {
                            D_800EF2D0[D_801A8864].pos.vy = D_801A96FC.vy;
                        }
                    } else {
                        frame -= 60;
                        if (frame < 270) {
                            if (frame == 30) {
                                func_800B32E0(0, 0x7F);
                                func_800AB3FC(D_801A8864, 1, 60);
                            }
                            if (frame == 110) {
                                func_800AB3FC(D_801A8864, 3, 60);
                            }
                            if (frame == 190) {
                                func_800AB3FC(D_801A8864, 4, 60);
                            }
                            if (frame == 239) {
                                func_801A41F0();
                            }
                            if (frame == 243) {
                                func_801A4444();
                            }
                            if (frame == 262) {
                                func_800C6D3C(7, 6, 0xC, 0xFF);
                            }
                        } else {
                            frame -= 270;
                            if (frame < 95) {
                                if (frame == 1) {
                                    func_800C4764(D_801A8690, 0, 0x80);
                                }
                                if (frame == 0) {
                                    func_800C2AB0(&D_800EF2D0[D_801A8864], 17);
                                }
                                if (frame == 8) {
                                    func_801A4640();
                                    func_801A2980(func_801A46F0);
                                }
                                if (frame == 6) {
                                    func_801A2980(func_801A4CA8);
                                }
                                if (frame == 5) {
                                    func_801A2EA8(1, 95);
                                }
                            } else {
                                frame -= 95;
                                if (frame < 60) {
                                    if (frame == 0) {
                                        func_800BFE1C(D_801A885C->anims->parts);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (arg0->unkC == 662 && isVibrationPlaying(D_801ABC8C) != 0) {
            stopVibration(D_801ABC8C);
        }
        func_801A0638();
        arg0->unkC++;
        if (arg0->unkC >= 666) {
            func_800C6DB4(0, 0);
            D_800E3D80 = D_800E3D70;
            D_800E3D88 = D_800E3D78;
            D_800F02EA = D_800FA500;
            func_800D056C(1);
            D_800EEC5C &= ~BATTLE_STATE_UNK400;
            func_801A2980(func_801A5348);
            return 2;
        }
    }
    return 0;
}

static s32 func_801A58F0(D_801A969C_Node *arg0) {
    if (func_801A074C() != 0 && !(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        if (arg0->unkC >= 50) {
            func_801A2980(func_801A538C);
            return 2;
        }
    }
    return 0;
}

static s32 func_801A5970(D_801A969C_Node *arg0) {
    s32 lba;
    s32 size;

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) || (!(D_800EEC5C & BATTLE_STATE_UNK001) && func_800C5490() >= 0)) {
        if (arg0->unkC == 0) {
            D_801A96FC = D_800EF2D0[D_801A8864].pos;
            func_800C6DB4(ONE, 0);
            D_800EF2D0[D_801A8864].pos.vy = 5000;
            D_800EF2D0[D_801A8864].flags |= BATTLE_SLOT_FLAG_UNK04;
            func_800D056C(0);
            func_800B3270(&D_801ABDE4, &D_801ABC90);
        }
        if (D_801ABC90 != 0 || arg0->unkC == 0) {
            if (arg0->unkC == 10) {
                func_8013ECA8(1, D_801A96AC);
            }
            if (arg0->unkC == 38) {
                if (func_800C5490() < 0) {
                    return 0;
                }
                func_8013ECDC(1, D_801A96AC);
                func_801A29AC(D_800E3E80);
            }
            if (arg0->unkC == 39) {
                func_8009B59C(0x2FD, &lba, &size);
                func_801A0538(lba, size, D_801A96AC + 0x18000);
            }
            arg0->unkC++;
            if (arg0->unkC >= 40) {
                func_801A2980(func_801A58F0);
                return 2;
            }
        }
    }
    return 0;
}

static s32 func_801A5BCC(D_801A969C_Node *arg0) {
    s32 done;

    D_801A96B0 = (s32)((arg0->unkC & 1) ? D_801A96AC + 0xC000 : D_801A96AC);
    done = (func_800B2B68(&D_801A969C) == 0) * 2;
    arg0->unkC++;
    return done;
}
