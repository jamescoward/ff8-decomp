#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "effect/effect_303_20E0.h"
#include "battle/bc_object1.h"
#include "battle/bc_object5.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "peripherals/vibration.h"
#include "effect/effect_303_30B0.h"
#include "effect/gte_func_801A459C.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801A92A4_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801A92A4_Struct_Unk8 unk8[1];
} D_801A92A4_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A5690_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A5738_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s32 *unkC;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s32 unk20[70];
} func_801A5850_arg0;

// The rotation of a matrix, copied as words.
typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ u16 unk10;
} func_801A30DC_ret_Unk14;

typedef union {
    /** 0x00 */ s32 word;
    /** 0x00 */ u16 half[2];
} func_801A30DC_ret_Unk48;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ func_801A30DC_ret_Unk14 unk14;
    /** 0x28 */ s16 unk28[4][3];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ func_801A30DC_ret_Unk48 unk48;
} func_801A30DC_ret;

#define FUNC_801A30DC_COUNT 128

#define FUNC_801A3AB8_FLAG_2 0x2
#define FUNC_801A3AB8_FLAG_4 0x4
#define FUNC_801A3AB8_FLAG_8 0x8
#define FUNC_801A3AB8_FLAG_10 0x10
#define FUNC_801A3AB8_FLAG_20 0x20
#define FUNC_801A3AB8_FLAG_40 0x40
#define FUNC_801A3AB8_FLAG_80 0x80

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x000E */ u8 padE[0x2];
    /** 0x0010 */ s32 unk10;
    /** 0x0014 */ SVECTOR unk14;
    /** 0x001C */ func_801A30DC_ret *unk1C;
    /** 0x0020 */ func_801A30DC_ret unk20[FUNC_801A30DC_COUNT];
    /** 0x2620 */ s32 unk2620[104];
} func_801A5B68_arg0;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
    /** 0x8 */ SVECTOR unk8[1];
} func_801A30DC_arg0_Unk0;

typedef union {
    /** 0x00 */ MATRIX mtx;
    /** 0x00 */ func_801A30DC_ret_Unk14 rot;
} func_801A30DC_arg0_Unk3C;

typedef struct {
    /** 0x00 */ func_801A30DC_arg0_Unk0 *unk0;
    /** 0x04 */ func_801A5B68_arg0 *unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 *unkC;
    /** 0x10 */ s32 *unk10;
    /** 0x14 */ SVECTOR unk14[4];
    /** 0x34 */ SVECTOR unk34;
    /** 0x3C */ func_801A30DC_arg0_Unk3C *unk3C;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ VECTOR unk48;
} func_801A30DC_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A3174_rec;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
} func_801A3484_rec;

typedef struct {
    /** 0x0000 */ func_801A5B68_arg0 unk0;
    /** 0x27C0 */ func_801A5850_arg0 unk27C0[4];
    /** 0x2CA0 */ func_801A5738_arg0 unk2CA0[64];
    /** 0x35A0 */ func_801A5690_arg0 unk35A0[8];
    /** 0x3640 */ D_801A92A4_Struct unk3640;
    /** 0x3650 */ u8 pad3650[0x38];
    /** 0x3688 */ SVECTOR unk3688[1024];
    /** 0x5688 */ u8 unk5688[2][0x10000];
} D_801A92A8_Struct;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A5F90_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 pad9;
    /** 0x0A */ u16 unkA;
} func_801A4FDC_Unk4;

#define FUNC_801A4FDC_UNK4_UNK6_FLAG_1 0x1
#define FUNC_801A4FDC_UNK4_UNK6_FLAG_2 0x2
#define FUNC_801A4FDC_UNK4_UNK6_FLAG_4 0x4
#define FUNC_801A4FDC_UNK4_UNK6_FLAG_8 0x8
#define FUNC_801A4FDC_UNK4_UNK6_FLAG_10 0x10

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A4FDC_Unk4 *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ func_801A4FDC_Unk4 unk1C[4];
    /** 0x4C */ s32 unk4C;
    /** 0x50 */ u8 pad50[0x4];
    /** 0x54 */ s32 unk54;
    /** 0x58 */ u8 pad58[0x4];
    /** 0x5C */ CVECTOR unk5C;
    /** 0x60 */ u16 unk60;
    /** 0x62 */ u16 unk62;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ s32 unk68;
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ DR_TWIN unk74;
    /** 0x80 */ DR_TWIN unk80;
    /** 0x8C */ s16 *unk8C;
    /** 0x90 */ func_801A4FDC_Unk4 *unk90;
    /** 0x94 */ POLY_FT3 *unk94;
    /** 0x98 */ DR_TWIN *unk98;
} func_801A4FDC_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_801A4FDC_arg1 unk20;
} func_801A530C_work;

extern BattleSpriteAnim D_801A630C;
extern BattleSpriteAnim D_801A641C;
extern s32 D_801A6560[];
extern s32 D_801A6D28[];
extern s32 D_801A7058[];
extern s32 D_801A7388[];
extern EffectPoseModel D_801A74C0;
extern EffectPoseModel D_801A7FE0;
extern u8 D_801A8F74[];
extern u8 D_801A906C[];
extern u8 D_801A90DC[];
extern EffectAnimSet *D_801A91F0;
extern BattleEffectSlot *D_801A91F4;
extern BattleEffectSlot *D_801A91F8;
extern func_800B2A84_List D_801A91FC;
extern func_800B2A84_List D_801A920C;
extern func_800B2A84_List D_801A921C;
extern func_800B2A84_List D_801A922C;
extern func_800B2A84_List D_801A923C;
extern func_801A5F90_arg0 D_801A924C;
extern s32 D_801A9264;
extern SVECTOR D_801A9268;
extern SVECTOR D_801A9270;
extern SVECTOR D_801A9278;
extern SVECTOR D_801A9280;
extern SVECTOR D_801A9288;
extern SVECTOR D_801A9290;
extern D_801A92A8_Struct *D_801A92A0;
extern D_801A92A8_Struct D_801A92A8;

