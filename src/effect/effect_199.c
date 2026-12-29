/**
 * @file effect_199.c
 * @brief Cactuar Summon (1,000 Needles)
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/libcd.h"
#include "battle/bc_object10.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "effect/effect_199.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/gte_func_801ABBD8.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"


extern func_800BB368_out *D_801978CC;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801903A0_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80190274_arg2;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 unk5[1][2];
} func_80190490_record;

extern s16 D_80198D62[];

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ MATRIX *unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
} func_80190714_arg0;

s32 func_80190714(func_80190714_arg0 *arg0);

extern s32 D_80198E68;

extern func_800B2A84_List D_80198C24;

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
    /** 0x22 */ s16 unk22;
} D_80198C24_Node; /* 0x24 */

#define D_80197DE4_COUNT 2
#define D_80197E14_COUNT 100
#define D_801978F0_COUNT 100
#define D_801978F4_COUNT 800
#define D_801978F8_COUNT 512
#define D_80198D58_FLAG_1 0x1
#define FUNC_80190714_FLAG_40 0x40
#define FUNC_80190714_FLAG_80 0x80

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_80197E04_Node; /* 0x10 */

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
} D_80198D84_Struct; /* 0x6C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ VECTOR unk10;
    /** 0x20 */ func_800C71D8_arg1 unk20;
} func_80190714_work; /* 0x1B0 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
} D_801978F0_Struct; /* 0x1C */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ MATRIX unk1C;
} D_801978F4_Struct; /* 0x3C */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
} D_801978F8_Struct; /* 0x30 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX unk8;
    /** 0x28 */ VECTOR unk28;
    /** 0x38 */ VECTOR unk38;
} func_80191B18_work; /* 0x48 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ VECTOR unk60;
} func_80192840_work; /* 0x70 */

typedef struct {
    /** 0x00 */ u32 *unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ SVECTOR unk14[8];
    /** 0x54 */ u32 unk54;
    /** 0x58 */ u8 unk58;
    /** 0x59 */ u8 unk59;
    /** 0x5A */ u16 unk5A;
    /** 0x5C */ u8 unk5C;
    /** 0x5D */ u8 unk5D;
    /** 0x5E */ u16 unk5E;
    /** 0x60 */ u8 unk60;
    /** 0x61 */ u8 unk61;
    /** 0x62 */ u8 pad62[0x64 - 0x62];
    /** 0x64 */ u8 unk64;
    /** 0x65 */ u8 unk65;
    /** 0x66 */ u8 pad66[0x68 - 0x66];
} func_80192840_quad; /* 0x68 */

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ MATRIX unk10;
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ MATRIX unk50;
    /** 0x70 */ VECTOR unk70;
    /** 0x80 */ VECTOR unk80;
} func_80193050_work; /* 0x90 */

extern BattleSpriteAnim D_80194658;
extern s32 D_80194804[];
extern s32 D_801950D4[];
extern s32 D_80196610[];
extern u8 D_80197230[];
extern u8 D_80197470[];
extern u8 D_80197520[];
extern VECTOR D_801978D0;
extern VECTOR D_801978E0;
extern D_801978F0_Struct *D_801978F0;
extern D_801978F4_Struct *D_801978F4;
extern D_801978F8_Struct *D_801978F8;
extern u32 D_801978FC[];
extern u32 D_8019790C[];
extern s16 D_80197924[];
extern s32 D_801979D0[];
extern s32 D_80197DD0;
extern EffectAnimSet *D_80197DD4;
extern s32 D_80197DD8;
extern s32 D_80197DDC;
extern D_80197E04_Node D_80197DE4[D_80197DE4_COUNT];
extern func_800B2A84_List D_80197E04;
extern D_80198C24_Node D_80197E14[D_80197E14_COUNT];
extern u8 *D_80198C34;
extern SVECTOR D_80198C3C;
extern MATRIX D_80198C44;
extern MATRIX D_80198C64;
extern BattleEffectSlot D_80198C84;
extern D_800F05F0_Entry D_80198D24;
extern s32 D_80198D58;
extern s32 D_80198D5C;
extern u8 D_80198D60;
extern D_80198D84_Struct D_80198D84;
extern D_80198D84_Struct D_80198DF4;
extern D_80198D84_Struct *D_80198E60;
extern D_80198D84_Struct *D_80198E64;
extern SVECTOR D_80198E6C;
extern SVECTOR D_80198E74;
extern u8 D_80198E7C[];
extern u8 D_8019F1AC[];
extern u8 D_801A808C[];
extern u8 D_801AA274[];
extern u8 D_801C3894[];
static void func_80191664(void);
static s32 func_80191690(void);
static void func_80191880(void);
static void func_801918BC(void);
static s32 func_801918F8(D_80198C24_Node *arg0);
static void func_80191A94(void);
static s32 func_80191B18(D_80198C24_Node *arg0);
static s32 func_80191FB4(D_80198C24_Node *arg0);
static void func_80192168(void);
static s32 func_801921D4(D_80198C24_Node *arg0);
static void func_80192384(void);
static void func_80192428(SVECTOR *arg0, SVECTOR *arg1);
static s32 func_80192840(D_80198C24_Node *arg0);
static s32 func_80193050(D_80198C24_Node *arg0);
static s32 func_80193BD8(D_80198C24_Node *arg0);
static s32 func_80193D14(D_80198C24_Node *arg0);
static s32 func_80193F10(D_80198C24_Node *arg0);
static s32 func_80193F6C(D_80198C24_Node *arg0);
static s32 func_8019439C(D_80198C24_Node *arg0);
static s32 func_801945BC(D_80197E04_Node *arg0);