void func_801A3810(func_801A30DC_arg0 *arg0);
void func_801A3AB8(func_801A5B68_arg0 *arg0);
static void func_801A4420(func_801A4FDC_arg1 *arg0, u32 *arg1, s32 arg2);
void func_801A4FDC(EffectMesh *arg0, func_801A4FDC_arg1 *arg1, u32 *arg2, s32 arg3);
void func_801A518C(func_801A4FDC_arg1 *arg0);
static void func_801A530C(BattleEffectSlot *arg0, RECT *arg1, s16 arg2, s32 arg3, s32 arg4, CVECTOR *arg5);
s32 func_801A5690(func_801A5690_arg0 *arg0);
s32 func_801A5738(func_801A5738_arg0 *arg0);
s32 func_801A5850(func_801A5850_arg0 *arg0);
s32 func_801A5B68(func_801A5B68_arg0 *arg0);
s32 func_801A5F90(func_801A5F90_arg0 *arg0);

extern D_801A92A4_Struct *D_801A92A4;

s32 func_801A30B0(void);
void func_801A40BC(s32 arg0);
static void func_801A3E90(func_801A5B68_arg0 *arg0);
static void func_801A41C4(void);
static s32 func_801A42F8(s32 arg0);

s32 func_801A30B0(void) {
    // The match needs the multiplication by 125 written out.
    return D_801A9264 = (D_801A9264 * 128 - D_801A9264 - D_801A9264 - D_801A9264 + 14) & 0x7FFF;
}

// The match needs the goto here: the part that hands out a record comes before the search.
func_801A30DC_ret *func_801A30DC(func_801A30DC_arg0 *arg0) {
    func_801A5B68_arg0 *task = arg0->unk4;
    func_801A30DC_ret *rec = task->unk1C;
    s32 i;

    if (rec->unk0.pad == 0) {
    found:
        task->unk1C = rec >= &task->unk20[FUNC_801A30DC_COUNT - 1] ? task->unk20 : rec + 1;
        rec->unk8.pad = (func_801A30B0() & 7) + 12;
        return rec;
    }
    rec = task->unk20;
    for (i = FUNC_801A30DC_COUNT; i != 0; i--, rec++) { // the match needs the count to go down
        if (rec->unk0.pad == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A3174(func_801A30DC_arg0 *arg0) {
    s32 *stream = arg0->unk10;
    s32 count = *stream;
    func_801A3174_rec *src;
    func_801A30DC_ret *rec;
    func_801A30DC_ret_Unk14 *rot;
    s16 x;
    s16 y;
    s16 z;
    s32 i;

    arg0->unk10 = stream + 1;
    src = (func_801A3174_rec *)arg0->unk10;
    for (i = 0; i < count; i++, src++) {
        rec = func_801A30DC(arg0);
        if (rec != NULL) {
            rec->unk10 = src->unk0;
            // unk4 counts in words, half a vertex.
            arg0->unk14[0] = *(SVECTOR *)&arg0->unkC[src->unk4[0]];
            arg0->unk14[1] = *(SVECTOR *)&arg0->unkC[src->unk4[1]];
            arg0->unk14[2] = *(SVECTOR *)&arg0->unkC[src->unk4[2]];
            rec->unk0.vx = x = (arg0->unk14[0].vx + arg0->unk14[1].vx + arg0->unk14[2].vx) / 3;
            rec->unk0.vy = y = (arg0->unk14[0].vy + arg0->unk14[1].vy + arg0->unk14[2].vy) / 3;
            rec->unk0.vz = z = (arg0->unk14[0].vz + arg0->unk14[1].vz + arg0->unk14[2].vz) / 3;
            rec->unk0.pad = 1;
            rec->unk28[0][0] = arg0->unk14[0].vx - x;
            rec->unk28[0][1] = arg0->unk14[0].vy - y;
            rec->unk28[0][2] = arg0->unk14[0].vz - z;
            rec->unk28[1][0] = arg0->unk14[1].vx - x;
            rec->unk28[1][1] = arg0->unk14[1].vy - y;
            rec->unk28[1][2] = arg0->unk14[1].vz - z;
            rec->unk28[2][0] = arg0->unk14[2].vx - x;
            rec->unk28[2][1] = arg0->unk14[2].vy - y;
            rec->unk28[2][2] = arg0->unk14[2].vz - z;
            rec->unk8.vx = (x - arg0->unk34.vx) >> arg0->unk8;
            rec->unk8.vy = (y - arg0->unk34.vy) >> arg0->unk8;
            rec->unk8.vz = (z - arg0->unk34.vz) >> arg0->unk8;
            rec->unk40 = src->unkC;
            rec->unk44 = src->unk10;
            rec->unk48.half[0] = src->unkA;
            rot = &arg0->unk3C[func_801A30B0() & 0x3F].rot;
            rec->unk14.words[0] = rot->words[0];
            rec->unk14.words[1] = rot->words[1];
            rec->unk14.words[2] = rot->words[2];
            rec->unk14.words[3] = rot->words[3];
            rec->unk14.unk10 = rot->unk10;
        }
    }
    arg0->unk10 = (s32 *)src;
}

void func_801A3484(func_801A30DC_arg0 *arg0) {
    s32 *stream = arg0->unk10;
    s32 count = *stream;
    func_801A3484_rec *src;
    func_801A30DC_ret *rec;
    func_801A30DC_ret_Unk14 *rot;
    s16 x;
    s16 y;
    s16 z;
    s32 i;

    arg0->unk10 = stream + 1;
    src = (func_801A3484_rec *)arg0->unk10;
    for (i = 0; i < count; i++, src++) {
        rec = func_801A30DC(arg0);
        if (rec != NULL) {
            rec->unk10 = src->unk0;
            // unk4 counts in words, half a vertex.
            arg0->unk14[0] = *(SVECTOR *)&arg0->unkC[src->unk4[0]];
            arg0->unk14[1] = *(SVECTOR *)&arg0->unkC[src->unk4[1]];
            arg0->unk14[2] = *(SVECTOR *)&arg0->unkC[src->unk4[2]];
            arg0->unk14[3] = *(SVECTOR *)&arg0->unkC[src->unk4[3]];
            rec->unk0.vx = x = (arg0->unk14[0].vx + arg0->unk14[1].vx + arg0->unk14[2].vx + arg0->unk14[3].vx) / 4;
            rec->unk0.vy = y = (arg0->unk14[0].vy + arg0->unk14[1].vy + arg0->unk14[2].vy + arg0->unk14[3].vy) / 4;
            rec->unk0.vz = z = (arg0->unk14[0].vz + arg0->unk14[1].vz + arg0->unk14[2].vz + arg0->unk14[3].vz) / 4;
            rec->unk0.pad = 2;
            rec->unk28[0][0] = arg0->unk14[0].vx - x;
            rec->unk28[0][1] = arg0->unk14[0].vy - y;
            rec->unk28[0][2] = arg0->unk14[0].vz - z;
            rec->unk28[1][0] = arg0->unk14[1].vx - x;
            rec->unk28[1][1] = arg0->unk14[1].vy - y;
            rec->unk28[1][2] = arg0->unk14[1].vz - z;
            rec->unk28[2][0] = arg0->unk14[2].vx - x;
            rec->unk28[2][1] = arg0->unk14[2].vy - y;
            rec->unk28[2][2] = arg0->unk14[2].vz - z;
            rec->unk28[3][0] = arg0->unk14[3].vx - x;
            rec->unk28[3][1] = arg0->unk14[3].vy - y;
            rec->unk28[3][2] = arg0->unk14[3].vz - z;
            rec->unk8.vx = (x - arg0->unk34.vx) >> arg0->unk8;
            rec->unk8.vy = (y - arg0->unk34.vy) >> arg0->unk8;
            rec->unk8.vz = (z - arg0->unk34.vz) >> arg0->unk8;
            rec->unk40 = src->unkC;
            rec->unk44 = src->unk10;
            rec->unk48.word = src->unk14;
            rot = &arg0->unk3C[func_801A30B0() & 0x3F].rot;
            rec->unk14.words[0] = rot->words[0];
            rec->unk14.words[1] = rot->words[1];
            rec->unk14.words[2] = rot->words[2];
            rec->unk14.words[3] = rot->words[3];
            rec->unk14.unk10 = rot->unk10;
        }
    }
    arg0->unk10 = (s32 *)src;
}

void func_801A3810(func_801A30DC_arg0 *arg0) {
    s16 minX;
    s16 minY;
    s16 minZ;
    s16 maxX;
    s16 maxY;
    s16 maxZ;
    SVECTOR *dst;
    SVECTOR *src;
    func_801A30DC_arg0_Unk3C *rots;
    s32 *stream;
    s32 i;

    minX = minY = minZ = 0x7FFF;
    maxX = maxY = maxZ = -0x7FFF;
    dst = D_801A9260;
    src = arg0->unk0->unk8;
    arg0->unkC = (s32 *)dst;
    stream = (s32 *)arg0->unk0; // the match needs the vertex count read through stream, not through unk0
    i = stream[1];
    // The match needs the count to go down.
    do {
        gte_ldv0(src);
        gte_rt();
        src++;
        gte_stsv(&arg0->unk14[0]);
        if (arg0->unk14[0].vx < minX) {
            minX = arg0->unk14[0].vx;
        }
        if (arg0->unk14[0].vx > maxX) {
            maxX = arg0->unk14[0].vx;
        }
        if (arg0->unk14[0].vy < minY) {
            minY = arg0->unk14[0].vy;
        }
        if (arg0->unk14[0].vy > maxY) {
            maxY = arg0->unk14[0].vy;
        }
        if (arg0->unk14[0].vz < minZ) {
            minZ = arg0->unk14[0].vz;
        }
        if (arg0->unk14[0].vz > maxZ) {
            maxZ = arg0->unk14[0].vz;
        }
        *dst++ = arg0->unk14[0];
        i--;
    } while (i != 0);
    rots = (func_801A30DC_arg0_Unk3C *)dst;
    arg0->unk34.vx = (minX + maxX) / 2;
    arg0->unk34.vy = (minY + maxY) / 2;
    arg0->unk34.vz = (minZ + maxZ) / 2;
    arg0->unk3C = rots;
    for (i = 64; i != 0; i--, rots++) { // the match needs the count to go down
        arg0->unk40.vx = (rand() & 0x1FF) - 256;
        arg0->unk40.vy = (rand() & 0x1FF) - 256;
        arg0->unk40.vz = (rand() & 0x1FF) - 256;
        RotMatrix(&arg0->unk40, &rots->mtx);
        arg0->unk48.vx = arg0->unk48.vy = arg0->unk48.vz = 3969 - (rand() & 0xFF);
        ScaleMatrix(&rots->mtx, &arg0->unk48);
    }
    stream = (s32 *)arg0->unk0;
    stream = GET_OFFSET(s32, stream, *stream);
    arg0->unk10 = &stream[2];
    if (stream[2] != 0) {
        func_801A3174(arg0);
    } else {
        arg0->unk10 = &stream[3];
    }
    if (*arg0->unk10 != 0) {
        func_801A3484(arg0);
    }
}

void func_801A3AB8(func_801A5B68_arg0 *arg0) {
    SVECTOR *pos;
    func_801A30DC_ret *rec;
    POLY_FT4 *poly;
    s32 clip;
    s32 i;

    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    pos = func_800B3698(sizeof(SVECTOR));
    for (rec = arg0->unk20, i = 127; i != -1; rec++, i--) {
        poly = D_801A9260;
        if (rec->unk0.pad == 0) {
            continue;
        }
        pos->vx = rec->unk0.vx + rec->unk28[0][0];
        pos->vy = rec->unk0.vy + rec->unk28[0][1];
        pos->vz = rec->unk0.vz + rec->unk28[0][2];
        gte_ldv0(pos);
        pos->vx = rec->unk0.vx + rec->unk28[1][0];
        pos->vy = rec->unk0.vy + rec->unk28[1][1];
        pos->vz = rec->unk0.vz + rec->unk28[1][2];
        gte_ldv1(pos);
        pos->vx = rec->unk0.vx + rec->unk28[2][0];
        pos->vy = rec->unk0.vy + rec->unk28[2][1];
        pos->vz = rec->unk0.vz + rec->unk28[2][2];
        gte_ldv2(pos);
        gte_rtpt();
        *(s32 *)&poly->u0 = rec->unk40;
        *(s32 *)&poly->u1 = rec->unk44;
        *(u16 *)&poly->u2 = rec->unk48.half[0];
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        // Read unsigned, a point left of the screen or above it is past the other edge too.
        clip = (u16)poly->x0 > 320;
        if ((u16)poly->x1 > 320) {
            clip |= FUNC_801A3AB8_FLAG_2;
        }
        if ((u16)poly->x2 > 320) {
            clip |= FUNC_801A3AB8_FLAG_4;
        }
        if ((u16)poly->y0 > 216) {
            clip |= FUNC_801A3AB8_FLAG_10;
        }
        if ((u16)poly->y1 > 216) {
            clip |= FUNC_801A3AB8_FLAG_20;
        }
        if ((u16)poly->y2 > 216) {
            clip |= FUNC_801A3AB8_FLAG_40;
        }
        if (rec->unk0.pad == 2) {
            pos->vx = rec->unk0.vx + rec->unk28[3][0];
            pos->vy = rec->unk0.vy + rec->unk28[3][1];
            pos->vz = rec->unk0.vz + rec->unk28[3][2];
            gte_ldv0(pos);
            gte_rtps();
            *(u16 *)&poly->u3 = rec->unk48.half[1];
            gte_stsxy(&poly->x3);
            gte_avsz4();
            if ((u16)poly->x3 > 320) {
                clip |= FUNC_801A3AB8_FLAG_8;
            }
            if ((u16)poly->y3 > 216) {
                clip |= FUNC_801A3AB8_FLAG_80;
            }
            if ((clip & 0xF) == 0xF || (clip & 0xF0) == 0xF0) {
                continue;
            }
            gte_stotz(pos);
            if (pos->vx <= 0) {
                continue;
            }
            setlen(poly, 9);
            *(s32 *)&poly->r0 = rec->unk10;
            D_801A9260 = (POLY_FT4 *)D_801A9260 + 1;
        } else {
            gte_avsz3();
            if ((clip & 7) == 7 || (clip & 0x70) == 0x70) {
                continue;
            }
            setlen(poly, 7);
            *(s32 *)&poly->r0 = rec->unk10;
            gte_stotz(pos);
            if (pos->vx <= 0) {
                continue;
            }
            D_801A9260 = (POLY_FT3 *)D_801A9260 + 1;
        }
        addPrim(&D_800FA5E8->unk0000[pos->vx >> 2], poly);
    }
    func_800B36B8(sizeof(SVECTOR));
}

// The match needs the goto here: the check for a collapsed shape jumps back to the part that frees the record.
static void func_801A3E90(func_801A5B68_arg0 *arg0) {
    func_801A30DC_ret *rec;
    s32 i;

    // The match needs the count to go down.
    for (i = FUNC_801A30DC_COUNT, rec = arg0->unk20; i != 0; rec++, i--) {
        if (rec->unk0.pad == 0) {
            continue;
        }
        if (--rec->unk8.pad == 0) {
        release:
            rec->unk0.pad = 0;
            arg0->unk1C = rec;
            continue;
        }
        gte_SetRotMatrix(&rec->unk14);
        gte_ldv0(rec->unk28[0]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(rec->unk28[0]);
        gte_func_801A459C(rec->unk28[1]);
        gte_mvmva(1, 0, 0, 3, 0);
        if (rec->unk28[0][0] == 0 && rec->unk28[0][1] == 0 && rec->unk28[0][2] == 0) {
            goto release;
        }
        gte_stsv(rec->unk28[1]);
        gte_ldv0(rec->unk28[2]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(rec->unk28[2]);
        gte_func_801A459C(rec->unk28[3]);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stsv(rec->unk28[3]);
        rec->unk0.vx += rec->unk8.vx;
        rec->unk0.vy += rec->unk8.vy;
        rec->unk0.vz += rec->unk8.vz;
        rec->unk8.vy += 30;
        if (rec->unk0.vy >= 0) {
            rec->unk8.vy = -rec->unk8.vy >> 1;
        }
    }
}

void func_801A4084(D_801A92A4_Struct *arg0) {
    D_801A92A4 = arg0;
    arg0->unk0 = 0;
    D_801A92A4->unk1 = 0;
    D_801A92A4->unk3 = D_801A92A4->unk4 = 0;
    D_801A92A4->unk2 = 1;
}

void func_801A40BC(s32 arg0) {
    D_801A92A4_Struct_Unk8 *entry = &D_801A92A4->unk8[D_801A92A4->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801A92A4->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801A92A4->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801A92A4->unk2);
        D_801A92A4->unk1 = entry->unk0 - 3;
    } else {
        D_801A92A4->unk1 = 0;
    }
    D_801A92A4->unk4++;
    D_801A92A4->unk0 = 0;
}

void func_801A418C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801A92A4_Struct *list = D_801A92A4;
    D_801A92A4_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

static void func_801A41C4(void) {
    D_801A92A4_Struct_Unk8 *entry;

    if (D_801A92A4->unk0 != 0) {
        return;
    }
    if (D_801A92A4->unk4 < D_801A92A4->unk3) {
        entry = &D_801A92A4->unk8[D_801A92A4->unk4];
        if (D_801A92A4->unk1 != 0) {
            D_801A92A4->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A40BC);
            D_801A92A4->unk0 = 1;
        }
    } else if (D_801A92A4->unk1 != 0) {
        D_801A92A4->unk1--;
    }
}

s32 func_801A4270(void) {
    if (D_801A92A4->unk3 != D_801A92A4->unk4 || D_801A92A4->unk0 != 0 || D_801A92A4->unk2 == 0 || D_801A92A4->unk1 != 0) {
        func_801A41C4();
        return 1;
    }
    D_801A92A4->unk3 = D_801A92A4->unk4 = 0;
    D_801A92A4->unk2 = 1;
    return 0;
}

static s32 func_801A42F8(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

static s32 func_801A438C(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801A92A4->unk4 && D_801A92A4->unk2 != 0 && D_801A92A4->unk1 == 0) || arg0 + 1 < D_801A92A4->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A41C4();
    }
    return ready;
}

static void func_801A4420(func_801A4FDC_arg1 *arg0, u32 *arg1, s32 arg2) {
    EffectMeshTri *tri = (EffectMeshTri *)arg0->unk0;
    EffectMeshQuad *quad;
    POLY_FT3 *ft3 = arg0->unk94;
    POLY_FT4 *ft4;
    POLY_FT3 *base3;
    POLY_FT4 *base4;
    func_801A4FDC_Unk4 *verts = arg0->unk4;
    DR_TWIN *twin;
    u32 *ot;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 z3;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 min;
    s32 i;

    for (i = 0; i < arg0->unk8; i++, tri++) {
        arg0->unk1C[0] = verts[tri->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[tri->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[tri->idx2 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) < 16 &&
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk4C);
            if (arg0->unk4C >= 0) {
                z0 = arg0->unk1C[0].unk4;
                z1 = arg0->unk1C[1].unk4;
                z2 = arg0->unk1C[2].unk4;
                gte_ldsz3(z0, z1, z2);
                gte_avsz3();
                twin = arg0->unk98++;
                *twin = arg0->unk74;
                gte_stotz(&arg0->unk54);
                ot = &arg1[arg0->unk54 >> arg2];
                addPrim(ot, twin);
                ft3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&ft3->r0 = *(u32 *)&arg0->unk5C | EFFECT_PRIM_CODE(0x26);
                *(u32 *)&ft3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                u0 = arg0->unk1C[0].unk7;
                min = u0;
                u1 = arg0->unk1C[1].unk7;
                if (u1 < min) {
                    min = u1;
                }
                u2 = arg0->unk1C[2].unk7;
                if (u2 < min) {
                    min = u2;
                }
                if (((u0 - min) | (u1 - min) | (u2 - min)) > 128) {
                    u0 = (u0 - 128) & 0xFF;
                    u1 = (u1 - 128) & 0xFF;
                    u2 = (u2 - 128) & 0xFF;
                }
                u0 += arg0->unk68;
                u1 += arg0->unk68;
                u2 += arg0->unk68;
                if ((u0 | u1 | u2) >= 256) {
                    ft3->u0 = u0 - arg0->unk6C;
                    ft3->u1 = u1 - arg0->unk6C;
                    ft3->u2 = u2 - arg0->unk6C;
                } else {
                    ft3->u0 = u0;
                    ft3->u1 = u1;
                    ft3->u2 = u2;
                }
                v0 = arg0->unk1C[0].unk8;
                min = v0;
                v1 = arg0->unk1C[1].unk8;
                if (v1 < min) {
                    min = v1;
                }
                v2 = arg0->unk1C[2].unk8;
                if (v2 < min) {
                    min = v2;
                }
                if (((v0 - min) | (v1 - min) | (v2 - min)) > 128) {
                    v0 = (v0 - 128) & 0xFF;
                    v1 = (v1 - 128) & 0xFF;
                    v2 = (v2 - 128) & 0xFF;
                }
                v0 += arg0->unk64;
                v1 += arg0->unk64;
                v2 += arg0->unk64;
                if ((v0 | v1 | v2) >= 256) {
                    ft3->v0 = v0 - arg0->unk70;
                    ft3->v1 = v1 - arg0->unk70;
                    ft3->v2 = v2 - arg0->unk70;
                } else {
                    ft3->v0 = v0;
                    ft3->v1 = v1;
                    ft3->v2 = v2;
                }
                ft3->clut = arg0->unk60;
                ft3->tpage = arg0->unk62;
                addPrim(ot, ft3);
                twin = arg0->unk98++;
                *twin = arg0->unk80;
                addPrim(ot, twin);
                base3 = (POLY_FT3 *)arg0->unk98;
                arg0->unk98 = (DR_TWIN *)(base3 + 1);
                base3->tag = EFFECT_PRIM_TAG(POLY_FT3);
                *(u32 *)&base3->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x24);
                *(u32 *)&base3->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&base3->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&base3->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&base3->u0 = tri->uv0;
                *(u32 *)&base3->u1 = *(u32 *)&tri->uv1;
                *(u16 *)&base3->u2 = tri->uv2;
                addPrim(ot, base3);
                ft3++;
            }
        }
    }
    quad = (EffectMeshQuad *)tri;
    ft4 = (POLY_FT4 *)ft3;
    for (i = 0; i < arg0->unkA; i++, quad++) {
        arg0->unk1C[0] = verts[quad->idx0 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[1] = verts[quad->idx1 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[2] = verts[quad->idx2 & EFFECT_MESH_INDEX_MASK];
        arg0->unk1C[3] = verts[quad->idx3 & EFFECT_MESH_INDEX_MASK];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6 | arg0->unk1C[3].unk6) < 16 &&
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6 & arg0->unk1C[3].unk6) == 0) {
            gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
            gte_nclip();
            gte_stopz(&arg0->unk4C);
            if (arg0->unk4C >= 0) {
                z0 = arg0->unk1C[0].unk4;
                z1 = arg0->unk1C[1].unk4;
                z2 = arg0->unk1C[2].unk4;
                z3 = arg0->unk1C[3].unk4;
                gte_ldsz4(z0, z1, z2, z3);
                gte_avsz4();
                twin = arg0->unk98;
                *twin = arg0->unk74;
                gte_stotz(&arg0->unk54);
                ot = &arg1[arg0->unk54 >> arg2];
                addPrim(ot, twin);
                arg0->unk98++;
                ft4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&ft4->r0 = *(u32 *)&arg0->unk5C | EFFECT_PRIM_CODE(0x2E);
                *(u32 *)&ft4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&ft4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&ft4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&ft4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                u0 = arg0->unk1C[0].unk7;
                min = u0;
                u1 = arg0->unk1C[1].unk7;
                if (u1 < min) {
                    min = u1;
                }
                u2 = arg0->unk1C[2].unk7;
                if (u2 < min) {
                    min = u2;
                }
                u3 = arg0->unk1C[3].unk7;
                if (u3 < min) {
                    min = u3;
                }
                if (((u0 - min) | (u1 - min) | (u2 - min) | (u3 - min)) > 128) {
                    u0 = (u0 - 128) & 0xFF;
                    u1 = (u1 - 128) & 0xFF;
                    u2 = (u2 - 128) & 0xFF;
                    u3 = (u3 - 128) & 0xFF;
                }
                u0 += arg0->unk68;
                u1 += arg0->unk68;
                u2 += arg0->unk68;
                u3 += arg0->unk68;
                if ((u0 | u1 | u2 | u3) >= 256) {
                    ft4->u0 = u0 - arg0->unk6C;
                    ft4->u1 = u1 - arg0->unk6C;
                    ft4->u2 = u2 - arg0->unk6C;
                    ft4->u3 = u3 - arg0->unk6C;
                } else {
                    ft4->u0 = u0;
                    ft4->u1 = u1;
                    ft4->u2 = u2;
                    ft4->u3 = u3;
                }
                v0 = arg0->unk1C[0].unk8;
                min = v0;
                v1 = arg0->unk1C[1].unk8;
                if (v1 < min) {
                    min = v1;
                }
                v2 = arg0->unk1C[2].unk8;
                if (v2 < min) {
                    min = v2;
                }
                v3 = arg0->unk1C[3].unk8;
                if (v3 < min) {
                    min = v3;
                }
                if (((v0 - min) | (v1 - min) | (v2 - min) | (v3 - min)) > 128) {
                    v0 = (v0 - 128) & 0xFF;
                    v1 = (v1 - 128) & 0xFF;
                    v2 = (v2 - 128) & 0xFF;
                    v3 = (v3 - 128) & 0xFF;
                }
                v0 += arg0->unk64;
                v1 += arg0->unk64;
                v2 += arg0->unk64;
                v3 += arg0->unk64;
                if ((v0 | v1 | v2 | v3) >= 256) {
                    ft4->v0 = v0 - arg0->unk70;
                    ft4->v1 = v1 - arg0->unk70;
                    ft4->v2 = v2 - arg0->unk70;
                    ft4->v3 = v3 - arg0->unk70;
                } else {
                    ft4->v0 = v0;
                    ft4->v1 = v1;
                    ft4->v2 = v2;
                    ft4->v3 = v3;
                }
                ft4->clut = arg0->unk60;
                ft4->tpage = arg0->unk62;
                addPrim(ot, ft4);
                twin = arg0->unk98;
                *twin = arg0->unk80;
                addPrim(ot, twin);
                arg0->unk98++;
                base4 = (POLY_FT4 *)arg0->unk98;
                arg0->unk98 = (DR_TWIN *)(base4 + 1);
                base4->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&base4->r0 = arg0->unk14 | EFFECT_PRIM_CODE(0x2C);
                *(u32 *)&base4->x0 = *(u32 *)&arg0->unk1C[0].unk0;
                *(u32 *)&base4->x1 = *(u32 *)&arg0->unk1C[1].unk0;
                *(u32 *)&base4->x2 = *(u32 *)&arg0->unk1C[2].unk0;
                *(u32 *)&base4->x3 = *(u32 *)&arg0->unk1C[3].unk0;
                *(u32 *)&base4->u0 = quad->uv0;
                *(u32 *)&base4->u1 = *(u32 *)&quad->uv1;
                *(u16 *)&base4->u2 = quad->uv2;
                *(u16 *)&base4->u3 = quad->uv3;
                addPrim(ot, base4);
                ft4++;
            }
        }
    }
    arg0->unk94 = (POLY_FT3 *)ft4;
}