func_800B2A84_List * func_80190000(EffectAnimSet *arg0) {
    SVECTOR rot;
    D_80197E04_Node *task;
    D_80198C24_Node *node;
    s32 i;

    D_80198C34 = D_801A808C;
    // D_80198C34 is a byte buffer that holds several kinds of data, so the records in it need casts.
    D_801978F0 = (D_801978F0_Struct *)(D_80198C34 + 0x2A000);
    D_801978F4 = (D_801978F4_Struct *)(D_80198C34 + 0x2B000);
    D_801978F8 = (D_801978F8_Struct *)(D_80198C34 + 0x20000);
    D_801978CC = (func_800BB368_out *)D_800F085C;
    D_80197DD4 = arg0;
    D_80197DD8 = arg0->anims->parts->half[0].unk0;
    D_80197DDC = arg0->slot;
    func_800B2A00(&D_80197E04, D_80197DE4, sizeof(D_80197E04_Node), D_80197DE4_COUNT);
    task = func_800B2A84(&D_80197E04, func_801945BC);
    task->unkC = 0;
    func_800B2A00(&D_80198C24, D_80197E14, sizeof(D_80198C24_Node), D_80197E14_COUNT);
    node = func_800B2A84(&D_80198C24, func_8019439C);
    node->unkC = 0;
    for (i = 0; i < D_801978F0_COUNT; i++) {
        D_801978F0[i].unk0 = 0;
    }
    for (i = 0; i < D_801978F4_COUNT; i++) {
        D_801978F4[i].unk0 = 0;
    }
    func_800BB084(D_801AA274);
    func_800BB084(D_801C3894);
    rot.vx = 0;
    rot.vy = D_800EF2D0[D_80197DD8].facing + 2048;
    rot.vz = 0;
    RotMatrix(&rot, &D_80198C44);
    func_800B37E0(D_80197DD4->unk002, &D_80198C3C);
    D_80198C44.t[0] = 0;
    D_80198C44.t[1] = 0;
    D_80198C44.t[2] = D_80198C3C.vz;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = -4500;
    ApplyMatrixSV(&D_800EF2D0[D_80197DD8].mtx, &rot, &rot);
    D_80198C44.t[0] += rot.vx;
    D_80198C44.t[1] += rot.vy;
    D_80198C44.t[2] += rot.vz;
    D_80198D58 = 0;
    return &D_80197E04;
}

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x4];
} func_8019170C_arg0; /* 0x24 */

static void func_80190274(BattleEffectSlot *arg0, D_800F05F0_Entry *arg1, func_80190274_arg2 *arg2, u16 arg3) {
    EffectMesh *mesh = &arg1->unkC.mesh;

    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk028.word = 0x808080;
    arg0->unk7 = 0;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = mesh;
    arg0->unk078 = NULL;
    arg0->unk07C = -1;
    arg0->unk084 = (u8 *)arg1;
    arg0->unk08C = NULL;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    mesh->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    mesh->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk2 = arg3;
    arg1->unk30 = (u8 *)arg2 + arg2->unk10;
}

static void func_801902FC(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_8019032C(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1 && !(arg0->flags & BATTLE_SLOT_FLAG_UNK01)) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static void func_801903A0(BattleEffectSlot *arg0, MATRIX *arg1) {
    struct EffectAttachment *attach;
    func_801903A0_work *work = func_800B3698(sizeof(func_801903A0_work));

    attach = &arg0->unk060;
    CompMatrix(arg1, &arg0->mtx, &work->unk0);
    func_800BD1B4(attach, &work->unk0);
    work->unk20.unk04 = D_801978CC;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;
    work->unk20.unk10 = D_800FA4FC;
    work->unk20.unk1C.word = arg0->unk028.word;
    *(s32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_801903A0_work));
}

static void func_80190490(BattleEffectSlot *arg0, s32 arg1, s32 arg2) {
    RECT rect;
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_80190490_record *record;
    u8 *offsets;
    u8 *pair;
    s32 page;
    s32 x;
    s32 y;
    s32 i;

    offsets = entry->unk30;
    if (offsets != NULL && offsets[arg1] != 0) {
        record = (func_80190490_record *)(offsets + offsets[arg1]);
        pair = record->unk5[arg2];
        page = record->unk0;
        for (i = 0; i < 12; i++) {
            if ((entry->unk2 >> i) & 1) {
                page--;
                if (page == -1) {
                    page = i;
                    break;
                }
            }
        }
        x = 832 - page / 2 * 64;
        y = (page & 1) * 128;
        rect.x = pair[0] + x;
        rect.y = pair[1] + y + 256;
        rect.w = record->unk3;
        rect.h = record->unk4;
        func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
    }
}

static s32 func_80190598(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_80198D62[-value];
    }
    return value;
}

void func_801905CC(s16 **arg0, SVECTOR *arg1) {
    arg1->vx = *(*arg0)++ * D_80198E68;
    arg1->vy = *(*arg0)++;
    arg1->vz = *(*arg0)++;
}