void func_801A4FDC(EffectMesh *arg0, func_801A4FDC_arg1 *arg1, u32 *arg2, s32 arg3) {
    u32 *offsets;
    EffectJoint *joints;
    MATRIX *mtx;
    s32 count;
    s32 n;
    s32 i;
    s32 j;

    joints = arg0->skeleton->joints;
    offsets = arg0->parts;
    count = *offsets++;
    for (i = 0; i < count; i++) {
        arg1->unk8C = (s16 *)((u8 *)arg0->parts + *offsets++);
        if (arg1->unk18 & (1 << i)) {
            arg1->unk90 = arg1->unk4;
            n = *arg1->unk8C++;
            for (j = 0; j < n; j++) {
                mtx = &joints[*arg1->unk8C++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                func_801A518C(arg1);
            }
            // The address is rounded up as an integer; pointers are 32 bits wide here.
            arg1->unk8C = (s16 *)(((u32)arg1->unk8C + 3) & ~3);
            arg1->unk8 = *arg1->unk8C++;
            arg1->unkA = *arg1->unk8C;
            arg1->unk8C += 5;
            arg1->unk0 = arg1->unk8C;
            func_801A4420(arg1, arg2, arg3);
        }
    }
}

#ifdef NON_MATCHING
void func_801A518C(func_801A4FDC_arg1 *arg0) {
    VECTOR ir;
    s16 *src = arg0->unk8C;
    func_801A4FDC_Unk4 *dst = arg0->unk90;
    s32 count = *src++;
    s32 i;

    for (i = 0; i < count; i++) {
        gte_func_801A459C(src);
        gte_rtps();
        src += 3;
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz(&arg0->unk1C[0].unk4); // stores a word, which clears the flags as well
        if (arg0->unk1C[0].unk4 <= 0) {
            dst->unk6 = FUNC_801A4FDC_UNK4_UNK6_FLAG_10;
        } else {
            if (arg0->unk1C[0].unk0 < arg0->unkC) {
                arg0->unk1C[0].unk6 |= FUNC_801A4FDC_UNK4_UNK6_FLAG_1;
            } else if (arg0->unk1C[0].unk0 >= arg0->unk10) {
                arg0->unk1C[0].unk6 |= FUNC_801A4FDC_UNK4_UNK6_FLAG_2;
            }
            if (arg0->unk1C[0].unk2 < arg0->unkE) {
                arg0->unk1C[0].unk6 |= FUNC_801A4FDC_UNK4_UNK6_FLAG_4;
            } else if (arg0->unk1C[0].unk2 >= arg0->unk12) {
                arg0->unk1C[0].unk6 |= FUNC_801A4FDC_UNK4_UNK6_FLAG_8;
            }
            gte_stlvl(&ir);
            arg0->unk1C[0].unk7 = ir.vx >> 3;
            arg0->unk1C[0].unk8 = ir.vy >> 3;
            *dst = arg0->unk1C[0];
        }
        dst++;
    }
    arg0->unk8C = src;
    arg0->unk90 = dst;
}
#else
INCLUDE_ASM("asm/ovl/effect_303/nonmatchings/effect_303_30B0", func_801A518C);
#endif

static void func_801A530C(BattleEffectSlot *arg0, RECT *arg1, s16 arg2, s32 arg3, s32 arg4, CVECTOR *arg5) {
    struct EffectAttachment *attachment;
    RECT window;
    RECT window2;
    func_801A530C_work *work = func_800B3698(sizeof(func_801A530C_work));

    D_800FA5F0 = func_800BC060(arg0, D_800FA5E8->unk4040, 16, D_800FA5F0);
    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    // The vertex buffer is reused here for records of another type.
    work->unk20.unk4 = (func_801A4FDC_Unk4 *)D_801A92A0->unk3688;
    work->unk20.unkC = 0;
    work->unk20.unkE = 0;
    work->unk20.unk10 = 320;
    work->unk20.unk12 = 216;
    work->unk20.unk14 = arg0->unk028.word;
    work->unk20.unk18 = arg0->unk07C;
    window.x = window.y = 0;
    window.w = window.h = 256;
    setTexWindow(&work->unk20.unk74, &window);
    window2.y = window2.x = 0;
    window2.w = window2.h = 128;
    setTexWindow(&work->unk20.unk80, &window2);
    work->unk20.unk68 = arg3 & 0x7F;
    work->unk20.unk64 = arg4 & 0x7F;
    work->unk20.unk6C = work->unk20.unk70 = 128;
    work->unk20.unk62 = getTPage(1, 1, arg1->x, arg1->y);
    work->unk20.unk60 = arg2;
    work->unk20.unk5C = *arg5;
    // D_800FA5F0 holds an address as a word; pointers are 32 bits wide here.
    work->unk20.unk94 = (POLY_FT3 *)D_800FA5F0;
    work->unk20.unk98 = D_801A9260;
    func_801A4FDC(attachment->mesh, &work->unk20, D_800FA5E8->ot, 0);
    D_800FA5F0 = (s32)work->unk20.unk94;
    D_801A9260 = work->unk20.unk98;
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A530C_work));
}

void func_801A559C(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801A91F4->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801A91F4->unk060);
    CompMatrix(&D_801A91F4->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

s32 func_801A5690(func_801A5690_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801A9260;
    prim->anim = &D_801A641C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 12 ? 2 : 0;
}

s32 func_801A5738(func_801A5738_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unkC, 3072, -768);
    head = &D_801A9260;
    prim->anim = &D_801A630C;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    if (arg0->unkC.pad >= 10) {
        return 2;
    }
    arg0->unkC.vx += arg0->unk14.vx;
    arg0->unkC.vy += arg0->unk14.vy;
    arg0->unkC.vz += arg0->unk14.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

// The match needs the goto here: the block that draws the settled part comes first.
s32 func_801A5850(func_801A5850_arg0 *arg0) {
    MATRIX m;
    func_801A2274_arg2 req;
    BattleEffectPrim *prim;
    func_801A30DC_arg0 *work;

    if (arg0->unk18.pad == 0) {
    draw:
        req.unk0 = arg0->unk10;
        req.unk18 = 0;
        req.unk1C = D_801A92A0->unk3688;
        req.unk8.vx = req.unk8.vy = req.unk8.vz = arg0->unk10.pad;
        req.unk8.pad = 1;
        return effectPoseWalk(arg0->unk20, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    effectMatrixSetRotY(-D_801A91F4->facing, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = arg0->unkC;
    prim->flags = 0;
    D_801A9260 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A9260);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk18.vy += 10;
    arg0->unk18.pad--;
    if (arg0->unk18.pad > 0) {
        return 0;
    }
    effectMatrixSetRotY(-D_801A91F4->facing, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = func_800B3698(sizeof(func_801A30DC_arg0));
    work->unk0 = (func_801A30DC_arg0_Unk0 *)arg0->unkC;
    work->unk4 = &D_801A92A0->unk0;
    work->unk8 = 2;
    func_801A3810(work);
    arg0->unk10.vx = work->unk34.vx;
    arg0->unk10.vy = work->unk34.vy;
    arg0->unk10.vz = work->unk34.vz;
    func_800B36B8(sizeof(func_801A30DC_arg0));
    goto draw;
}

void func_801A5AA8(SVECTOR *arg0, s32 *arg1, s16 arg2) {
    func_801A5850_arg0 *task = func_800B2A84(&D_801A921C, func_801A5850);

    effectPoseInit(&D_801A74C0, task->unk20, sizeof(task->unk20));
    task->unkC = arg1;
    task->unk10 = D_801A91F4->pos;
    task->unk10.pad = arg2;
    task->unk18 = *arg0;
}

s32 func_801A5B68(func_801A5B68_arg0 *arg0) {
    func_801A2274_arg2 req;
    RECT rect;
    CVECTOR colour;
    SVECTOR pos;
    func_801A5738_arg0 *spark;
    func_801A5690_arg0 *flash;
    u32 time;
    s32 i;
    s32 j;

    if (arg0->unkC > 40) {
        func_801A418C(360, D_801A9260, 1);
        return 2;
    }
    if (arg0->unkC == 0) {
        D_801A91F8->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        D_801A91F4->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    func_801A3AB8(arg0);
    time = arg0->unkC;
    if (time < 22) {
        if (time == 0) {
            func_801A559C(&D_801A9288, &arg0->unk14);
            arg0->unk14.pad = 0;
        }
        req.unk0 = arg0->unk14;
        req.unk18 = -0x80;
        req.unk8.pad = 0;
        req.unk1C = D_801A92A0->unk3688;
        effectPoseWalk(arg0->unk2620, func_801A2274, (EffectDrawRequest *)&req);
        if (time < 2) {
            for (j = 32; j != 0; j--) { // the match needs the count to go down
                spark = func_800B2A84(&D_801A922C, func_801A5738);
                if (spark != NULL) {
                    spark->unkC = arg0->unk14;
                    spark->unk14.vx = (rand() & 0x1FF) - 256;
                    spark->unk14.vy = (rand() & 0x1FF) - 256;
                    spark->unk14.vz = (rand() & 0x1FF) - 256;
                    spark->unk1C.vx = -spark->unk14.vx / 12;
                    spark->unk1C.vy = -spark->unk14.vy / 12;
                    spark->unk1C.vz = -spark->unk14.vz / 12;
                }
            }
        }
    }
    time = arg0->unkC - 24;
    if (time < 16) {
        rect.x = 704;
        rect.y = 256;
        rect.w = rect.h = 128;
        colour.r = colour.g = colour.b = rsin((time << 11) >> 4) >> 6;
        colour.cd = 0;
        func_801A530C(D_801A91F8, &rect, 0x3DD4, arg0->unkC * 2, arg0->unkC * 4, &colour);
        D_801A91F8->flags |= BATTLE_SLOT_FLAG_UNK04;
    } else if (time < 41) {
        D_801A91F8->flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
    func_801A3E90(arg0);
    if (arg0->unkC == 0) {
        func_800C4764(D_801A8F74, 0, 128);
    } else if (arg0->unkC == 37) {
        stopVibration(arg0->unk10);
    }
    if (arg0->unkC == 6) {
        i = 8;
        func_801A559C(&D_801A9290, &pos);
        do {
            flash = func_800B2A84(&D_801A923C, func_801A5690);
            if (flash != NULL) {
                flash->unkC.vx = pos.vx + (rand() & 0x1FF) - 256;
                flash->unkC.vy = -(rand() & 0x1FF);
                flash->unkC.vz = pos.vz + (rand() & 0x1FF) - 256;
                flash->unkC.pad = 0;
            }
            i--;
        } while (i != 0);
    }
    if (arg0->unkC == 0) {
        func_801A5AA8(&D_801A9268, D_801A6560, 5000);
        func_801A5AA8(&D_801A9270, D_801A6D28, 4096);
        func_801A5AA8(&D_801A9278, D_801A7058, 4096);
        func_801A5AA8(&D_801A9280, D_801A7388, 3000);
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A5F90(func_801A5F90_arg0 *arg0) {
    func_801A5B68_arg0 *task;
    s32 running;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A9260 = D_801A92A0->unk5688[0];
    } else {
        arg0->unk10 = 1;
        D_801A9260 = D_801A92A0->unk5688[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A920C, &D_801A92A0->unk0, sizeof(D_801A92A0->unk0), 1);
            func_800B2A00(&D_801A921C, D_801A92A0->unk27C0, sizeof(D_801A92A0->unk27C0[0]), 4);
            func_800B2A00(&D_801A922C, D_801A92A0->unk2CA0, sizeof(D_801A92A0->unk2CA0[0]), 64);
            func_800B2A00(&D_801A923C, D_801A92A0->unk35A0, sizeof(D_801A92A0->unk35A0[0]), 8);
            task = func_800B2A84(&D_801A920C, func_801A5B68);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A5B68_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk10 = startVibration(D_801A90DC, 1, 128);
            task->unk1C = task->unk20;
            effectPoseInit(&D_801A7FE0, task->unk2620, sizeof(task->unk2620));
            func_801A4084(&D_801A92A0->unk3640);
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A920C);
        func_800B2B68(&D_801A921C);
        func_800B2B68(&D_801A922C);
        func_800B2B68(&D_801A923C);
        if (arg0->unkF != 0 && running == 0) {
            func_801A41C4();
            if (func_801A42F8(0) != 0) {
                func_800AB11C(D_801A91F8 - D_800EF2D0);
                D_801A91F8->flags &= ~BATTLE_SLOT_FLAG_UNK04;
                return 2;
            }
            return 0;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A61D8(EffectAnimSet *arg0) {
    func_801A5F90_arg0 *task;

    func_800BB084(&D_801A92A8);
    D_801A92A0 = &D_801A92A8;
    D_801A91F0 = arg0;
    D_801A91F4 = &D_800EF2D0[arg0->slot];
    D_801A91F8 = &D_800EF2D0[arg0->anims->parts->half[0].unk0];
    D_801A91F8->pos = D_801A91F4->pos;
    func_800C2AB0(D_801A91F8, 13);
    func_800BCA3C(&D_801A91F8->unk060, &D_801A91F8->unk060.unk00C);
    func_800B2A00(&D_801A91FC, &D_801A924C, sizeof(D_801A924C), 1);
    task = func_800B2A84(&D_801A91FC, func_801A5F90);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A906C);
    return &D_801A91FC;
}