s32 func_8019061C(s32 arg0, s32 arg1) {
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

s32 func_80190714(func_80190714_arg0 *arg0) {
    MATRIX m;
    VECTOR unused; // never used, but the stack frame only has the original's size with it
    func_80190714_work *work;
    SVECTOR *other;
    VECTOR *delta;
    func_800C71D8_arg1 *points;
    s32 i;
    s32 count;
    s32 value;
    u16 command;

    work = func_800B3698(sizeof(func_80190714_work));
    other = &work->unk8;
    delta = &work->unk10;
    points = &work->unk20;
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (arg0->unkC == 0) {
            D_80198D84.unk2 = D_80198DF4.unk2 = 0;
        }
        while (D_80198D84.unk2 == 0 || D_80198DF4.unk2 == 0) {
            command = *arg0->unk14++;
            if (command & FUNC_80190714_FLAG_40) {
                D_80198E60 = &D_80198D84;
                D_80198E64 = &D_80198DF4;
            } else {
                D_80198E60 = &D_80198DF4;
                D_80198E64 = &D_80198D84;
            }
            D_80198E60->unk0 = command & ~(FUNC_80190714_FLAG_40 | FUNC_80190714_FLAG_80);
            switch (D_80198E60->unk0) {
            case 0:
                D_80198E60->unk2 = func_80190598(&arg0->unk14);
                break;
            case 1:
                func_801905CC(&arg0->unk14, &D_80198E60->unk10);
                break;
            case 2:
                D_80198E60->unk2 = func_80190598(&arg0->unk14);
                func_801905CC(&arg0->unk14, &work->unk0);
                D_80198E60->unk20.vx = (work->unk0.vx - D_80198E60->unk10.vx) / D_80198E60->unk2;
                D_80198E60->unk20.vy = (work->unk0.vy - D_80198E60->unk10.vy) / D_80198E60->unk2;
                D_80198E60->unk20.vz = (work->unk0.vz - D_80198E60->unk10.vz) / D_80198E60->unk2;
                break;
            case 3:
                D_80198E60->unk2 = func_80190598(&arg0->unk14);
                D_80198E60->unk28 = *arg0->unk14++;
                D_80198E60->unk8 = ONE / D_80198E60->unk2;
                D_80198E60->unk4 = 0;
                D_80198E60->unk18.vx = D_80198E60->unk10.vx;
                D_80198E60->unk18.vy = D_80198E60->unk10.vy;
                D_80198E60->unk18.vz = D_80198E60->unk10.vz;
                func_801905CC(&arg0->unk14, &work->unk0);
                D_80198E60->unk20.vx = work->unk0.vx - D_80198E60->unk10.vx;
                D_80198E60->unk20.vy = work->unk0.vy - D_80198E60->unk10.vy;
                D_80198E60->unk20.vz = work->unk0.vz - D_80198E60->unk10.vz;
                break;
            case 4:
                D_80198E60->unk2 = func_80190598(&arg0->unk14);
                // The script word goes through i because the code doesn't match with another local.
                i = *arg0->unk14++;
                D_80198E60->unk28 = i & 0xFFF0;
                D_80198E60->unk2A = i & 0xF;
                D_80198E60->unk8 = ONE / D_80198E60->unk2;
                D_80198E60->unk4 = 0;
                D_80198E60->unk2C[0] = D_80198E60->unk10;
                for (i = 1; i <= D_80198E60->unk2A; i++) {
                    func_801905CC(&arg0->unk14, &D_80198E60->unk2C[i]);
                }
                break;
            case 5:
                work->unk0.vx = D_80198E64->unk10.vx - D_80198E60->unk10.vx;
                work->unk0.vy = D_80198E64->unk10.vy - D_80198E60->unk10.vy;
                work->unk0.vz = D_80198E64->unk10.vz - D_80198E60->unk10.vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_80198E60->unk4 = SquareRoot0(value);
                D_80198E60->unk18 = D_80198E60->unk10;
                D_80198E60->unk2 = func_80190598(&arg0->unk14);
                func_801905CC(&arg0->unk14, &work->unk0);
                D_80198E60->unk20.vx = (work->unk0.vx - D_80198E60->unk10.vx) / D_80198E60->unk2;
                D_80198E60->unk20.vy = (work->unk0.vy - D_80198E60->unk10.vy) / D_80198E60->unk2;
                D_80198E60->unk20.vz = (work->unk0.vz - D_80198E60->unk10.vz) / D_80198E60->unk2;
                switch (D_80198E64->unk0) {
                case 2:
                    other->vx = D_80198E64->unk10.vx + D_80198E64->unk20.vx * D_80198E60->unk2;
                    other->vy = D_80198E64->unk10.vy + D_80198E64->unk20.vy * D_80198E60->unk2;
                    other->vz = D_80198E64->unk10.vz + D_80198E64->unk20.vz * D_80198E60->unk2;
                    break;
                case 3:
                    other->vx = D_80198E64->unk18.vx + D_80198E64->unk20.vx;
                    other->vy = D_80198E64->unk18.vy + D_80198E64->unk20.vy;
                    other->vz = D_80198E64->unk18.vz + D_80198E64->unk20.vz;
                    break;
                case 4:
                    *other = D_80198E60->unk2C[D_80198E60->unk2A];
                    break;
                default:
                    *other = D_80198E64->unk10;
                    break;
                }
                work->unk0.vx -= other->vx;
                work->unk0.vy -= other->vy;
                work->unk0.vz -= other->vz;
                value = work->unk0.vx * work->unk0.vx + work->unk0.vy * work->unk0.vy + work->unk0.vz * work->unk0.vz;
                D_80198E60->unk8 = (SquareRoot0(value) - D_80198E60->unk4) / D_80198E60->unk2;
                break;
            case 6:
                D_800FA500 = *arg0->unk14++;
                break;
            case 7:
                D_80198E60->unk2 = func_80190598(&arg0->unk14);
                D_80198E60->unk4 = *arg0->unk14++ - D_800FA500;
                D_80198E60->unk28 = D_800FA500;
                D_80198E60->unk8 = D_80198E60->unk2;
                break;
            case 8:
                D_800F02A0 = *arg0->unk14++ * D_80198E68;
                break;
            case 9:
                D_80198E60->unk2 = func_80190598(&arg0->unk14);
                D_80198E60->unk4 = *arg0->unk14++ * D_80198E68 - D_800F02A0;
                D_80198E60->unk28 = D_800F02A0;
                D_80198E60->unk8 = D_80198E60->unk2;
                break;
            case 10:
                D_80198E60->unk10 = (command & FUNC_80190714_FLAG_40) ? D_800E3D70 : D_800E3D78;
                TransposeMatrix(arg0->unk18, &m);
                D_80198E60->unk10.vx -= arg0->unk18->t[0];
                D_80198E60->unk10.vy -= arg0->unk18->t[1];
                D_80198E60->unk10.vz -= arg0->unk18->t[2];
                ApplyMatrixSV(&m, &D_80198E60->unk10, &D_80198E60->unk10);
                break;
            default:
                func_800B36B8(sizeof(func_80190714_work));
                return 2;
            }
        }
        D_80198E60 = &D_80198D84;
        D_80198E64 = &D_80198DF4;
        for (i = 0; i < 2; i++) {
            switch (D_80198E60->unk0) {
            case 0:
            case 1:
                break;
            case 2:
                D_80198E60->unk10.vx += D_80198E60->unk20.vx;
                D_80198E60->unk10.vy += D_80198E60->unk20.vy;
                D_80198E60->unk10.vz += D_80198E60->unk20.vz;
                break;
            case 3:
                D_80198E60->unk4 += D_80198E60->unk8;
                value = func_8019061C(D_80198E60->unk4, D_80198E60->unk28);
                D_80198E60->unk10.vx = D_80198E60->unk18.vx + (D_80198E60->unk20.vx * value >> 12);
                D_80198E60->unk10.vy = D_80198E60->unk18.vy + (D_80198E60->unk20.vy * value >> 12);
                D_80198E60->unk10.vz = D_80198E60->unk18.vz + (D_80198E60->unk20.vz * value >> 12);
                break;
            case 4:
                D_80198E60->unk4 += D_80198E60->unk8;
                value = func_8019061C(D_80198E60->unk4, D_80198E60->unk28);
                count = D_80198E60->unk2A + 1;
                func_800C7134(count, D_80198E60->unk2C, points->unk0);
                func_800C71D8(count, points, &D_80198E60->unk10, value);
                break;
            case 5:
                D_80198E60->unk18.vx += D_80198E60->unk20.vx;
                D_80198E60->unk18.vy += D_80198E60->unk20.vy;
                D_80198E60->unk18.vz += D_80198E60->unk20.vz;
                D_80198E60->unk4 += D_80198E60->unk8;
                delta->vx = D_80198E64->unk10.vx - D_80198E60->unk18.vx;
                delta->vy = D_80198E64->unk10.vy - D_80198E60->unk18.vy;
                delta->vz = D_80198E64->unk10.vz - D_80198E60->unk18.vz;
                VectorNormalS(delta, &work->unk0);
                D_80198E60->unk10.vx = D_80198E64->unk10.vx - (work->unk0.vx * D_80198E60->unk4 >> 12);
                D_80198E60->unk10.vy = D_80198E64->unk10.vy - (work->unk0.vy * D_80198E60->unk4 >> 12);
                D_80198E60->unk10.vz = D_80198E64->unk10.vz - (work->unk0.vz * D_80198E60->unk4 >> 12);
                break;
            case 7:
                count = D_80198E60->unk4 * (D_80198E60->unk8 - D_80198E60->unk2 + 1) / D_80198E60->unk8;
                D_800FA500 = D_80198E60->unk28 + count;
                break;
            case 9:
                count = D_80198E60->unk4 * (D_80198E60->unk8 - D_80198E60->unk2 + 1) / D_80198E60->unk8;
                D_800F02A0 = D_80198E60->unk28 + count;
                break;
            }
            D_80198E60->unk2--;
            D_80198E60 = &D_80198DF4;
            D_80198E64 = &D_80198D84;
        }
    }
    D_80198E6C = D_800E3D70;
    D_80198E74 = D_800E3D78;
    ApplyMatrixSV(arg0->unk18, &D_80198D84.unk10, &work->unk0);
    work->unk0.vx += arg0->unk18->t[0];
    work->unk0.vy += arg0->unk18->t[1];
    work->unk0.vz += arg0->unk18->t[2];
    ApplyMatrixSV(arg0->unk18, &D_80198DF4.unk10, other);
    other->vx += arg0->unk18->t[0];
    other->vy += arg0->unk18->t[1];
    other->vz += arg0->unk18->t[2];
    D_800E3D70 = work->unk0;
    D_800E3D78 = *other;
    func_800B36B8(sizeof(func_80190714_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        // Returning here as well keeps the instructions the same as the original's.
        return 0;
    }
    return 0;
}

void func_801915F4(s16 *arg0, MATRIX *arg1, BattleEffectSlot *arg2) {
    func_80190714_arg0 *task;

    task = func_800B2A84(&D_80198C24, func_80190714);
    task->unkC = 0;
    task->unkE = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_80198E68 = 1;
}

static void func_80191664(void) {
    s32 *next = &D_80197DD0; // the match needs the pointer

    *next = rand();
}

static s32 func_80191690(void) {
    s32 value = D_801979D0[D_80197DD0 & 0xFF];

    D_80197DD0++;
    return value;
}

static void func_801916BC(s32 (*arg0)(D_80198C24_Node *)) {
    D_80198C24_Node *task;

    task = func_800B2A84(&D_80198C24, arg0);
    task->unkC = 0;
    task->unkE = 0;
}

static void func_801916E8(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

static s32 func_8019170C(func_8019170C_arg0 *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801917BC(func_8019170C_arg0 *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

static void func_80191880(void) {
    func_8019170C_arg0 *task;

    task = func_800B2A84(&D_80198C24, func_8019170C);
    task->unkE = 12;
    task->unkC = 0;
    task->unk18 = 0x800;
}

static void func_801918BC(void) {
    func_8019170C_arg0 *task;

    task = func_800B2A84(&D_80198C24, func_801917BC);
    task->unkE = 8;
    task->unkC = 0;
    task->unk18 = 0x800;
}

static s32 func_801918F8(D_80198C24_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = -D_80198C84.mtx.t[1] * ONE / 1590;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_80198C64, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_80196610;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 11) * 2;
}

static void func_80191A94(void) {
    D_80198C24_Node *task;

    task = func_800B2A84(&D_80198C24, func_801918F8);
    task->unkC = 0;
    task->unk10.vx = D_80198C84.mtx.t[0];
    task->unk10.vy = 0;
    task->unk10.vz = D_80198C84.mtx.t[2];
    task->unk18 = rand() % 4096;
    task->unk1C = 0x1000;
}

static s32 func_80191B18(D_80198C24_Node *arg0) {
    BattleSpritePrim *prim;
    func_80191B18_work *work;
    D_801978F0_Struct *pool = D_801978F0;
    s32 alive;
    s32 angle;
    s32 radius;
    s32 i;
    s32 j;
    u32 *ot; // read into a local first, which the match needs

    work = func_800B3698(sizeof(func_80191B18_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 5) {
        for (i = 0; i < 6; i++) {
            for (j = 0; j < D_801978F0_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801978F0_COUNT) {
                break;
            }
            pool[j].unk0 = 1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 1536 + 0x800;
            angle = rand() % 4096;
            radius = rand() % 200 + 300;
            pool[j].unkC = arg0->unk10;
            pool[j].unkC.vx += radius * rsin(angle) >> 12;
            pool[j].unkC.vy = (s16)(pool[j].unkC.vy - 80) - rand() % 80;
            pool[j].unkC.vz += radius * rcos(angle) >> 12;
            radius = rand() % 120 + 90;
            pool[j].unk14.vx = radius * rsin(angle) >> 12;
            pool[j].unk14.vz = radius * rcos(angle) >> 12;
        }
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_80194658;
    prim->flags = 0;
    work->unk8 = D_80198C64;
    gte_SetLightMatrix(&work->unk8);
    gte_func_801ABBD8_ldbk(&work->unk8);
    for (j = 0; j < D_801978F0_COUNT; j++) {
        if (pool[j].unk0 & 1) {
            gte_ldv0(&pool[j].unkC);
            gte_mvmva(1, 1, 0, 1, 0);
            gte_func_801ABBD8_ldrot(pool[j].unk6);
            prim->frame = pool[j].unk4;
            gte_mvlvtr();
            ot = D_800FA5E8->ot;
            // The packet pointer is kept as the integer func_800CBC68 takes and returns.
            D_800FA5F0 = (s32)func_800C9E10(prim, ot, 2, (void *)D_800FA5F0);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    pool[j].unk0 = 0;
                } else {
                    alive++;
                    pool[j].unkC.vx += pool[j].unk14.vx;
                    pool[j].unkC.vz += pool[j].unk14.vz;
                    pool[j].unk14.vx -= pool[j].unk14.vx >> 3;
                    pool[j].unk14.vz -= pool[j].unk14.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    func_800B36B8(sizeof(func_80191B18_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_80191FB4(D_80198C24_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX m2;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_80198C64, &m, &m2);
    SetRotMatrix(&m);
    SetTransMatrix(&m2);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_80194804;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 16) {
        arg0->unk1C -= arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 20;
    }
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

static void func_80192168(void) {
    D_80198C24_Node *task;

    task = func_800B2A84(&D_80198C24, func_80191FB4);
    task->unkC = 0;
    task->unk10.vx = D_80198C84.mtx.t[0];
    task->unk10.vy = D_80198C84.mtx.t[1] - 380;
    task->unk10.vz = D_80198C84.mtx.t[2] + 100;
    task->unk1C = 0x3000;
    task->unk1E = 0x266;
}

static s32 func_801921D4(D_80198C24_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX m2;
    VECTOR scale;
    BattleEffectPrim *prim;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = arg0->unk18;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_80198C64, &m, &m2);
    SetRotMatrix(&m);
    SetTransMatrix(&m2);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801950D4;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 8) {
        prim->depth = ONE - (arg0->unkC << 9);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 14) {
        prim->depth = (arg0->unkC - 14) * 409;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_800FA5F0 = func_800CBC68(prim, D_800FA5E8->ot, 2, D_800FA5F0);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC > 23) * 2;
}

static void func_80192384(void) {
    D_80198C24_Node *task;

    task = func_800B2A84(&D_80198C24, func_801921D4);
    task->unkC = 0;
    task->unk10.vx = D_80198C84.mtx.t[0];
    task->unk10.vy = D_80198C84.mtx.t[1] - 380;
    task->unk10.vz = D_80198C84.mtx.t[2] + 100;
    task->unk18 = rand() % 4096;
    task->unk1A = 30;
    task->unk1C = 0x2000;
}

static void func_80192428(SVECTOR *arg0, SVECTOR *arg1) {
    VECTOR dir;
    VECTOR unused; // never used, but the stack frame only matches the original with it
    SVECTOR *joints;
    D_801978F8_Struct *target;
    s32 count; // also holds the squared distance to a target, which the match needs
    s32 total;
    s32 value; // a battle slot, a random number, a joint and then a distance, which the match needs
    s32 i;
    s32 j;

    // D_80198C34 is a byte buffer that holds several kinds of data, so the vectors in it need a cast.
    joints = (SVECTOR *)(D_80198C34 + 0x1C000);
    total = 0;
    for (i = 0; i < D_80197DD4->anims->unk010; i++) {
        value = D_80197DD4->anims->parts[i].half[0].unk0;
        count = D_800EF2D0[value].unk060.mesh->skeleton->count;
        for (j = 0; j < count; j++) {
            func_800B3960(&D_800EF2D0[value], j, func_80191690() % 4096, &joints[total]);
            total++;
        }
    }
    for (target = D_801978F8, i = 0; i < D_801978F8_COUNT; i++, target++) {
        value = func_80191690();
        if (value & 1) {
            target->unk8.vx = (s16)(arg1->vx - 4000) + func_80191690() % 8000;
            target->unk8.vy = 0;
            target->unk8.vz = (s16)(arg1->vz + 4000) - func_80191690() % 10000;
        } else {
            value %= total;
            target->unk8.vx = (s16)(joints[value].vx - 250) + func_80191690() % 500;
            target->unk8.vy = (s16)(joints[value].vy - 250) + func_80191690() % 500;
            target->unk8.vz = (s16)(joints[value].vz - 250) + func_80191690() % 500;
        }
        dir.vx = target->unk8.vx - arg0->vx;
        dir.vy = target->unk8.vy - arg0->vy;
        dir.vz = target->unk8.vz - arg0->vz;
        count = VectorNormal(&dir, (VECTOR *)target->unk10.t);
        value = func_80191690() % 800 + 1000;
        target->unk8.pad = value;
        target->unk0 = *arg0;
        target->unk0.pad = SquareRoot0(count);
    }
}

static s32 func_80192840(D_80198C24_Node *arg0) {
    func_80192840_work *work;
    func_80192840_quad *quad;
    POLY_FT4 *prim;
    D_801978F4_Struct *pool = D_801978F4;
    s32 alive;
    s32 index;
    s32 frames;
    s32 speed;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(func_80192840_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 45) {
        for (i = 0; i < 50; i++) {
            for (j = 0; j < D_801978F4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801978F4_COUNT) {
                break;
            }
            pool[j].unk0 = 1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 5120 + 0xA00;
            index = rand() % D_801978F8_COUNT;
            pool[j].unkC = D_801978F8[index].unk0;
            frames = rand() % 6 + 5;
            speed = pool[j].unkC.pad / frames;
            pool[j].unk14.vx = speed * D_801978F8[index].unk10.t[0] >> 12;
            pool[j].unk14.vy = speed * D_801978F8[index].unk10.t[1] >> 12;
            pool[j].unk14.vz = speed * D_801978F8[index].unk10.t[2] >> 12;
            pool[j].unk14.pad = frames;
            pool[j].unk8 = 0;
            pool[j].unkA = index;
        }
    }
    quad = func_800B3698(sizeof(func_80192840_quad));
    alive = 0;
    quad->unk5A = getClut(320, 253);
    quad->unk5E = getTPage(1, 1, 576, 256);
    quad->unk58 = quad->unk60 = 0;
    quad->unk5C = quad->unk64 = 15;
    quad->unk59 = quad->unk5D = 0;
    quad->unk61 = quad->unk65 = 0x80;
    quad->unk54 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
    quad->unk14[0].vx = quad->unk14[2].vx = -0x40;
    quad->unk14[1].vx = quad->unk14[3].vx = 0x40;
    quad->unk14[0].vz = quad->unk14[1].vz = 0x200;
    quad->unk14[2].vz = quad->unk14[3].vz = 0;
    quad->unk14[0].vy = quad->unk14[1].vy = quad->unk14[2].vy = quad->unk14[3].vy = 0;
    quad->unk14[4].vy = quad->unk14[6].vy = -0x40;
    quad->unk14[5].vy = quad->unk14[7].vy = 0x40;
    quad->unk14[4].vz = quad->unk14[5].vz = 0x200;
    quad->unk14[6].vz = quad->unk14[7].vz = 0;
    quad->unk14[4].vx = quad->unk14[5].vx = quad->unk14[6].vx = quad->unk14[7].vx = 0;
    work->unk10 = D_800F02C8;
    prim = (POLY_FT4 *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
    quad->unk4 = 14;
    quad->unk0 = D_800FA5E8->ot;
    for (j = 0; j < D_801978F4_COUNT; j++) {
        if (pool[j].unk0 & 1) {
            index = pool[j].unkA;
            func_801916E8(&work->unk30);
            work->unk50.vx = work->unk50.vy = 0xC00;
            work->unk50.vz = pool[j].unk6;
            ScaleMatrix(&work->unk30, &work->unk50);
            MulMatrix2(&D_801978F8[index].unk10, &work->unk30);
            work->unk30.t[0] = pool[j].unkC.vx;
            work->unk30.t[1] = pool[j].unkC.vy;
            work->unk30.t[2] = pool[j].unkC.vz;
            CompMatrix(&work->unk10, &work->unk30, &work->unk30);
            gte_SetRotMatrix(&work->unk30);
            gte_SetTransMatrix(&work->unk30);
            gte_ldv3(&quad->unk14[0], &quad->unk14[1], &quad->unk14[2]);
            gte_rtpt();
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if (pool[j].unk4 >= pool[j].unk14.pad) {
                    quad->unk10 = D_8019790C[pool[j].unk8++];
                    if (pool[j].unk8 >= 6) {
                        pool[j].unk0 = 0;
                    }
                } else {
                    pool[j].unkC.vx += pool[j].unk14.vx;
                    pool[j].unkC.vy += pool[j].unk14.vy;
                    pool[j].unkC.vz += pool[j].unk14.vz;
                    quad->unk10 = quad->unk54;
                }
            }
            prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
            *(u32 *)&prim->r0 = quad->unk10;
            *(u32 *)&prim->u0 = *(u32 *)&quad->unk58;
            *(u32 *)&prim->u1 = *(u32 *)&quad->unk5C;
            *(u32 *)&prim->u2 = *(u32 *)&quad->unk60;
            *(u32 *)&prim->u3 = *(u32 *)&quad->unk64;
            gte_stflg(&quad->unk8);
            if (!(quad->unk8 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&quad->unk14[3]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&quad->unkC);
                addPrim(&quad->unk0[quad->unkC >> quad->unk4], prim);
                prim++;
                gte_ldv3(&quad->unk14[4], &quad->unk14[5], &quad->unk14[6]);
                gte_rtpt();
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = quad->unk10;
                *(u32 *)&prim->u0 = *(u32 *)&quad->unk58;
                *(u32 *)&prim->u1 = *(u32 *)&quad->unk5C;
                *(u32 *)&prim->u2 = *(u32 *)&quad->unk60;
                *(u32 *)&prim->u3 = *(u32 *)&quad->unk64;
                gte_stflg(&quad->unk8);
                if (!(quad->unk8 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&quad->unk14[7]);
                    gte_rtps();
                    gte_stsxy(&prim->x3);
                    addPrim(&quad->unk0[quad->unkC >> quad->unk4], prim);
                    prim++;
                    alive++;
                }
            }
        }
    }
    D_800FA5F0 = (s32)prim;
    func_800B36B8(sizeof(func_80192840_quad));
    func_800B36B8(sizeof(func_80192840_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_80193050(D_80198C24_Node *arg0) {
    func_80193050_work *work;
    func_80192840_quad *quad;
    POLY_FT4 *prim;
    s32 alive;
    s32 index;
    s32 speed;
    s32 offset;
    s32 i;
    D_801978F4_Struct *pool = D_801978F4;
    s32 j;

    work = func_800B3698(sizeof(func_80193050_work));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unkC < 45) {
        for (i = 0; i < 50; i++) {
            for (j = 0; j < D_801978F4_COUNT; j++) {
                if (pool[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801978F4_COUNT) {
                break;
            }
            pool[j].unk0 = 1;
            pool[j].unk4 = 0;
            pool[j].unk6 = rand() % 5120 + 0xA00;
            index = rand() % D_801978F8_COUNT;
            pool[j].unkC = D_801978F8[index].unk0;
            pool[j].unk14.pad = rand() % 6 + 5;
            // Half the spread goes through offset, set again for each axis, because the code does not match with a literal.
            offset = 800;
            work->unk70.vx = D_801978F8[index].unk8.vx - offset + rand() % 1600 - pool[j].unkC.vx;
            if (D_801978F8[index].unk8.vy != 0) {
                offset = 800;
                work->unk70.vy = D_801978F8[index].unk8.vy - offset + rand() % 1600 - pool[j].unkC.vy;
            } else {
                work->unk70.vy = -pool[j].unkC.vy;
            }
            offset = 800;
            work->unk70.vz = D_801978F8[index].unk8.vz - offset + rand() % 1600 - pool[j].unkC.vz;
            speed = VectorNormal(&work->unk70, &work->unk70); // the squared distance first, which the match needs
            speed = SquareRoot0(speed);
            func_800C6F88(func_800C6EAC(&D_801978E0, &work->unk70, &work->unk80), &work->unk10, &work->unk80);
            speed /= pool[j].unk14.pad;
            pool[j].unk14.vx = speed * work->unk70.vx >> 12;
            pool[j].unk14.vy = speed * work->unk70.vy >> 12;
            pool[j].unk14.vz = speed * work->unk70.vz >> 12;
            offset = D_801978F8[index].unk8.pad;
            pool[j].unkC.vx += offset * work->unk70.vx >> 12;
            pool[j].unkC.vy += offset * work->unk70.vy >> 12;
            pool[j].unkC.vz += offset * work->unk70.vz >> 12;
            pool[j].unk14.pad++;
            pool[j].unk8 = 0;
            pool[j].unkA = index;
            func_801916E8(&work->unk30);
            work->unk70.vx = work->unk70.vy = 0xC00;
            work->unk70.vz = pool[j].unk6;
            ScaleMatrix(&work->unk30, &work->unk70);
            MulMatrix0(&work->unk10, &work->unk30, &pool[j].unk1C);
        }
    }
    quad = func_800B3698(sizeof(func_80192840_quad));
    quad->unk5A = getClut(320, 253);
    quad->unk5E = getTPage(1, 1, 576, 256);
    quad->unk58 = quad->unk60 = 0;
    quad->unk5C = quad->unk64 = 15;
    quad->unk59 = quad->unk5D = 0;
    quad->unk61 = quad->unk65 = 0x80;
    quad->unk54 = quad->unk10 = EFFECT_PRIM_CODE(0x2E) | 0x808080;
    alive = 0;
    quad->unk14[0].vx = quad->unk14[2].vx = -0x40;
    quad->unk14[1].vx = quad->unk14[3].vx = 0x40;
    quad->unk14[0].vz = quad->unk14[1].vz = 0x200;
    quad->unk14[2].vz = quad->unk14[3].vz = 0;
    quad->unk14[0].vy = quad->unk14[1].vy = quad->unk14[2].vy = quad->unk14[3].vy = 0;
    quad->unk14[4].vy = quad->unk14[6].vy = -0x40;
    quad->unk14[5].vy = quad->unk14[7].vy = 0x40;
    quad->unk14[4].vz = quad->unk14[5].vz = 0x200;
    quad->unk14[6].vz = quad->unk14[7].vz = 0;
    quad->unk14[4].vx = quad->unk14[5].vx = quad->unk14[6].vx = quad->unk14[7].vx = 0;
    work->unk10 = D_800F02C8;
    prim = (POLY_FT4 *)D_800FA5F0; // the packet pointer is kept as the integer func_800CBC68 takes and returns
    quad->unk4 = 14;
    quad->unk0 = D_800FA5E8->ot;
    for (j = 0; j < D_801978F4_COUNT; j++) {
        if (pool[j].unk0 & 1) {
            pool[j].unk1C.t[0] = pool[j].unkC.vx;
            pool[j].unk1C.t[1] = pool[j].unkC.vy;
            pool[j].unk1C.t[2] = pool[j].unkC.vz;
            gte_MulMatrix0(&work->unk10, &pool[j].unk1C, &work->unk30);
            gte_SetTransMatrix(&work->unk10);
            gte_ldlv0(pool[j].unk1C.t);
            gte_rt();
            gte_stlvnl(work->unk30.t);
            gte_SetRotMatrix(&work->unk30);
            gte_SetTransMatrix(&work->unk30);
            gte_ldv3(&quad->unk14[0], &quad->unk14[1], &quad->unk14[2]);
            gte_rtpt();
            if (pool[j].unk4 < 4) {
                quad->unk10 = D_801978FC[pool[j].unk4];
            } else {
                quad->unk10 = quad->unk54;
            }
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                pool[j].unk4++;
                if (pool[j].unk4 >= pool[j].unk14.pad) {
                    quad->unk10 = D_8019790C[pool[j].unk8++];
                    if (pool[j].unk8 >= 6) {
                        pool[j].unk0 = 0;
                    }
                } else {
                    pool[j].unkC.vx += pool[j].unk14.vx;
                    pool[j].unkC.vy += pool[j].unk14.vy;
                    pool[j].unkC.vz += pool[j].unk14.vz;
                }
            }
            prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
            *(u32 *)&prim->r0 = quad->unk10;
            *(u32 *)&prim->u0 = *(u32 *)&quad->unk58;
            *(u32 *)&prim->u1 = *(u32 *)&quad->unk5C;
            *(u32 *)&prim->u2 = *(u32 *)&quad->unk60;
            *(u32 *)&prim->u3 = *(u32 *)&quad->unk64;
            gte_stflg(&quad->unk8);
            if (!(quad->unk8 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_ldv0(&quad->unk14[3]);
                gte_rtps();
                gte_stsxy(&prim->x3);
                gte_avsz4();
                gte_stotz(&quad->unkC);
                addPrim(&quad->unk0[quad->unkC >> quad->unk4], prim);
                prim++;
                gte_ldv3(&quad->unk14[4], &quad->unk14[5], &quad->unk14[6]);
                gte_rtpt();
                prim->tag = EFFECT_PRIM_TAG(POLY_FT4);
                *(u32 *)&prim->r0 = quad->unk10;
                *(u32 *)&prim->u0 = *(u32 *)&quad->unk58;
                *(u32 *)&prim->u1 = *(u32 *)&quad->unk5C;
                *(u32 *)&prim->u2 = *(u32 *)&quad->unk60;
                *(u32 *)&prim->u3 = *(u32 *)&quad->unk64;
                gte_stflg(&quad->unk8);
                if (!(quad->unk8 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&quad->unk14[7]);
                    gte_rtps();
                    gte_stsxy(&prim->x3);
                    addPrim(&quad->unk0[quad->unkC >> quad->unk4], prim);
                    prim++;
                    alive++;
                }
            }
        }
    }
    D_800FA5F0 = (s32)prim;
    func_800B36B8(sizeof(func_80192840_quad));
    func_800B36B8(sizeof(func_80193050_work));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return alive == 0 ? 2 : 0;
}

static s32 func_80193BD8(D_80198C24_Node *arg0) {
    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC < 50 && arg0->unkC % 3 == 1) {
        if (arg0->unkC + 3 >= 50) {
            func_800BFE1C(&D_80197DD4->anims->parts[arg0->unk18]);
        } else {
            func_800C2AB0(&D_800EF2D0[arg0->unk1A], 4);
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 54) * 2;
}

static s32 func_80193D14(D_80198C24_Node *arg0) {
    SVECTOR pos;
    SVECTOR center;
    D_80198C24_Node *task;
    s32 slot;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_80198C84, 240, 0xC00, &arg0->unk10);
        arg0->unk10.vx += 0; // changes nothing, but the original loads the value here
        arg0->unk10.vy -= 600;
        arg0->unk10.vz += 900;
        ApplyMatrixSV(&D_80198C44, &arg0->unk10, &pos);
        pos.vx += D_80198C44.t[0];
        pos.vy += D_80198C44.t[1];
        pos.vz += D_80198C44.t[2];
        func_800B37E0(D_80197DD4->unk002, &center);
        func_80192428(&pos, &center);
    }
    if (arg0->unkC == 1) {
        task = func_800B2A84(&D_80198C24, func_80193050);
        task->unkC = 0;
        for (i = 0; i < D_80197DD4->anims->unk010; i++) {
            slot = D_80197DD4->anims->parts[i].half[0].unk0;
            task = func_800B2A84(&D_80198C24, func_80193BD8);
            task->unkC = 0;
            task->unkE = rand() % 8;
            task->unk18 = i;
            task->unk1A = slot;
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 3) * 2;
}

static s32 func_80193F10(D_80198C24_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_80198C34 + 0x4000, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_80193F6C(D_80198C24_Node *arg0) {
    MATRIX turn;
    VECTOR scale;
    VECTOR axis;
    BattleEffectSlot *slot;
    s32 frame;
    s32 animate;
    s32 draw;

    animate = 1;
    draw = 1;
    if (arg0->unkC == 0) {
        func_801916E8(&D_80198C84.mtx);
        D_80198C84.mtx.m[0][0] = D_80198C84.mtx.m[1][1] = D_80198C84.mtx.m[2][2] = 0x1800;
        D_80198C84.mtx.t[0] = D_80198C84.mtx.t[1] = 0;
        D_80198C84.mtx.t[2] = 0;
        D_80198C84.unk026 = 0x1800;
        // D_80198C34 is a byte buffer that holds several kinds of data, so the record in it needs a cast.
        func_80190274(&D_80198C84, &D_80198D24, (func_80190274_arg2 *)D_80198C34, 1);
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
        frame = arg0->unkC;
        if (frame < 5) {
            if (frame == 0) {
                func_801902FC(&D_80198C84, 0);
            }
        } else if ((frame -= 5) < 5) {
            if (frame == 0) {
                func_801902FC(&D_80198C84, 1);
            }
        } else if ((frame -= 5) < 10) {
            animate = 0;
        } else if ((frame -= 10) < 23) {
            if (frame < 20) {
                animate = 0;
            }
            if (frame == 20) {
                func_801902FC(&D_80198C84, 3);
            }
        } else if ((frame -= 23) < 16) {
            animate = 0;
            if (frame == 0) {
                arg0->unk22 = -600;
            }
            D_80198C84.mtx.t[1] += arg0->unk22;
            arg0->unk22 -= arg0->unk22 / 8;
            if (frame == 0) {
                func_801902FC(&D_80198C84, 2);
                func_80191A94();
                func_801916BC(func_80191B18);
            }
        } else if ((frame -= 16) < 57) {
            if (frame < 28) {
                animate = 0;
            }
            if (frame == 0) {
                arg0->unk22 = -60;
            }
            if (frame < 5) {
                D_80198C84.mtx.t[1] += arg0->unk22;
                arg0->unk22 -= arg0->unk22 / 3;
            }
            if (frame == 28) {
                func_801902FC(&D_80198C84, 4);
            }
            if (frame == 4) {
                func_80192168();
            }
            if (frame == 5) {
                func_80192384();
            }
            if (frame == 28) {
                func_801916BC(func_80193D14);
            }
            if (frame == 20) {
                func_800C6D3C(2, 1, 8, 255);
            }
        } else if ((frame -= 57) < 4) {
            animate = 0;
        }
    }
    func_801916E8(&D_80198C84.mtx);
    slot = &D_80198C84;
    scale.vx = scale.vy = scale.vz = slot->unk026;
    ScaleMatrix(&slot->mtx, &scale);
    scale.vx = D_80198E6C.vx - D_80198E74.vx;
    scale.vy = 0;
    scale.vz = D_80198E6C.vz - D_80198E74.vz;
    VectorNormal(&scale, &scale);
    func_800C6F88(func_800C6EAC(&D_801978D0, &scale, &axis), &turn, &axis);
    MulMatrix2(&turn, &slot->mtx);
    if (draw) {
        func_801903A0(slot, &D_80198C64);
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        if (animate) {
            func_8019032C(slot);
        }
        arg0->unkC++;
        if (arg0->unkC >= 120) {
            D_80198D58 |= D_80198D58_FLAG_1;
            func_801916BC(func_80193F10);
            return 2;
        }
        return 0;
    }
    return 0;
}

static s32 func_8019439C(D_80198C24_Node *arg0) {
    s32 frame;

    CompMatrix(&D_800F02C8, &D_80198C44, &D_80198C64);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_801915F4(D_80197924, &D_80198C44, &D_80198C84);
        func_800C49A8(D_80198E7C, &D_80198D60);
        func_80191664();
        D_80198D5C = startVibration(D_80197230, 1, 128);
    }
    // Each test below takes off the length of the phase before it, so frame counts from the start of its own phase.
    // Nothing happens in the phases with an empty body.
    frame = arg0->unkC;
    if (frame < 15) {
        if (frame == 10) {
            func_801916BC(func_80193F6C);
        }
    } else if ((frame -= 15) < 5) {
        if (frame == 0) {
            func_800C4764(D_80197470, 0, 128);
            func_800C4A00(128, 0, 96);
        }
    } else if ((frame -= 5) < 10) {
    } else if ((frame -= 10) < 23) {
    } else if ((frame -= 23) < 12) {
        if (frame == 0) {
            func_800C4764(D_80197520, 0, 128);
            func_800C49A8(D_8019F1AC, &D_80198D60);
            func_80191880();
        }
    } else if ((frame -= 12) < 29) {
        if (frame == 11) {
            func_800C4A00(128, 0, 96);
        }
    } else if ((frame -= 29) < 32) {
    } else if ((frame -= 32) < 25) {
        if (frame == 19) {
            func_801918BC();
        }
        if (frame == 22 && isVibrationPlaying(D_80198D5C) != 0) {
            stopVibration(D_80198D5C);
        }
    }
    arg0->unkC++;
    return (arg0->unkC > 151) * 2;
}

static s32 func_801945BC(D_80197E04_Node *arg0) {
    s32 done;

    done = func_800B2B68(&D_80198C24) == 0 ? 2 : 0;
    arg0->unkC++;
    return done;
}
