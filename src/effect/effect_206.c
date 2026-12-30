/**
 * @file effect_206.c
 * @brief Eden Summon (Eternal Breath)
 */
#include "common.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "set_prim_len.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/effect_206.h"
#include "cd.h"
#include "snd_init.h"
#include "effect.h"
#include "peripherals/vibration.h"
#include "battle/bc_object17.h"
#include "battle/bc_object2.h"
#include "effect/gte_func_801934CC.h"
#include "btl_transition.h"
#include "battle/bc_object14.h"
#include "effect/gte_func_801A459C.h"

typedef struct {
    /** 0x0 */ u32 unk0;
    /** 0x4 */ u16 unk4[4];
} func_8019DA18_record;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
} func_8019DA18_prim;

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u16 unk12[3];
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_8019D7F4_record;

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
    /** 0x18 */ u16 unk18[4];
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_8019DF74_record;

typedef struct {
    /** 0x00 */ u32 unk0[3];
    /** 0x0C */ u16 unkC[3];
    /** 0x12 */ u8 pad12[2];
} func_8019D45C_record;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
} func_8019D45C_prim;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u16 unkA[3];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_8019D620_record;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[4];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_8019DD90_record;

#define FUNC_8019C9DC_CLIP_MASK 0x46

#define FUNC_8019C9DC_UNK90_FLAG_10 0x10

typedef struct {
    /** 0x00 */ u32 unk0[4];
    /** 0x10 */ u16 unk10[4];
} func_8019DBB0_record;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
} func_8019DBB0_prim;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u8 pad8[0xA - 0x8];
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u8 unk10;
    /** 0x11 */ u8 pad11[0x12 - 0x11];
    /** 0x12 */ u16 unk12;
} func_8019F2F4_record;

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ union {
        SVECTOR corners[4];
        s32 depths[2];
    } unkE0;
} func_8019F2F4_view;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        struct {
            /** 0x0 */ u16 unk0;
            /** 0x2 */ u16 unk2;
        } half;
    } unk4;
} func_8019C9DC_vertex;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
} func_8019C9DC_mesh;

typedef struct {
    /** 0x00 */ u8 pad0[0x40];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ s32 unk48;
    /** 0x4C */ s16 *unk4C;
    /** 0x50 */ s32 unk50;
    /** 0x54 */ s32 unk54;
    /** 0x58 */ u8 *unk58;
    /** 0x5C */ u32 *unk5C;
    /** 0x60 */ void *unk60;
    /** 0x64 */ u8 pad64[0x68 - 0x64];
    /** 0x68 */ func_8019C9DC_mesh *unk68;
    /** 0x6C */ void *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ SVECTOR *unk74;
    /** 0x78 */ SVECTOR *unk78;
    /** 0x7C */ func_8019C9DC_vertex *unk7C;
    /** 0x80 */ SVECTOR *unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ SVECTOR *unk88;
    /** 0x8C */ s32 unk8C;
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ s32 unk98;
    /** 0x9C */ u8 pad9C[0xE0 - 0x9C];
    /** 0xE0 */ VECTOR unkE0;
    /** 0xF0 */ union {
        s32 word;
        SVECTOR *from;
    } unkF0;
    /** 0xF4 */ SVECTOR *unkF4;
    /** 0xF8 */ s32 unkF8;
} func_8019C9DC_view;

#define FUNC_8019E2B8_MASK_3FFC 0x3FFC

#define FUNC_8019E2B8_FLAG_1 0x1

#define FUNC_8019E2B8_CODE_68000000 0x68000000

#define FUNC_8019E67C_MASK_3FFC 0x3FFC

#define FUNC_8019E67C_VALUE_6A000000 0x6A000000
#define FUNC_801963EC_COLUMNS 16
#define FUNC_801963EC_CODE 0x52000000

#define FUNC_8019A72C_POINTS 9
#define FUNC_8019A72C_SIDES 8
#define FUNC_8019A72C_UNK10_FLAG_1 0x1
#define FUNC_8019A72C_UNKCC_FLAG_2000000 0x2000000
#define FUNC_8019A72C_VALUE_38000000 0x38000000
#define FUNC_8019A72C_VALUE_E1000000 0xE1000000

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
} func_8019A72C_unkB8;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0xE];
    /** 0x20 */ SVECTOR unk20[0][FUNC_8019A72C_POINTS];
} func_8019A72C_unkBC;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ union {
        s32 word;
        u16 half;
    } unk4;
} func_8019A72C_vertex;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ s32 unk4;
} func_8019A72C_colour;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ s32 unk24;
    /** 0x28 */ s32 unk28;
} func_8019A72C_prim;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ SVECTOR *unk68;
    /** 0x6C */ SVECTOR *unk6C;
    /** 0x70 */ func_8019A72C_vertex *unk70;
    /** 0x74 */ func_8019A72C_vertex *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ func_8019A72C_colour *unk84;
    /** 0x88 */ s32 unk88;
    /** 0x8C */ u8 pad8C[0x4];
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ D_801C5B3C_Struct *unk98;
    /** 0x9C */ D_801C5B3C_Struct *unk9C;
    /** 0xA0 */ MATRIX unkA0;
    /** 0xC0 */ u8 padC0[0x10];
    /** 0xD0 */ SVECTOR unkD0;
    /** 0xD8 */ u8 padD8[0x8];
    /** 0xE0 */ SVECTOR unkE0;
    /** 0xE8 */ u8 padE8[0x8];
    /** 0xF0 */ s32 unkF0;
    /** 0xF4 */ s32 unkF4;
    /** 0xF8 */ s32 unkF8;
    /** 0xFC */ s32 unkFC;
} func_8019A72C_view;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4[3];
    /** 0x0A */ u8 padA[2];
} func_8019D2C8_record;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
} func_8019D2C8_prim;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x2];
} func_801974C4_point;

typedef union {
    LINE_F2 *f2;
    LINE_G2 *g2;
    u8 *bytes;
} func_801974C4_prim;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ u8 pad68[0x28];
    /** 0x90 */ func_801974C4_point *unk90;
    /** 0x94 */ s32 unk94;
    /** 0x98 */ u8 pad98[0x18];
    /** 0xB0 */ D_801C5B30_Struct_Unk84 unkB0;
    /** 0xB8 */ u8 padB8[0x8];
    /** 0xC0 */ D_801C5B30_Struct_Unk84 unkC0;
    /** 0xC8 */ u8 padC8[0x8];
    /** 0xD0 */ D_801C5B30_Struct_Unk84 unkD0;
    /** 0xD8 */ u8 padD8[0x8];
    /** 0xE0 */ union {
        MATRIX mtx;
        struct {
            /** 0x00 */ u8 pad0[0x14];
            /** 0x14 */ s32 unk14;
            /** 0x18 */ u8 pad18[0x4];
            /** 0x1C */ s32 unk1C;
        } words;
    } unkE0;
} func_801974C4_view;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA[16];
} func_801963EC_unkB8;

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 pad6[0x2];
    /** 0x08 */ u16 unk8[17];
    /** 0x2A */ u16 unk2A[17];
} func_801963EC_unkBC;

typedef union {
    MATRIX mtx;
    s32 words[sizeof(MATRIX) / sizeof(s32)];
} func_801963EC_matrix;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u8 pad6[0x2];
} func_801963EC_point;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s8 *unk60;
    /** 0x64 */ s8 *unk64;
    /** 0x68 */ func_801963EC_point *unk68;
    /** 0x6C */ s32 *unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ u8 pad78[0x8];
    /** 0x80 */ func_801963EC_unkB8 *unk80;
    /** 0x84 */ func_801963EC_unkBC *unk84;
    /** 0x88 */ u8 pad88[0x38];
    /** 0xC0 */ VECTOR unkC0;
    /** 0xD0 */ SVECTOR unkD0;
    /** 0xD8 */ u8 padD8[0x8];
    /** 0xE0 */ func_801963EC_matrix unkE0;
} func_801963EC_scratch;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 r0, g0, b0, code;
    /** 0x10 */ s16 x0, y0;
    /** 0x14 */ u8 r1, g1, b1, p1;
    /** 0x18 */ s16 x1, y1;
} func_801963EC_prim;

typedef union {
    SVECTOR *sv;
    s8 *bytes;
    s32 *words;
    func_801963EC_point *point;
} func_801963EC_ptr;

typedef struct {
    /** 0x00 */ u8 pad0[0xE0];
    /** 0xE0 */ D_801C5B3C_Struct_UnkBC_Struct3_Unk10 *unkE0;
    /** 0xE4 */ s32 *unkE4;
} func_8019E67C_view;

typedef union {
    D_801C5CCC_Struct *matrix;
    SVECTOR *point;
    s32 *words;
} func_8019E67C_source;

typedef union {
    D_801C5B3C_Struct_UnkBC_Struct3 *block;
    TILE_1 *tile;
} func_8019E67C_prim;

#define FUNC_80195C70_UNK200_FLAG_1 0x1

#define FUNC_80195C70_HALF_COUNT 108

#define FUNC_80195C70_CODE_F4 0x28000000

#define FUNC_80195C70_FLAG_100 0x100

#define FUNC_80195C70_MASK_FC0 0xFC0

typedef struct {
    /** 0x00 */ u8 pad0[0x80];
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ s32 unk88;
} func_80195C70_scratch;

typedef union {
    s16 *halves;
    s8 *bytes;
} func_80195C70_src;

typedef union {
    s16 *halves;
    s8 *bytes;
    u8 *rows;
} func_80195C70_dst;

#define FUNC_80199448_FLAG_10 0x10

#define FUNC_80199448_MASK_3FFC 0x3FFC

#define FUNC_80199448_VALUE_3C000000 0x3C000000

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
} func_80199448_quad;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ func_80199448_quad unk4[1];
} func_80199448_arg0;

// The match needs one local for the list, and then for the vertices.
typedef union {
    func_80199448_arg0 *list;
    func_800BB368_out *vertices;
    u8 *bytes;
} func_80199448_data;

#define FUNC_80198E88_MASK_3FFC 0x3FFC

#define FUNC_80198E88_VALUE_3C000000 0x3C000000

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 pad1[0x3];
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[0x3];
    /** 0x08 */ u8 unk8;
    /** 0x09 */ u8 pad9[0x3];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 padD[0x3];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_80198E88_quad;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ func_80198E88_quad unk4[1];
} func_80198E88_arg0;

// The match needs one local for the list, and then for the vertices.
typedef union {
    func_80198E88_arg0 *list;
    func_800BB368_out *vertices;
    u8 *bytes;
} func_80198E88_data;

// The match needs one local for the file, the counter and the vectors written; separate ones change the registers.
typedef union {
    D_801C55BC_Struct *file;
    s32 word;
    SVECTOR *vector;
} func_801A17E8_value;

// The match needs one local for both the entry and the script pointer.
typedef union {
    D_801C5B3C_Struct *entry;
    s16 *args;
} func_801A17E8_source;

func_80199448_quad *func_80199448(func_80199448_arg0 *arg0, func_800BB368_out *arg1, u8 *arg2);

func_80198E88_quad *func_80198E88(func_80198E88_arg0 *arg0, func_800BB368_out *arg1, u8 *arg2);

void func_80192EB4(SVECTOR *arg0, s32 arg1);

#define FUNC_80195370_POINTS_COUNT 9

#define FUNC_80195370_MODE 0xE1000040

typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ union {
        SVECTOR points[FUNC_80195370_POINTS_COUNT];
        struct {
            /** 0x00 */ u8 pad0[0x20];
            /** 0x20 */ SVECTOR unk20;
            /** 0x28 */ SVECTOR unk28;
        } sv;
    } unkB0;
    /** 0xF8 */ u8 padF8[0x4];
    /** 0xFC */ s32 unkFC;
} func_80195370_view;

// A draw mode packet and a gouraud triangle in one.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s32 unk20;
} func_80195370_prim;

#define FUNC_8019BA40_CODE_G4 0x3A

#define FUNC_8019BA40_MASK_2FFFFFF 0x2FFFFFF

#define FUNC_8019BA40_VALUE_38000000 0x38000000

#define FUNC_80194544_MASK_FFF 0xFFF

s32 func_8019447C(EffectMesh *arg0);

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
} func_80199AA8_triangle;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ func_80199AA8_triangle unk4[1];
} func_80199AA8_arg0;

// The match needs one local for the list, and then for the vertices.
typedef union {
    func_80199AA8_arg0 *list;
    u8 *bytes;
    u8 *vertices;
} func_80199AA8_data;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
} func_80199CD4_quad;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ func_80199CD4_quad unk4[1];
} func_80199CD4_arg0;

// The match needs one local for the list, and then for the vertices.
typedef union {
    func_80199CD4_arg0 *list;
    u8 *bytes;
    u8 *vertices;
} func_80199CD4_data;

func_80199AA8_triangle *func_80199AA8(func_80199AA8_arg0 *arg0, u8 *arg1, u8 *arg2);
func_80199CD4_quad *func_80199CD4(func_80199CD4_arg0 *arg0, u8 *arg1, u8 *arg2);

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} func_80199F4C_header;

typedef struct {
    /** 0x0 */ u8 pad0[0x4];
    /** 0x4 */ u16 unk4[4];
} func_80199F4C_quad;

typedef struct {
    /** 0x00 */ u8 pad0[0xC];
    /** 0x0C */ u16 unkC[4];
    /** 0x14 */ u8 pad14[0x4];
} func_80199F4C_quad2;

typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ s32 unk60;
    /** 0x64 */ s32 unk64;
    /** 0x68 */ u8 pad68[0x18];
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
    /** 0x88 */ u8 pad88[0x8];
    /** 0x90 */ s32 unk90;
    /** 0x94 */ s32 unk94;
} func_8019BE50_scratch;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
} func_80193BA0_work;

#define FUNC_80193BA0_UNK_100 0x100

// EffectSkeleton's count is a byte, and func_80193BA0 also reads it with the byte after it as one halfword.
typedef struct {
    /** 0x00 */ union {
        /** 0x00 */ u16 hw;
        /** 0x00 */ u8 b;
    } unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 pad4[4];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ EffectJoint entries[0];
} func_80193BA0_skeleton;

#define FUNC_8019BE50_CODE_FT4 0x2E000000
#define FUNC_8019BE50_MASK_3C0 0x3C0
#define FUNC_8019BE50_FLAG_100 0x100
#define FUNC_8019BE50_TPAGE_FLAG_100 0x100
#define D_801C5B40_VALUE_7654 0x7654
#define D_801C5B4C_FLAG_80 0x80
#define D_801C5B4C_VALUE_FF 0xFF
#define D_801C5BCC_VALUE_FF 0xFF
#define D_801C5BCC_FLAG_80 0x80
#define FUNC_8019123C_VALUE_FFF0 0xFFF0
#define FUNC_8019123C_FLAG_4000 0x4000
#define FUNC_8019123C_MASK_3FFF 0x3FFF
#define FUNC_8019123C_MASK_3 0x3
#define FUNC_801914A0_COUNT 6
#define FUNC_80191818_FLAG_8000 0x8000
#define FUNC_80191818_MASK_7F00 0x7F00
#define FUNC_80191818_MASK_FF 0xFF
#define FUNC_80191818_MASK_2FFFFFF 0x2FFFFFF
#define FUNC_80191818_VALUE_2C000000 0x2C000000
#define FUNC_80191950_COUNT 12
#define FUNC_80191CC4_FLAG_8000 0x8000
#define FUNC_801924DC_MAX 10000
#define FUNC_801935A0_COUNT 6
#define FUNC_80194EC8_MASK_FFF 0xFFF
#define FUNC_80195C04_COUNT 0xFFF
#define FUNC_80196D64_COUNT 32
#define FUNC_80196D64_CODE_F2 0x40000000
#define FUNC_80196D64_CODE_G2 0x50000000
#define FUNC_8019C050_COUNT 2
#define FUNC_8019C050_HEIGHT 224
#define FUNC_8019C050_INDEX 4080
#define FUNC_8019C050_MASK_FFF 0xFFF
#define FUNC_8019C050_VALUE_101 0x101
#define FUNC_8019EE30_SIZE 20
#define FUNC_801A0128_COUNT 4
#define FUNC_801A01EC_COUNT 4
#define FUNC_801A0788_COUNT 3
#define FUNC_801A08D8_SIZE 16
#define FUNC_801A162C_COUNT 3
#define FUNC_801A1A94_FLAG_8000 0x8000
#define FUNC_801A1A94_MASK_7FFF 0x7FFF
#define FUNC_801A1B38_FLAG_20 0x20
#define FUNC_801A1B38_FLAG_80 0x80
#define FUNC_801A1B38_MASK_1F 0x1F
#define FUNC_801A1B38_MASK_7F 0x7F
#define FUNC_801A1B38_MASK_7FFF 0x7FFF
#define FUNC_801A1B38_VALUE_363 363
#define FUNC_801A1B38_VALUE_FF 0xFF
#define FUNC_801A25DC_MASK_3FFF 0x3FFF
#define FUNC_801A29B0_COUNT 6
#define FUNC_801A29B0_MASK_F 0xF
#define FUNC_801A29B0_OFFSET 10
#define FUNC_801A36FC_VALUE_61 0x61
#define FUNC_801A37F8_OUTER_COUNT 2
#define FUNC_801A37F8_INNER_COUNT 3
#define FUNC_801A4368_COUNT 4
#define FUNC_801A4AFC_VALUE_3 3
#define FUNC_801A5874_COUNT 128
#define FUNC_8019C1EC_MASK_3C0 0x3C0
#define FUNC_8019C1EC_FLAG_100 0x100
#define FUNC_8019C1EC_CODE_FT4 0x2E000000
#define FUNC_801991AC_VALUE_34000000 0x34000000
#define FUNC_801991AC_MASK_3FFC 0x3FFC
#define FUNC_80198BC8_VALUE_34000000 0x34000000
#define FUNC_80198BC8_MASK_3FFC 0x3FFC
#define FUNC_80199AA8_VALUE_34000000 0x34000000
#define FUNC_80199CD4_VALUE_3C000000 0x3C000000

typedef struct {
    /** 0x000 */ D_801C5B20_Struct unk0;
    /** 0x100 */ D_801C5B24_Struct unk100;
    /** 0x150 */ u8 pad150[0x30];
} func_80190184_scratch;

/**
 * func_801914A0, func_80192F80, func_8019E1D8, func_8019EEF0 and func_8019F060 lay the end of
 * D_801C5B20_Struct out differently: their matrix at 0xE0 overlaps both unkD0 and unkF0, and at 0xC0 the matrix
 * of the first and the scale vector of the last two overlap unkD0, so no field of the shared struct can hold them.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xC0];
    /** 0xC0 */ D_801C5B20_Struct_Unk20 unkC0[2];
} func_8019F060_view;

/**
 * func_80192348 keeps four vectors in a row from 0xD0. The first two cover the memory where D_801C5B20_Struct has the
 * matrix unkD0, and the last two that of unkF0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[4];
} func_80192348_view;

/**
 * func_801924DC keeps three vectors in a row from 0xD0, the last one in unkF0. The first two cover the memory
 * where D_801C5B20_Struct has the matrix unkD0.
 */
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ VECTOR unkD0[3];
} func_801924DC_view;

// The match needs func_8019B884 to read D_801C5B20 as a struct member; gcc moves a plain read above the stores
// before it.
typedef struct {
    /** 0x00 */ D_801C5B20_Struct *unk0;
} func_8019B884_view;

typedef union {
    struct {
        /** 0x00 */ u8 pad0[0xD4];
        /** 0xD4 */ VECTOR unkD4;
    } vector;
    struct {
        /** 0x00 */ u8 pad0[0xE0];
        /** 0xE0 */ D_801C5CCC_Struct unkE0;
    } matrix;
} func_80192EB4_view;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 *unk4;
} func_8019447C_arg0;

// func_801935A0 copies six words in a row from 0xB0, where D_801C5B3C_Struct has both unkB0 and unkB8.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ s32 unkB0[FUNC_801935A0_COUNT];
} func_801935A0_entry;

// func_801935A0 keeps six words in a row from 0x30, where D_801C5B20_Struct has the end of unk20, unk40 and unk44.
typedef struct {
    /** 0x00 */ u8 pad0[0x30];
    /** 0x30 */ s32 unk30[FUNC_801935A0_COUNT];
} func_801935A0_scratch;

// The match needs one local for both the graphics buffer and the matrix copied from; with two, the registers differ.
typedef union {
    BattleGfx *gfx;
    MATRIX *matrix;
} func_80190C0C_src;

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ u16 unk8;
    /** 0xA */ u16 unkA;
    /** 0xC */ u16 unkC;
    /** 0xE */ u16 unkE;
} func_80194EC8_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_80194EC8_quad;

// The match needs one local for both the compared value and the address of D_801C5CCC; with two, the last
// address is loaded into another register.
typedef union {
    s32 word;
    D_801C5CCC_Struct *matrix;
} func_80191384_value;

// The match needs one local for both the list searched and the entry returned; with two, the list's address is
// loaded into another register.
typedef union {
    u8 *list;
    D_801C5CCC_Struct *matrix;
} func_80191414_value;

// The match needs one local for both the word copied to and the matrix built there afterwards.
typedef union {
    s32 *words;
    MATRIX *mtx;
} func_801914A0_matrix;

// The match needs one local for the words cleared at the start and the file read after them.
typedef union {
    s32 *words;
    D_801C55BC_Struct *file;
} func_80190234_word;

// The match needs one local for both the file read and the matrix copied to; with two, the registers differ.
typedef union {
    D_801C55BC_Struct *file;
    D_801C668C_Struct *matrix;
} func_80190234_data;

// The match needs one local for both the index passed in and the pointer returned.
typedef union {
    s32 word;
    u8 *ptr;
} func_80190BA4_result;

typedef union {
    D_801C5B3C_Struct *ptr;
    s32 word;
} func_801A62F4_saved;

// The match needs one local for both the list index and the saved D_801C5B3C; with two, gcc merges the saved
// pointer with the local it is copied from.
typedef union {
    D_801C5B3C_Struct *ptr;
    s32 word;
} func_801A4544_saved;

// The match needs one local for both the copy's destination and the old value of the counter; with two, the
// copy's pointers swap registers.
typedef union {
    s32 *words;
    s32 word;
} func_801A4544_dst;

// The match needs one local for both the picked entry and the first byte of each of its parts.
typedef union {
    EffectAnim *anim;
    s32 word;
} func_801A7AF4_result;

// The match needs one local for the saved D_801C5B40, the script's byte offset and the fill value; with separate
// ones, the registers differ.
typedef union {
    s16 *ptr;
    s32 word;
} func_801A78EC_value;

// The match needs one local for both the table entry and the script pointer.
typedef union {
    D_801A9104_Struct *entry;
    s16 *ptr;
} func_801A29B0_src;

// The match needs one local for the unk50 entry, the script pointer and the compared value; with separate ones,
// the registers differ.
typedef union {
    D_801C5B3C_Struct_Unk50 *entry;
    s16 *ptr;
    s32 word;
} func_801A210C_limit;

typedef struct {
    /** 0x00 */ D_801C5CCC_Struct unk0;
    /** 0x20 */ VECTOR unk20;
} func_801A6974_view_Unk60;

// func_801A6974 builds a matrix at 0x60 and a scale vector at 0x80, where D_801C5B20_Struct has unk64 and unk6C.
typedef struct {
    /** 0x00 */ u8 pad0[0x60];
    /** 0x60 */ func_801A6974_view_Unk60 unk60;
} func_801A6974_view;

// The match needs one local for the block read from unkB8, the matrix built in D_801C5B20 and the matrix passed on.
typedef union {
    D_801C5B3C_Struct_UnkBC_Struct *block;
    func_801A6974_view_Unk60 *view;
    MATRIX *mtx;
} func_801A6974_parent;

// The match needs one local for the linked slot, the loop counter, the slot array and the slot index; with separate
// ones, the registers differ.
typedef union {
    BattleEffectSlot *ptr;
    s32 word;
} func_801A488C_value;

// The match needs one local for the file read, the vector found in it and the matrix built on the other path.
typedef union {
    s32 *words;
    SVECTOR *sv;
    MATRIX *mtx;
} func_801A6F28_from;

// func_8019C1EC keeps a texture page and a colour word where D_801C5B20_Struct has two pointers.
typedef struct {
    /** 0x00 */ u8 pad0[0x80];
    /** 0x80 */ s32 unk80;
    /** 0x84 */ s32 unk84;
} func_8019C1EC_scratch;

typedef union {
    func_801991AC_arg0 *list;
    func_800BB368_out *vertices;
    u8 *bytes;
} func_801991AC_data;

typedef union {
    func_80198BC8_arg0 *list;
    func_800BB368_out *vertices;
    u8 *bytes;
} func_80198BC8_data;

// func_8019584C keeps a vector at 0x50 and a matrix at 0x60, where D_801C5B20_Struct has unk60 to unk7C.
typedef struct {
    /** 0x00 */ u8 pad0[0x50];
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ u8 pad58[0x8];
    /** 0x60 */ MATRIX unk60;
} func_8019584C_view;

// func_80198210 keeps vectors in a row from 0xB0, where D_801C5B20_Struct has the end of unkA0, unkC0 and unkD0.
// unkE0 is a vector and a matrix in turn, and its last word takes the flag RotTransSV writes.
typedef struct {
    /** 0x00 */ u8 pad0[0xB0];
    /** 0xB0 */ SVECTOR unkB0;
    /** 0xB8 */ u8 padB8[0x8];
    /** 0xC0 */ SVECTOR unkC0;
    /** 0xC8 */ u8 padC8[0x8];
    /** 0xD0 */ SVECTOR unkD0;
    /** 0xD8 */ u8 padD8[0x8];
    /** 0xE0 */ union {
        SVECTOR sv;
        MATRIX mtx;
    } unkE0;
} func_80198210_view;

typedef struct {
    /** 0x0 */ s32 unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u8 unk6;
    /** 0x7 */ u8 pad7;
} func_8019A228_vertex;

#define FUNC_80196E80_COLUMNS_OFFSET 64
#define FUNC_80196E80_LEVELS_COUNT 48
#define FUNC_80199F4C_CODE_40000000 0x40000000
#define FUNC_80199F4C_MASK_3FFC 0x3FFC
#define FUNC_8019A228_FLAG_1 0x1
#define FUNC_8019A228_FLAG_2 0x2
#define FUNC_8019A228_FLAG_4 0x4
#define FUNC_8019A228_FLAG_8 0x8

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ u16 unk8;
    /** 0xA */ u16 unkA;
    /** 0xC */ u16 unkC;
    /** 0xE */ u16 unkE;
} func_801A5118_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A5118_quad;

// func_80193F90 keeps its own values where D_801C5B20_Struct has matrices and vectors.
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ u16 unkD0;
    /** 0xD2 */ u16 unkD2;
    /** 0xD4 */ u8 padD4[0xE0 - 0xD4];
    /** 0xE0 */ u32 *unkE0;
    /** 0xE4 */ func_800BB368_out *unkE4;
    /** 0xE8 */ s32 unkE8;
    /** 0xEC */ u8 padEC[0xF0 - 0xEC];
    /** 0xF0 */ void *unkF0;
    /** 0xF4 */ void *unkF4;
    /** 0xF8 */ u8 padF8[0xFC - 0xF8];
    /** 0xFC */ s32 unkFC;
} func_80193F90_view;

static void func_8019008C(EffectAnimSet *arg0);
static void func_801900DC(void);
static void func_801900F0(void);
static void func_80190120(void);
static void func_80190184(void);
static void func_80190214(void);
static void func_80190234(void);
static void func_80190500(void);
static void func_80190608(void);
static u8 *func_80190BA4(s32 arg0);
s32 func_80190C0C(func_800B2A84_Node *arg0);
static void func_80190ED0(void);
static void func_80190F9C(void);
static void func_80191998(u16 *arg0, s32 arg1, s32 arg2);
void func_80191818(s32 arg0);
static void func_80191A24(u16 *arg0, s32 arg1);
static void func_80191A44(s32 arg0);
static void func_80191B08(s32 arg0);
void func_80191C24(s32 arg0);
static void func_80191CC4(s32 arg0, s32 arg1, s32 arg2);
static void func_80191620(MATRIX *arg0, MATRIX *arg1);
static void *func_80191664(s32 arg0);
static void func_80191698(void);
static void func_80191B74(s32 arg0);
static s32 func_80191BEC(s32 arg0);
static void func_80192124(void);
static s32 func_801921F4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
RECT *func_80191924(void);
static s32 func_80191950(RECT *arg0, u16 *arg1);
void func_80191014(s32 arg0);
static void func_80191090(s32 arg0);
void func_801911AC(s32 arg0);
D_801C5B3C_Struct *func_8019123C(s32 arg0);
static D_801C5CCC_Struct *func_80191384(void);
static D_801C5CCC_Struct *func_80191414(s32 arg0);
MATRIX *func_801914A0(SVECTOR *arg0, s32 arg1);
s32 func_801916D4(s32 arg0);
s32 func_8019172C(s32 arg0);
static s32 *func_8019175C(s32 arg0);
D_801C5B3C_Struct_UnkD0 *func_801917C8(s32 arg0);
MATRIX *func_80192258(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3);
s32 func_801924DC(VECTOR *arg0, MATRIX *arg1);
static s32 func_80192748(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2);
static void func_801929FC(void);
static void func_80192AA8(void);
static void func_80192D48(void);
void func_80192F80(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3);
static void func_8019327C(void);
void func_801A0A34(void);
void func_8019B5BC(s32 arg0, u32 *arg1);
void func_8019BA40(u32 arg0, u32 arg1, CVECTOR *arg2);
void func_8019B620(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
static s32 func_8019B760(s32 arg0, s32 arg1, s32 arg2);
s32 func_8019B7F0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2);
void func_8019B884(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3);
D_801C5B3C_Struct_UnkBC_Struct *func_801948C0(s32 arg0);
D_801C5B3C_Struct_UnkBC_Struct *func_80194998(BattleEffectSlot *arg0);
s32 func_80194A28(D_801C5B3C_Struct_UnkBC_Struct *arg0);
void func_80194B0C(D_801C5B3C_Struct_UnkBC_Struct *arg0);
void func_80194B58(D_801C5B3C_Struct_UnkBC_Struct *arg0);
void func_80193F08(s16 *arg0, func_800BB368_out *arg1);
s32 func_80193F90(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3);
void func_8019C9DC(s16 *arg0);
void func_8019E1D8(u32 arg0);
void func_8019F2F4(void);
static void func_801A1D00(s32 arg0);
static s32 func_801A5CA8(void);
static s32 func_801A5D34(s32 arg0);
void func_801A15B0(s32 arg0, s32 arg1);
static void func_801A42EC(void);
void func_801A4544(void);
static void func_801A4A50(void);
void func_801A4C0C(void);
void func_801A6CF4(void);
void func_801A72C4(void);
void func_801A7694(void);
static void func_801A7AF4(void);
static void func_801A7AD4(void);
static void func_801A7C00(void);
static void func_801A7E24(void);
static void func_801A78C0(void);
static void func_801A81B4(void);
void RotTransSV(SVECTOR *v0, SVECTOR *v1, s32 *flag); // psxsdk/libgte.h has no prototype for it
void func_801A83A4(void);
void func_800B8FE4(s32 arg0); // bc_object10.h declares battle's own func_801A0000, which clashes with this file's
void func_800B9048(s32 a0); // bc_object10.h clashes here in the same way
void func_800B7D20(s32 arg0); // bc_object10.h clashes here in the same way
void func_801A5C4C(void);
void func_80195718(void);
void func_80195370(BattleEffectSlot *arg0, MATRIX *arg1, SVECTOR *arg2, s32 arg3);
void func_8019A228(func_8019A228_vertex *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
LINE_F2 *func_8019A3DC(func_8019A228_vertex *arg0, func_8019A228_vertex *arg1, LINE_F2 *arg2);
void func_80196E80(func_80196D64_block *arg0, func_80196D64_file *arg1);
void func_801974C4(func_80196D64_block *arg0, func_80196D64_file *arg1);

func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    D_801C55BC_Struct *data; // the match needs one local for both addresses

    func_80026CF0();
    data = &D_801A9644;
    D_801C55BC[0] = data;
    data = &D_801C6A90;
    D_801C55BC[1] = data;
    func_8019008C(arg0);
    func_801A83A4();
    func_801A78C0();
    func_800B2A00(&D_801C55AC, &D_801C559C, sizeof(D_801C559C), 1);
    func_800B2A84(&D_801C55AC, func_80190C0C);
    return &D_801C55AC;
}

static void func_8019008C(EffectAnimSet *arg0) {
    func_80190184();
    D_801C5B28->unkC0 = arg0;
    D_801C5B28->unkBC = 0;
    func_801900DC();
    func_80190234();
    func_80190214();
}

static void func_801900DC(void) {
    D_801C5B28->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_80190120(void) {
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_8000) {
        ResetCallback();
        PadInit(0);
        ResetGraph(0);
        InitGeom();
        srand(1);
    }
    func_80190234();
}

static void func_80190184(void) {
    func_80190184_scratch *scratch = func_800B3698(sizeof(func_80190184_scratch));
    D_801C5B24_Struct *entry;

    D_801C5B20 = scratch->unk100.unk0.unk0 = &scratch->unk0;
    entry = &scratch->unk100;
    D_801C5B24 = entry->unk0.unk4 = entry;
    D_801C5B28 = entry->unk0.unk8 = D_801A8D2C.unk8;
    D_801C5B2C = entry->unk0.unkC = D_801A8D2C.unkC;
    D_801C5B30 = entry->unk0.unk10 = D_801A8D2C.unk10;
    D_801C5B34 = entry->unk0.unk14 = D_801A8D2C.unk14;
    D_801C5B38 = entry->unk0.unk18 = D_801A8D2C.unk18;
}

static void func_80190214(void) {
    func_800B36B8(0x180);
}

static void func_80190234(void) {
    func_80190234_word word;
    func_80190234_data data;
    D_801C668C_Struct *matrix;
    EffectAnim *anim;
    s16 *half;
    s32 i;

    func_80190F9C();
    word.words = D_801C5C4C.words;
    for (i = 0; i < D_801C5C4C_WORDS_COUNT; i++) {
        *word.words++ = 0;
    }
    // The match needs unk30 cleared through locals; direct stores don't match.
    word.words = D_801C5B28->unk30.words;
    *word.words = 0;
    half = &D_801C5B28->unk30.sv.vz;
    *half = 0;
    D_801C5B28->unk2 = 512;
    D_801C5B28->unk84 = PSX_RAM(u8, 0x803F4000);
    D_801C5B28->unk8C = 0x4000;
    D_801C5B24->unk40.half = 0;
    D_801C5B30->unk1C = 0x3814;
    data.file = D_801C55BC[0];
    // The match needs the pointer added first in these three; GET_OFFSET swaps the operands.
    D_801C5B28->unk94 = (s16 *)((u8 *)data.file + data.file->unk4);
    D_801C5B28->unkC4 = (s32 *)((u8 *)data.file + data.file->unk10);
    D_801C5B28->unkC8 = (s32 *)((u8 *)data.file + data.file->unk18);
    word.file = &D_801A8404;
    // The match needs the first offset read through words; as unk0 the registers change.
    D_801C5B28->unk98 = GET_OFFSET(D_801C5B28_Struct_Unk9C, word.file, word.words[0]);
    D_801C5B28->unk9C = GET_OFFSET(D_801C5B28_Struct_Unk9C, word.file, word.file->unk4);
    D_801C5B28->unkA4 = GET_OFFSET(s8, word.file, word.file->unk8);
    D_801C5B28->unkA8 = GET_OFFSET(u8, word.file, word.file->unkC);
    D_801C5B28->unkAC = GET_OFFSET(u8, word.file, word.file->unk10);
    D_801C5B28->unkB0 = GET_OFFSET(u8, word.file, word.file->unk18);
    D_801C5C7C.vx = 256;
    D_801C5C7C.vy = 768;
    D_801C5C7C.vz = 0;
    D_801C5C6C.vy = 512;
    D_801C5C6C.vz = 0x4000;
    matrix = D_801C668C;
    D_801C5B20->unkF0.fields.unk0.word = 0;
    D_801C5B20->unkF0.fields.unk4 = 0;
    RotMatrix(&D_801C5B20->unkF0.sv, &matrix->mtx);
    data.matrix = matrix + 1;
    matrix->mtx.t[0] = matrix->mtx.t[1] = matrix->mtx.t[2] = 0;
    for (i = 0; i < D_801C668C_COUNT - 1; i++) {
        data.matrix->words[0] = matrix->words[0];
        data.matrix->words[1] = matrix->words[1];
        data.matrix->words[2] = matrix->words[2];
        data.matrix->words[3] = matrix->words[3];
        data.matrix->words[4] = matrix->words[4];
        data.matrix->words[5] = matrix->words[5];
        data.matrix->words[6] = matrix->words[6];
        data.matrix->words[7] = matrix->words[7];
        data.matrix++;
    }
    matrix++;
    matrix->mtx.m[0][0] = -ONE;
    matrix++;
    matrix->mtx.m[1][1] = -ONE;
    matrix++;
    // These are m[0][0] and m[1][1]; the match needs the casts, storing to m moves a later load up.
    *(s16 *)&matrix->words[0] = -ONE;
    *(s16 *)&matrix->words[2] = -ONE;
    D_801C5B28->unk74.ptr = D_801C5B28->unk70 = PSX_RAM(u8, 0x80400000);
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_400) {
        D_801C5B34->unk10 = PSX_RAM(u8, 0x80300000);
        D_801C5B34->unk14 = 0x4000;
        D_801C5B28->unk78 = PSX_RAM(u8, 0x80380000);
        D_801C5B28->unk80 = 0x20000;
        D_801C5B28->unk84 = PSX_RAM(u8, 0x80310000);
        D_801C5B28->unk8C = 0x4000;
    }
    D_801C5B38->unk0 = D_801C5B38->unk6 = 0;
    D_801C5B38->unk8.half[0] = 0;
    // The first four bytes of each list are filled as one word.
    *(s32 *)D_801C5BCC = -1;
    *(s32 *)D_801C5B4C = -1;
    anim = D_801C5B28->unkC0->anims;
    D_801C5B28->unkD0 = 0;
    D_801C5B28->unkD1 = anim->unk011;
    D_801C6A08 = 0;
    D_801C6A09 = 0xFF;
}

static void func_80190500(void) {
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_8000) {
        SetGeomOffset(160, 112);
        SetGeomScreen(D_801C5B28->unk2);
        SetGraphDebug(0);
        SetDefDrawEnv(&D_801C680C[0], 0, 0, 320, 224);
        SetDefDrawEnv(&D_801C680C[1], 320, 0, 320, 224);
        SetDefDispEnv(&D_801C68CC[0], 320, 0, 320, 224);
        SetDefDispEnv(&D_801C68CC[1], 0, 0, 320, 224);
        D_801C680C[0].isbg = D_801C680C[1].isbg = 1;
        D_801C68CC[0].screen.y = D_801C68CC[1].screen.y = 8;
        D_801C68CC[0].screen.h = D_801C68CC[1].screen.h = 224;
    }
}

s32 func_80190600(void) {
    return 0;
}

static void func_80190608(void) {
    s32 flags; // the match needs one local for both the tested bit and the word read after it

    flags = D_801C5B28->unk4C & D_801C5B28_STRUCT_UNK4C_FLAG_10;
    if (flags) {
        flags = D_801C5B28->unk40;
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_8000) {
            D_801C5C7C.vy += 32;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_2000) {
            D_801C5C7C.vy -= 32;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_1000) {
            D_801C5C7C.vx -= 32;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_4000) {
            D_801C5C7C.vx += 32;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_4) {
            D_801C5C7C.vz -= 32;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_8) {
            D_801C5C7C.vz += 32;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_1) {
            D_801C5C6C.vz -= 32;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_2) {
            D_801C5C6C.vz += 32;
        }
    }
    flags = D_801C5B28->unk4C & D_801C5B28_STRUCT_UNK4C_FLAG_40;
    if (flags) {
        flags = D_801C5B28->unk40;
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_8000) {
            D_801C5C6C.vx -= 256;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_2000) {
            D_801C5C6C.vx += 256;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_1000) {
            D_801C5C6C.vy -= 256;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_4000) {
            D_801C5C6C.vy += 256;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_1) {
            D_801C5C6C.vz -= 256;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_2) {
            D_801C5C6C.vz += 256;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_4) {
            D_801C5C6C.vz -= 16;
        }
        if (flags & D_801C5B28_STRUCT_UNK40_FLAG_8) {
            D_801C5C6C.vz += 16;
        }
    }
}

s32 func_80190850(void) {
    return D_801C5B28->unk61 & D_801C5B28_STRUCT_UNK61_FLAG_1;
}

void func_80190868(void) {
    // unkC4 starts with a table of byte offsets from its own start, so it is read as both types.
    u8 *sequence = (u8 *)D_801C5B28->unkC4;
    s32 *entry = &D_801C5B28->unkC4[D_801C5B24->unk4A >> 9];

    // The match needs the offset added in its own statement, not inside the call.
    sequence += *entry;
    func_800C4764(sequence, D_801C5B40[1], 0x80);
    D_801C5B40 += 2;
}

void func_801908D8(void) {
    if (D_801C6A08 == 0) {
        u8 *bank = func_80190BA4((D_801C5B24->unk4A >> 9) & 0xF);
        u8 *done = &D_801C5B28->unkA3;

        if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
            D_800F1B7C = 0;
        }
        func_800C49A8(bank, done);
        D_801C5B40++;
    } else {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    }
}

void func_8019098C(void) {
    if (D_801C5B28->unkA3 == 0) {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    } else {
        D_801C5B40++;
    }
}

void func_801909DC(void) {
    func_800C4A00(0x80, 1, D_801C5B24->unk4A >> 9);
    D_801C5B40++;
}

void func_80190A20(void) {
    s32 value = D_801C5B24->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801C5B40++;
}

void func_80190A64(void) {
}

void func_80190A6C(void) {
    s32 value;

    switch (D_801C5B24->unk4A >> 12) {
    case 1:
        value = D_801C5B40[1];
        sndCmdE5(value, D_801C5B40[2]);
        D_801C5B40 += 3;
        break;
    case 2:
        value = D_801C5B40[1]; // never used, but the compiled code only matches with it
        break;
    }
}

void func_80190AD4(void) {
    s32 value = D_801C5B40[1];

    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801C5B40 += 2;
}

void func_80190B38(void) {
    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801C5B40++;
}

static u8 *func_80190BA4(s32 arg0) {
    func_80190BA4_result result;
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;
    s32 value; // The match needs this reused for the index and the table entry.

    result.word = arg0;
    ptr = &D_801C5B28->unkB0[result.word];
    value = *ptr;
    if (value != D_801C5B28_STRUCT_UNKB0_VALUE_FF) {
        ptr = (u8 *)D_801C55BC[value];
        table = (s32 *)(ptr + ((D_801C55BC_Struct *)ptr)->unk18);
        ptr = (u8 *)&table[result.word];
        value = *(s32 *)ptr;
        result.ptr = GET_OFFSET(u8, table, value);
    } else {
        result.ptr = D_801C5B28->unkB8;
    }
    return result.ptr;
}

s32 func_80190C0C(func_800B2A84_Node *arg0) {
    D_801C5B24_Struct *entry;
    func_80190C0C_src src;
    MATRIX *dst;
    s32 word0;
    s32 word1;
    s32 word2;
    s32 word3;
    s32 word4;
    s32 word5;
    s32 word6;
    s32 word7;

    func_80190184();
    D_801C5B24->unk40.bytes[1] = ++D_801C5B28->unk30.sv.vy & 1;
    rand();
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_400) {
        src.gfx = D_800FA5E8;
        D_801C5B34->unk2C = &src.gfx->unk0000[3];
        D_801C5B34->unk24 = 0;
    }
    if (D_800EEC5C & BATTLE_STATE_UNK001) {
        D_801C5B28->unk30.bytes[5] = -1;
    } else {
        D_801C5B28->unk30.bytes[5] = 0;
    }
    D_801C5B24->unk40.bytes[0] = D_801C5B24->unk40.bytes[1];
    entry = D_801C5B24;
    src.gfx = D_800FA5E8;
    entry->unk38 = src.gfx->ot;
    src.matrix = &D_800F02C8;
    dst = &D_801C5CCC[0].mtx;
    /**
     * The matrix is copied a word at a time, which its fields don't allow. The match also needs t written through
     * a cast; storing to it directly lets gcc load D_801C5B28 before the last stores.
     */
    *(u32 *)&dst->m[0][0] = word0 = *(u32 *)&src.matrix->m[0][0];
    *(u32 *)&dst->m[0][2] = word1 = *(u32 *)&src.matrix->m[0][2];
    *(u32 *)&dst->m[1][1] = word2 = *(u32 *)&src.matrix->m[1][1];
    *(u32 *)&dst->m[2][0] = word3 = *(u32 *)&src.matrix->m[2][0];
    // The match needs the cast for an unsigned load; it clears unk12 of D_801C5CCC_Struct.
    *(u32 *)&dst->m[2][2] = word4 = (u16)src.matrix->m[2][2];
    *(u32 *)&dst->t[0] = word5 = src.matrix->t[0];
    *(u32 *)&dst->t[1] = word6 = src.matrix->t[1];
    *(u32 *)&dst->t[2] = word7 = src.matrix->t[2];
    dst = &D_801C5C8C.mtx;
    *(u32 *)&dst->m[0][0] = word0;
    *(u32 *)&dst->m[0][2] = word1;
    *(u32 *)&dst->m[1][1] = word2;
    *(u32 *)&dst->m[2][0] = word3;
    *(u32 *)&dst->m[2][2] = word4;
    *(u32 *)&dst->t[0] = word5;
    *(u32 *)&dst->t[1] = word6;
    *(u32 *)&dst->t[2] = word7;
    D_801C5B28->unk7C = D_800FA5F0;
    D_801C5B28->unkD8.ptr = D_801C5B28->unkD4 + entry->unk40.bytes[1] * D_801C5B28->unkDC;
    D_801C5B28->unk88 = D_801C5B28->unk84 + entry->unk40.bytes[0] * D_801C5B28->unk8C;
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_8000) {
        ClearOTagR(entry->unk38, 4096);
        if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_8000) {
            func_80190608();
        }
    }
    D_801C5B28->unkD2 = 0;
    if (D_801C5B28->unk30.bytes[5] == 0) {
        func_801A7C00();
        func_8019327C();
        func_801A81B4();
    }
    D_801C5B24->unk46 = D_801C5B34->unk4 = 0;
    func_801A0A34();
    SetGeomScreen(D_800FA500);
    D_800FA5F0 = D_801C5B28->unk7C | D_800FA5F0_FLAG_80000000;
    func_80190214();
    return !(D_801C5B38->unk8.half[1] & D_801C5B38_STRUCT_UNKA_FLAG_8000) * 2;
}

static void func_80190EB0(void) {
    func_80190214();
}

static void func_80190ED0(void) {
    s32 *ptr = D_801A8D00;
    s32 i;

    // The match needs the pointer walks; indexing the array makes gcc load D_801C5B20 before the second loop.
    for (i = 0; i < D_801A8D00_COUNT; i++, ptr++) {
        if (*ptr == D_801C5B20->unkF0.fields.unk0.word) {
            return;
        }
    }
    ptr = D_801A8D00;
    for (i = 0; i < D_801A8D00_COUNT; i++, ptr++) {
        if (*ptr == 0) {
            *ptr = D_801C5B20->unkF0.fields.unk0.word;
            return;
        }
    }
}

void func_80190F54(void) {
    s32 *ptr = D_801A8D00;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801C5B20 only once.
    for (i = 0; i < D_801A8D00_COUNT; i++, ptr++) {
        if (*ptr == D_801C5B20->unkF0.fields.unk0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_80190F9C(void) {
    s32 *ptr = D_801A8D00;
    s32 i;

    for (i = 0; i < D_801A8D00_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190FC0(void) {
}

void func_80190FC8(void) {
}

void func_80190FD0(s32 arg0) {
    SystemError(0x6F, arg0);
    while (1) {
        D_801C5B20->unk10++;
    }
}

void func_80191014(s32 arg0) {
    D_801C5B3C_Struct *entry;
    s32 *word;
    s32 i;

    // The match needs the byte offset added first; indexing unk90 swaps the operands.
    entry = GET_OFFSET(D_801C5B3C_Struct, D_801C5B28->unk90, arg0 * sizeof(D_801C5B3C_Struct));
    word = &entry->unk0[1];
    // The match needs the signed limit and the pointer walk; indexing word makes gcc clear it backwards.
    for (i = 0; i < (s32)(sizeof(D_801C5B3C_Struct) / sizeof(s32)) - 1; i++) {
        *word++ = 0;
    }
    entry->unk18.word = 0x03000000;
    entry->unkCC = 0x808080;
    entry->unk8C.pad |= D_801C5B3C_STRUCT_UNK92_FLAG_20;
    entry->unkC8 = D_801C5B38->unkC.half[0];
    entry->unkCA = D_801C5B38->unkC.half[1];
    entry->unk94.pad = D_801C5B30->unk1C;
}

static void func_80191090(s32 arg0) {
    s32 i;
    s32 j;
    s32 value; // The match needs this reused for the D_801C64CC entry; with a separate local, the registers differ.
    s32 current; // The match needs this reused for unk12; with a separate local, the registers differ.
    u8 next;
    u8 *list;
    s16 *entry;

    i = 0;
    value = arg0 & 0x7F;
    list = D_801C5B4C;
    while (1) {
        current = list[i] & 0x7F;
        if (current == value) {
            break;
        }
        i++;
    }
    // The match needs goto here; in a while loop, gcc loads 0xFF only once, before the loop.
shift:
    j = i + 1;
    next = list[j];
    if (next != D_801C5B4C_VALUE_FF) {
        list[i] = next;
        i = j;
        goto shift;
    }
    list[i] = D_801C5B4C_VALUE_FF;
    /**
     * The match needs i to count bytes; with an element index, gcc walks a pointer or shifts the index on each pass.
     * A separate local for the byte count changes the registers.
     * It also needs goto; in a for loop, gcc moves the code that clears the entry in front of the loop.
     */
    list = (u8 *)D_801C64CC;
    i = 0;
    current = D_801C5B28->unk90[arg0 & 0x7F].unk12;
find:
    entry = (s16 *)&list[i];
    value = *entry;
    if (current == value) {
        *entry = 0;
        return;
    }
    i += sizeof(D_801C64CC[0]);
    if (i < (s32)sizeof(D_801C64CC)) {
        goto find;
    }
}

void func_8019114C(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C5BCC;

search:
    val = list[i];
    if (val == D_801C5BCC_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C5BCC_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C5BCC_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_801911AC(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801C5BCC;

loop:
    val = list[i];
    if (val == 0xFF) {
        list[i] = arg0;
        return;
    }
    if ((val & 0x7F) == arg0) {
        return;
    }
    i++;
    goto loop;
}

void func_801911E8(s32 arg0) {
    s32 i;
    u8 val;
    u8 newVal;
    u8 *list;

    D_801C5B3C->unk1C = arg0;
    newVal = D_801C5B24->unk42;
    i = 0;
    list = D_801C5BCC;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801C5BCC_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801C5BCC_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

D_801C5B3C_Struct *func_8019123C(s32 arg0) {
    D_801C5B3C_Struct *entry;
    s8 *list;
    s32 i;
    s32 value;
    s32 index;
    s32 parent;

    value = arg0 & 0xFFFF;
    if (value >= FUNC_8019123C_VALUE_FFF0) {
        value = ~value & FUNC_8019123C_MASK_3;
        if (value == 0) {
            value = D_801C5B3C->unk14;
        } else if (value == 1) {
            value = D_801C5B3C->unk16;
        } else {
            // The match needs the list read as signed bytes, here and below.
            list = (s8 *)D_801C5B4C;
            i = 0;
            parent = D_801C5B3C->unk16;
            // Both loops use goto because gcc loads -1 only once, before the loop, in a while (1) loop.
        search:
            index = list[i];
            if (index == -1) {
                goto missing;
            }
            // The match needs the byte offset added first; indexing unk90 swaps the operands.
            entry = GET_OFFSET(D_801C5B3C_Struct, D_801C5B28->unk90, (index & 0x7F) * sizeof(D_801C5B3C_Struct));
            i++;
            if (entry->unk12 != parent) {
                goto search;
            }
            if (value == 2) {
                value = entry->unk14;
            } else {
                value = entry->unk16;
            }
        }
    } else if (arg0 & FUNC_8019123C_FLAG_4000) {
        value = arg0 & FUNC_8019123C_MASK_3FFF;
        value += D_801C5B3C->unk18.bytes[3];
    }
    list = (s8 *)D_801C5B4C;
    i = 0;
find:
    index = list[i];
    if (index == -1) {
        goto missing;
    }
    entry = GET_OFFSET(D_801C5B3C_Struct, D_801C5B28->unk90, (index & 0x7F) * sizeof(D_801C5B3C_Struct));
    i++;
    if (entry->unk12 == value) {
        goto done;
    }
    goto find;
missing:
    entry = D_801C5B28->unk90;
done:
    return entry;
}

static D_801C5CCC_Struct *func_80191384(void) {
    s32 offset;
    func_80191384_value value;
    u8 *list;

    /**
     * The match needs offset to count bytes, set before the other two locals; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    offset = sizeof(D_801C64CC[0]);
    value.word = D_801C5B3C->unk12;
    list = (u8 *)D_801C64CC;
    for (; offset < (s32)sizeof(D_801C64CC); offset += sizeof(D_801C64CC[0])) {
        if (*(u16 *)&list[offset] == value.word) {
            goto found;
        }
    }
    offset = sizeof(D_801C64CC[0]);
    while (1) {
        if (*(u16 *)&list[offset] == 0) {
            break;
        }
        offset += sizeof(D_801C64CC[0]);
        if (offset >= (s32)sizeof(D_801C64CC)) {
            offset = sizeof(D_801C64CC) - sizeof(D_801C64CC[0]);
            break;
        }
    }
    *(u16 *)&list[offset] = D_801C5B3C->unk12;
found:
    offset *= sizeof(D_801C5CCC_Struct) / sizeof(D_801C64CC[0]);
    value.matrix = D_801C5CCC;
    return GET_OFFSET(D_801C5CCC_Struct, value.matrix, offset);
}

static D_801C5CCC_Struct *func_80191414(s32 arg0) {
    func_80191414_value value;
    s32 offset;
    s32 unk12;

    unk12 = func_8019123C(arg0)->unk12;
    /**
     * The match needs offset to count bytes and to be set before the list; with an index, the code differs.
     * It also needs the pointer added first; GET_OFFSET swaps the operands.
     */
    for (offset = 0, value.list = (u8 *)D_801C64CC; offset < (s32)sizeof(D_801C64CC);
         offset += sizeof(D_801C64CC[0])) {
        if (*(u16 *)&value.list[offset] == unk12) {
            goto found;
        }
    }
    offset = 0;
found:
    offset *= sizeof(D_801C5CCC_Struct) / sizeof(D_801C64CC[0]);
    // The match needs the address in value first; passing D_801C5CCC to GET_OFFSET changes the registers.
    value.matrix = D_801C5CCC;
    value.matrix = GET_OFFSET(D_801C5CCC_Struct, value.matrix, offset);
    if (value.matrix->parts.unk12 != 0) {
        SetGeomScreen(value.matrix->parts.unk12);
    } else {
        SetGeomScreen(D_800FA500);
    }
    return value.matrix;
}

MATRIX *func_801914A0(SVECTOR *arg0, s32 arg1) {
    func_8019F060_view *view;
    func_801914A0_matrix x;
    MATRIX *y;
    MATRIX *z;
    D_801C5B20_Struct_Unk20 *last;
    s32 *src;
    s32 i;

    if (arg1 != 0) {
        src = D_801C668C[0].words;
        x.words = D_801C5B20->unkA0.words;
        last = &((func_8019F060_view *)D_801C5B20)->unkC0[1];
        // The match needs src and x walked, and both matrices of unkC0 reached from the second one.
        for (i = 0; i < FUNC_801914A0_COUNT; i++, x.words++) {
            last[0].wordArray[i] = last[-1].wordArray[i] = *x.words = *src++;
        }
        view = (func_8019F060_view *)D_801C5B20;
        x.mtx = &D_801C5B20->unkA0.mtx;
        RotMatrixX(arg0->vx, x.mtx);
        y = &view->unkC0[0].mtx;
        RotMatrixY(arg0->vy, y);
        z = &view->unkC0[1].mtx;
        RotMatrixZ(arg0->vz, z);
        switch (arg1) {
        case 2:
            MulMatrix2(x.mtx, z);
            MulMatrix(z, y);
            return z;
        case 1:
            MulMatrix2(z, x.mtx);
            MulMatrix0(x.mtx, y, z);
            return z;
        case 3:
            RotMatrixYXZ(arg0, &((func_8019F060_view *)D_801C5B20)->unkC0[1].mtx);
            break;
        default:
            // The callers pass 0, 1, the top four bits of D_801C5B24->unk4A (0 to 15) or a halfword from the
            // script at D_801C5B40, so nothing in the code rules this path out.
            return; // the match needs the bare return: the original sets no return value here
        }
    } else {
        RotMatrix(arg0, &((func_8019F060_view *)D_801C5B20)->unkC0[1].mtx);
    }
    return &((func_8019F060_view *)D_801C5B20)->unkC0[1].mtx;
}

static void func_80191620(MATRIX *arg0, MATRIX *arg1) {
    // The match needs the copy done two words at a time; assigning the struct moves four at a time.
    s32 *dst = (s32 *)arg0;
    s32 *src = (s32 *)arg1;
    s32 first;
    s32 second;

    first = src[0];
    second = src[1];
    dst[0] = first;
    dst[1] = second;
    first = src[2];
    second = src[3];
    dst[2] = first;
    dst[3] = second;
    first = src[4];
    second = src[5];
    dst[4] = first;
    dst[5] = second;
    first = src[6];
    second = src[7];
    dst[6] = first;
    dst[7] = second;
}

static void *func_80191664(s32 arg0) {
    u8 *ret;

    ret = D_801C5B28->unk74.ptr;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C5B28->unk74.ptr = ret + arg0;
    return ret;
}

static void func_80191698(void) {
    s32 value;

    value = D_801C5B28->unk74.word - D_801C5B20->unkF0.fields.unk0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801C5B28->unk74.word = value;
}

#ifdef NON_MATCHING
s32 func_801916D4(s32 arg0) {
    s32 value = rand();

    if (value & 1) {
        return -((u32)(value * arg0) >> 15);
    }
    return (u32)(value * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801916D4);
#endif

#ifdef NON_MATCHING
s32 func_8019172C(s32 arg0) {
    return (u32)(rand() * arg0) >> 15;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019172C);
#endif

static s32 *func_8019175C(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801C5B28->unkAC[arg0];
    ptr = (u8 *)D_801C55BC[*ptr];
    table = (s32 *)(ptr + ((D_801C55BC_Struct *)ptr)->unkC);
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(s32, table, *(s32 *)ptr);
}

void func_801917A8(void) {
}

void func_801917B0(void) {
}

void func_801917B8(void) {
}

void func_801917C0(void) {
}

D_801C5B3C_Struct_UnkD0 *func_801917C8(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801C5B28->unkAC[arg0];
    ptr = (u8 *)D_801C55BC[*ptr];
    table = (s32 *)(ptr + ((D_801C55BC_Struct *)ptr)->unkC);
    D_801C5B20->unkF0.fields.unkC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801C5B3C_Struct_UnkD0, table, *(s32 *)ptr);
}

#ifdef NON_MATCHING
void func_80191818(s32 arg0) {
    D_801C5B3C_Struct_UnkD0 *records;
    s32 *table;
    s32 offset;

    D_801C5B3C->unkCC = (D_801C5B3C->unkCC & FUNC_80191818_MASK_2FFFFFF) | FUNC_80191818_VALUE_2C000000;
    if (!(arg0 & FUNC_80191818_FLAG_8000)) {
        records = func_801917C8(arg0);
        offset = records->unk0;
        D_801C5B3C->unkCA &= ~D_801C5B3C_STRUCT_UNKCA_FLAG_8000;
    } else {
        records = func_801917C8((arg0 & FUNC_80191818_MASK_7F00) >> 8);
        offset = records[arg0 & FUNC_80191818_MASK_FF].unk0;
        D_801C5B3C->unkCA |= D_801C5B3C_STRUCT_UNKCA_FLAG_8000;
    }
    table = D_801C5B20->unkF0.fields.unkC.wordPtr;
    D_801C5B3C->unkD0 = records;
    D_801C5B3C->unkD4 = records;
    D_801C5B3C->unkE4 = table;
    D_801C5B3C->unkDC = D_801C5B3C->unkCA;
    D_801C5B3C->unkD8 = GET_OFFSET(s32, table, offset);
    func_801911E8(5);
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191818);
#endif

RECT *func_80191924(void) {
    D_801C5B30_Struct *p = D_801C5B30;
    RECT *rect = D_801C678C;

    rect += p->unk40.parts.unk3++ & 0xF;
    return rect;
}

static s32 func_80191950(RECT *arg0, u16 *arg1) {
    if (D_801C5B28->unkD2 < FUNC_80191950_COUNT) {
        D_801C5B28->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

static void func_80191998(u16 *arg0, s32 arg1, s32 arg2) {
    D_801C5B30_Struct *p = D_801C5B30;
    RECT *rect = D_801C678C;
    s32 value;
    s32 x;
    s32 y;
    s32 part; // The match needs one variable for both parts of arg1.

    rect += p->unk40.parts.unk3++ & 0xF;
    value = D_801C5B30->unk1C; // The match needs D_801C5B30 loaded again here instead of using p.
    x = (value & 0x3F) << 4;
    y = (value & 0x7FC0) >> 6;
    part = arg1 & 0xFF;
    x += part;
    part = (arg1 & 0x1F00) >> 8;
    y += part;
    rect->x = x;
    rect->y = y;
    rect->w = arg2;
    rect->h = 1;
    func_800BB024(rect, arg0);
}

static void func_80191A24(u16 *arg0, s32 arg1) {
    func_80191998(arg0, arg1, 0x100);
}

static void func_80191A44(s32 arg0) {
    D_801C5B28_Struct_Unk9C *entry;
    s32 *ptr; // The match needs the same variable for the D_801C55BC entry and the table entry.
    s32 *table;
    s32 value; // The match needs this reused for the table entry and the first part of unk4.
    s32 part; // The match needs this reused for the index and the second part of unk4.
    s16 y;

    part = D_801C5B28->unkA4[arg0] & 0x7F;
    D_801C5B20->unkF0.fields.unk8 = D_801C5B28->unkA4[arg0] & D_801C5B28_STRUCT_UNKA4_FLAG_80;
    ptr = (s32 *)D_801C55BC[part];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801C55BC_Struct *)ptr)->unk14);
    ptr = &table[arg0];
    value = *ptr;
    D_801C5B20->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, (value & 0xFFFFFF));
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801C5B28_Struct_Unk9C, D_801C5B28->unk98, arg0 * sizeof(D_801C5B28_Struct_Unk9C));
    D_801C5B20->unkF0.fields.unk0.structPtr = entry;
    value = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801C5B28_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    part = y;
    D_801C5B20->unkF0.fields.unk4 =
        (D_801C5B3C->unk8C.pad & 0x60) | value | part | D_801C5B20->unkF0.fields.unk8;
}

static void func_80191B08(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801C55BC entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801C5B28->unkA8[arg0];
    ptr = (s32 *)D_801C55BC[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801C55BC_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801C5B20->unkF0.fields.unkC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801C5B20->unkF0.fields.unk0.structPtr =
        GET_OFFSET(D_801C5B28_Struct_Unk9C, D_801C5B28->unk9C, arg0 * sizeof(D_801C5B28_Struct_Unk9C));
}

static void func_80191B74(s32 arg0) {
    D_801C5B28_Struct_Unk9C *entry;
    s32 flag;
    s32 x;
    s16 y;

    flag = D_801C5B28->unkA4[arg0] & D_801C5B28_STRUCT_UNKA4_FLAG_80;
    // The match needs the byte offset added first; indexing unk98 swaps the operands.
    entry = GET_OFFSET(D_801C5B28_Struct_Unk9C, D_801C5B28->unk98, arg0 * sizeof(D_801C5B28_Struct_Unk9C));
    x = (entry->unk0 & 0xFC0) >> 6;
    y = entry->unk2 & D_801C5B28_STRUCT_UNK9C_UNK2_FLAG_100;
    y >>= 4;
    D_801C5B20->unkF0.fields.unkC.word = (D_801C5B3C->unk8C.pad & 0x60) | flag | x | y;
    D_801C5B20->unkF0.fields.unk8 = 0;
}

static s32 func_80191BEC(s32 arg0) {
    return ((D_801C5B28->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C5B28->unk9C[arg0].unk2 & 0x1FF) << 6);
}

void func_80191C24(s32 arg0) {
    D_801C5B28_Struct_Unk9C *entry;
    s32 window;
    s32 value; // The match needs this reused for each part instead of one expression.

    func_80191A44(arg0);
    entry = D_801C5B20->unkF0.fields.unk0.structPtr;
    window = entry->unk0 & 0x38;
    window <<= 7;
    value = entry->unk2 & 0xF8;
    value <<= 12;
    window |= value;
    value = entry->unk4;
    if (D_801C5B20->unkF0.fields.unk8 & D_801C5B20_STRUCT_UNKF8_FLAG_80) {
        value *= 2;
    }
    value = ((~value + 1) & 0xF8) >> 3;
    window |= value;
    value = ((~entry->unk6 + 1) & 0xF8) << 2;
    window |= value;
    D_801C5B20->unkF0.fields.unk8 = window | 0xE2000000; // GP0(E2h), the GPU's texture window command
}

static void func_80191CC4(s32 arg0, s32 arg1, s32 arg2) {
    s32 count;
    s16 *src;
    u16 *dst;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;

    // The match needs both pointers loaded in each branch; loading them once after it drops the test.
    if (D_801C5B20->unkF0.pointers.unk4 == 256) {
        count = 256;
        src = D_801C5B20->unkF0.pointers.unk0;
        dst = D_801C5B20->unkF0.pointers.unk8;
    } else {
        count = D_801C5B20->unkF0.pointers.unk4;
        src = D_801C5B20->unkF0.pointers.unk0;
        dst = D_801C5B20->unkF0.pointers.unk8;
    }
    red = arg0;
    if (red >= 32) {
        red = 31;
    }
    green = arg1;
    if (green >= 32) {
        green = 31;
    }
    blue = arg2;
    green <<= 5;
    if (blue >= 32) {
        blue = 31;
    }
    blue <<= 10;
    // The match needs the loop to count down, and the parameters reused for the three parts of the result.
    for (; count > 0; count--) {
        color = *src;
        arg0 = (color & 0x1F) + red;
        if (arg0 >= 0x20) {
            arg0 = 0x1F;
        } else if (arg0 < 0) {
            arg0 = 0;
        }
        arg1 = (color & 0x3E0) + green;
        if (arg1 >= 0x3E0) {
            arg1 = 0x3E0;
        } else if (arg1 < 0x20) {
            arg1 = 0;
        }
        arg2 = (color & 0x7C00) + blue;
        if (arg2 >= 0x7C00) {
            arg2 = 0x7C00;
        } else if (arg2 < 0x400) {
            arg2 = 0;
        }
        color &= FUNC_80191CC4_FLAG_8000;
        color |= arg0 | arg1 | arg2;
        *dst = color;
        src++;
        dst++;
    }
    if (D_801C5B20->unkF0.pointers.unk4 == 256) {
        func_80191A24(D_801C5B20->unkF0.pointers.unk8, D_801C5B20->unkF0.pointers.unkC);
    } else {
        func_80191998(D_801C5B20->unkF0.pointers.unk8, D_801C5B20->unkF0.pointers.unkC,
                      D_801C5B20->unkF0.pointers.unk4);
    }
}

void func_80191E24(void) {
    u32 color = D_801C5B20->unkF0.fields.unk0.word;
    s32 red = color & 0xFF;
    s32 green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    s32 blue = (color >> 16) & 0xFF;

    color &= 0xFF000000;
    red = red * D_801C5B20->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801C5B20->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801C5B20->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801C5B20->unkF0.fields.unkC.word = red | green | blue | color;
}

void func_80191F44(void) {
    u32 color;
    s32 red;
    s32 green;
    s32 blue;

    if (D_801C5B20->unkF0.fields.unk4 >= 256) {
        D_801C5B20->unkF0.fields.unk4 = 256;
    }
    if (D_801C5B20->unkF0.fields.unk4 < 0) {
        D_801C5B20->unkF0.fields.unk4 = 0;
    }
    color = D_801C5B20->unkF0.fields.unk0.word;
    red = color & 0xFF;
    green = (s32)(color & 0xFF00) >> 8; // the match needs the cast for a signed shift
    blue = (color >> 16) & 0xFF;
    color &= 0xFF000000;
    red = red * D_801C5B20->unkF0.fields.unk4 / 256;
    if (red > 0xFF) {
        red = 0xFF;
    } else if (red <= 0) {
        red = 0;
    }
    green = green * D_801C5B20->unkF0.fields.unk4 / 256;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green <= 0) {
        green = 0;
    }
    blue = blue * D_801C5B20->unkF0.fields.unk4 / 256;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue <= 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    D_801C5B20->unkF0.fields.unkC.word = red | green | blue | color;
}

#ifdef NON_MATCHING
static u32 func_801920A0(u32 arg0, s32 arg1) {
    SVECTOR color;

    color.vx = arg0 & 0xFF;
    color.vy = (arg0 >> 8) & 0xFF;
    color.vz = (arg0 >> 16) & 0xFF;
    gte_lddp(arg1 << 4);
    gte_ldsv(&color);
    gte_gpf1();
    gte_stsv(&color);
    return (color.vx & 0xFF) | ((color.vy & 0xFF) << 8) | ((color.vz & 0xFF) << 16) | (arg0 & 0xFF000000);
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801920A0);
#endif

static void func_80192124(void) {
    s32 red = D_801C5B20->unkF0.fields.unk0.word;
    s32 green;
    s32 blue;

    if (red > 0xFF) {
        red = 0xFF;
    } else if (red < 0) {
        red = 0;
    }
    green = D_801C5B20->unkF0.fields.unk4;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801C5B20->unkF0.fields.unk8;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    D_801C5B20->unkF0.fields.unk0.word = red;
    D_801C5B20->unkF0.fields.unk4 = green;
    D_801C5B20->unkF0.fields.unk8 = blue;
    D_801C5B20->unkF0.fields.unkC.word = red | (green << 8) | (blue << 16);
}

void func_801921EC(void) {
}

static s32 func_801921F4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801C5B20->unkF0.fields.unkC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

MATRIX *func_80192258(struct EffectAttachment *arg0, s32 arg1, s32 arg2, MATRIX *arg3) {
    D_801C5B20_Struct *scratch = D_801C5B20;
    EffectMesh *mesh;
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    EffectJoint *other;

    mesh = arg0->mesh;
    scratch->unkC0.words[0] = 0;
    skeleton = mesh->skeleton;
    joints = skeleton->joints;
    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
        arg1 &= ~EFFECT_SKELETON_FLAG_80;
    }
    joint = &joints[arg1];
    if (joint->unk000 >= 0) {
        other = &joints[joint->unk000];
        scratch->unkC0.sv.vz = (other->unk002 * arg2) >> 12;
    } else {
        scratch->unkC0.sv.vz = 0;
    }
    CompMatrix(arg3, &joint->mtx, &D_801C5B20->unkD0.mtx);
    SetRotMatrix(&D_801C5B20->unkD0.mtx);
    SetTransMatrix(&D_801C5B20->unkD0.mtx);
    RotTrans(&D_801C5B20->unkC0.sv, &D_801C5B20->unkF0.vec, &D_801C5B20->unkF0.vec.pad);
    return &D_801C5B20->unkD0.mtx;
}

void func_80192348(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    VECTOR *axis; // the original never sets it, and nothing calls this function
    VECTOR *axes = ((func_80192348_view *)D_801C5B20)->unkD0;

    axes[3].vx = arg1->vx - arg0->vx;
    axes[3].vy = arg1->vy - arg0->vy;
    axes[3].vz = arg1->vz - arg0->vz;
    SquareRoot0(VectorNormal(&axes[3], &axes[3]));
    axis[1].vz = -axes[3].vx;
    axis[1].vy = 0;
    axis[1].vx = axes[3].vz;
    VectorNormal(&axes[1], &axes[1]);
    OuterProduct12(&axes[3], &axes[1], &axes[2]);
    VectorNormal(&axes[2], &axes[2]);
    arg2->m[0][0] = axes[1].vx;
    arg2->m[0][1] = axes[1].vy;
    arg2->m[0][2] = axes[1].vz;
    arg2->m[1][0] = axes[2].vx;
    arg2->m[1][1] = axes[2].vy;
    arg2->m[1][2] = axes[2].vz;
    arg2->m[2][0] = axes[3].vx;
    arg2->m[2][1] = axes[3].vy;
    arg2->m[2][2] = axes[3].vz;
    axes[0].vx = -arg0->vx;
    axes[0].vy = -arg0->vy;
    axes[0].vz = -arg0->vz;
    ApplyMatrixLV(arg2, &axes[0], (VECTOR *)arg2->t);
}

s32 func_801924DC(VECTOR *arg0, MATRIX *arg1) {
    s32 ret;
    s32 x = arg0->vx;
    s32 y = arg0->vy;
    s32 z = arg0->vz;
    VECTOR *axes = ((func_801924DC_view *)D_801C5B20)->unkD0;

    while (ABS(x) > FUNC_801924DC_MAX || ABS(y) > FUNC_801924DC_MAX || ABS(z) > FUNC_801924DC_MAX) {
        x = (x & 1) + x / 2;
        y = (y & 1) + y / 2;
        z = (z & 1) + z / 2;
    }
    axes[2].vx = x;
    axes[2].vy = y;
    axes[2].vz = z;
    SquareRoot0(VectorNormal(&axes[2], &axes[2]));
    axes[0].vx = axes[2].vz;
    axes[0].vy = 0;
    axes[0].vz = -axes[2].vx;
    VectorNormal(&axes[0], &axes[0]);
    OuterProduct12(&axes[2], &axes[0], &axes[1]);
    VectorNormal(&axes[1], &axes[1]);
    arg1->m[0][0] = axes[0].vx;
    arg1->m[0][1] = axes[0].vy;
    arg1->m[0][2] = axes[0].vz;
    arg1->m[1][0] = axes[1].vx;
    arg1->m[1][1] = axes[1].vy;
    arg1->m[1][2] = axes[1].vz;
    arg1->m[2][0] = axes[2].vx;
    arg1->m[2][1] = axes[2].vy;
    arg1->m[2][2] = axes[2].vz;
    return ret; // The original returns $s3 without setting it. Making this void or setting ret breaks the match.
}

s32 func_80192688(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 ret;

    D_801C5B20->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801C5B20->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801C5B20->unkF0.vec.vz = arg1->vz - arg0->vz;
    ret = func_801924DC(&D_801C5B20->unkF0.vec, arg2);
    D_801C5B20->unkF0.vec.vx = -arg0->vx;
    D_801C5B20->unkF0.vec.vy = -arg0->vy;
    D_801C5B20->unkF0.vec.vz = -arg0->vz;
    // The translation words of the matrix are the first three words of a VECTOR.
    ApplyMatrixLV(arg2, &D_801C5B20->unkF0.vec, (VECTOR *)arg2->t);
    return ret;
}

static s32 func_80192748(SVECTOR *arg0, SVECTOR *arg1, MATRIX *arg2) {
    s32 angle;
    s32 ret;

    D_801C5B20->unkF0.vec.vx = arg1->vx - arg0->vx;
    D_801C5B20->unkF0.vec.vy = arg1->vy - arg0->vy;
    D_801C5B20->unkF0.vec.vz = arg1->vz - arg0->vz;
    angle = (func_801921F4(arg0->vx, arg0->vz, arg1->vx, arg1->vz) + 0x400) & 0xFFF;
    // Both negations below are written as a ones' complement plus one because a minus sign compiles to negu, not the
    // original's nor and addiu.
    if (angle < 0x800) {
        D_801C5B20->unkF0.vec.vy = ~D_801C5B20->unkF0.vec.vy + 1;
    }
    D_801C5B20->unkF0.vec.vz = ~D_801C5B20->unkF0.vec.vz + 1;
    ret = 0;
    angle = func_801921F4(arg0->vy, arg0->vz, arg1->vy, arg1->vz);
    // The match needs two ifs; with && gcc merges the two comparisons into one.
    if (angle > 0x400) {
        if (angle < 0xC00) {
            ret = -1;
        }
    }
    func_801924DC(&D_801C5B20->unkF0.vec, arg2);
    return ret;
}

void func_80192878(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801C6A0C[D_801C6A0A & (D_801C6A0C_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB024(rect, arg1);
    D_801C6A0A++;
}

void func_801928F4(RECT *arg0, u16 *arg1) {
    RECT *rect = &D_801C6A0C[D_801C6A0A & (D_801C6A0C_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB0DC(rect, arg1);
    D_801C6A0A++;
}

void func_80192970(RECT *arg0, s32 arg1, s32 arg2) {
    RECT *rect = &D_801C6A0C[D_801C6A0A & (D_801C6A0C_COUNT - 1)];

    rect->x = arg0->x;
    rect->y = arg0->y;
    rect->w = arg0->w;
    rect->h = arg0->h;
    func_800BB140(rect, arg1, arg2);
    D_801C6A0A++;
}

void func_801929F4(void) {
}

static void func_801929FC(void) {
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801C5B3C->unk94);
    gte_rt();
    gte_mvlvtr();
}

static void func_80192AA8(void) {
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);
    func_80192EB4_view *view;
    D_801C5CCC_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801C5B3C->unk94);
    gte_rt();
    gte_mvlvtr();
    view = (func_80192EB4_view *)D_801C5B20;
    view->vector.unkD4.vx = D_801C5B3C->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801C5B3C->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801C5B3C->unk8C.vz << 4;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    matrix->mtx.t[0] = entry->mtx.t[0];
    matrix->mtx.t[1] = entry->mtx.t[1];
    matrix->mtx.t[2] = entry->mtx.t[2];
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
    gte_SetRotMatrix(&matrix->mtx);
}

void func_80192C14(void) {
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);
    D_801C5B20_Struct *unk5C;
    D_801C668C_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801C5B3C->unk94);
    gte_rt();
    gte_mvlvtr();
    unk5C = D_801C5B20;
    // The matrix copied below overwrites these three words.
    unk5C->unkD0.words[1] = unk5C->unkF0.vec.vx;
    unk5C->unkD0.words[2] = unk5C->unkF0.vec.vy;
    unk5C->unkD0.words[3] = unk5C->unkF0.vec.vz;
    matrix = &unk5C->unkD0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    matrix->mtx.t[0] = entry->mtx.t[0];
    matrix->mtx.t[1] = entry->mtx.t[1];
    matrix->mtx.t[2] = entry->mtx.t[2];
    ScaleMatrix(&matrix->mtx, &unk5C->unkF0.vec);
}

static void func_80192D48(void) {
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);
    func_80192EB4_view *view;
    D_801C5CCC_Struct *matrix;

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801C5C4C.sv[0]);
    gte_rt();
    gte_mvlvtr();
    view = (func_80192EB4_view *)D_801C5B20;
    view->vector.unkD4.vx = D_801C5B3C->unk8C.vx << 4;
    view->vector.unkD4.vy = D_801C5B3C->unk8C.vy << 4;
    view->vector.unkD4.vz = D_801C5B3C->unk8C.vz << 4;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    matrix->mtx.t[0] = entry->mtx.t[0];
    matrix->mtx.t[1] = entry->mtx.t[1];
    matrix->mtx.t[2] = entry->mtx.t[2];
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
    gte_SetRotMatrix(&matrix->mtx);
}

void func_80192EB4(SVECTOR *arg0, s32 arg1) {
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);
    func_80192EB4_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_80192EB4_view *view;
    D_801C5CCC_Struct *matrix;

    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_80192EB4_view *)D_801C5B20;
    RotTrans(arg0, (VECTOR *)transView->matrix.unkE0.mtx.t, &transView->vector.unkD4.vx);
    view = (func_80192EB4_view *)D_801C5B20;
    matrix = &view->matrix.unkE0;
    matrix->words[0] = entry->words[0];
    matrix->words[1] = entry->words[1];
    matrix->words[2] = entry->words[2];
    matrix->words[3] = entry->words[3];
    matrix->words[4] = entry->words[4];
    view->vector.unkD4.vx = view->vector.unkD4.vy = view->vector.unkD4.vz = arg1;
    ScaleMatrix(&matrix->mtx, &view->vector.unkD4);
}

void func_80192F80(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, s32 arg3) {
    D_801C5CCC_Struct *entry;
    func_8019F060_view *transView; // using view for the RotTrans call too swaps a register and breaks the match
    func_8019F060_view *view;

    func_801914A0(arg1, arg3);
    entry = func_80191414(D_801C5B3C->unk9C);
    SetRotMatrix(&entry->mtx);
    SetTransMatrix(&entry->mtx);
    transView = (func_8019F060_view *)D_801C5B20;
    // The translation words of the matrix are the first three words of a VECTOR.
    RotTrans(arg0, (VECTOR *)transView->unkC0[1].mtx.t, &transView->unkC0[0].vec.vx);
    MulMatrix2(&entry->mtx, &((func_8019F060_view *)D_801C5B20)->unkC0[1].mtx);
    view = (func_8019F060_view *)D_801C5B20;
    view->unkC0[0].vec.vx = view->unkC0[0].vec.vy = view->unkC0[0].vec.vz = arg2;
    ScaleMatrix(&view->unkC0[1].mtx, &view->unkC0[0].vec);
    SetRotMatrix(&((func_8019F060_view *)D_801C5B20)->unkC0[1].mtx);
    SetTransMatrix(&((func_8019F060_view *)D_801C5B20)->unkC0[1].mtx);
}

void func_80193054(s32 arg0) {
    D_801C5B3C_Struct *entry = func_8019123C(arg0);
    D_801C5CCC_Struct *matrix = func_80191414(D_801C5B3C->unk9C);

    gte_SetRotMatrix(&matrix->mtx);
    gte_SetTransMatrix(&matrix->mtx);
    gte_ldv0(&entry->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_80193100(void) {
    D_801C5CCC_Struct *entry;

    D_801C5B44 = D_801C5B3C->unkD8;
    D_801C5B20->unk6C = *D_801C5B44++;
    D_801C5B20->unk64.word = D_801C5B28->unk7C;
    entry = func_80191414(D_801C5B3C->unk9C);
    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_ldv0(&D_801C5B3C->unk94);
    gte_rt();
    gte_mvlvtr();
}

void func_801931E4(void) {
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);

    gte_SetRotMatrix(&entry->mtx);
    gte_SetTransMatrix(&entry->mtx);
    gte_func_801934CC();
    gte_rt();
    gte_mvlvtr();
}

// The match needs the goto here. With a loop, gcc loads the globals' addresses before it.
static void func_8019327C(void) {
    s32 value; // The match needs this reused for the list entry, the flags and the function index.
    s32 x;
    s32 y;
    s32 z;

    D_801C5B24->unk44 = 0;
next_entry:
    value = D_801C5B4C[D_801C5B24->unk44];
    if (value == D_801C5B4C_VALUE_FF) {
        return;
    }
    if (D_801C5B24->unk45 == 0 || value & D_801C5B4C_FLAG_80) {
        D_801C5B24->unk42 = value & ~D_801C5B4C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801C5B3C = GET_OFFSET(D_801C5B3C_Struct, D_801C5B28->unk90,
                                D_801C5B24->unk42 * sizeof(D_801C5B3C_Struct));
        value = D_801C5B3C->unk18.bytes[2];
        if (value & D_801C5B3C_STRUCT_UNK1A_FLAG_1) {
            D_801C5B3C->unk68.parts.unk0[0] += D_801C5B3C->unk68.parts.unk18[0] << 12;
            D_801C5B3C->unk68.parts.unk0[1] += D_801C5B3C->unk68.parts.unk18[1] << 12;
            D_801C5B3C->unk68.parts.unk0[2] += D_801C5B3C->unk68.parts.unk18[2] << 12;
        }
        if (value & D_801C5B3C_STRUCT_UNK1A_FLAG_8) {
            D_801C5B3C->unk68.parts.unk0[3] += D_801C5B3C->unk68.parts.unk18[3] << 12;
            D_801C5B3C->unk68.parts.unk0[4] += D_801C5B3C->unk68.parts.unk18[4] << 12;
            D_801C5B3C->unk68.parts.unk0[5] += D_801C5B3C->unk68.parts.unk18[5] << 12;
        }
        D_801C5B3C->unk50[0].word += D_801C5B3C->unk68.parts.unk0[0];
        D_801C5B3C->unk50[1].word += D_801C5B3C->unk68.parts.unk0[1];
        D_801C5B3C->unk50[2].word += D_801C5B3C->unk68.parts.unk0[2];
        D_801C5B3C->unk50[3].word += D_801C5B3C->unk68.parts.unk0[3];
        D_801C5B3C->unk50[4].word += D_801C5B3C->unk68.parts.unk0[4];
        D_801C5B3C->unk50[5].word += D_801C5B3C->unk68.parts.unk0[5];
        value = D_801C5B3C->unk18.bytes[0];
        // The match needs all three read before the first is stored.
        x = D_801C5B3C->unk50[0].half.unk2;
        y = D_801C5B3C->unk50[1].half.unk2;
        z = D_801C5B3C->unk50[2].half.unk2;
        D_801C5B3C->unk8C.vx = x;
        D_801C5B3C->unk8C.vy = y;
        D_801C5B3C->unk8C.vz = z;
        D_801A8D5C[value]();
    }
    D_801C5B24->unk44++;
    goto next_entry;
}

void func_80193470(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193498(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    s32 val5E = temp->unk50[3].half.unk2;
    s32 val62 = temp->unk50[4].half.unk2;
    s32 val66 = temp->unk50[5].half.unk2;

    temp->unk94.vx = val5E;
    temp->unk94.vy = val62;
    temp->unk94.vz = val66;
}

void func_801934C0(void) {
    D_801C5B3C_Struct *src = func_8019123C(*D_801C5B3C->unkA0);
    D_801C5B3C_Struct *dst = D_801C5B3C;

    dst->unk94.vx = src->unk94.vx;
    dst->unk94.vy = src->unk94.vy;
    dst->unk94.vz = src->unk94.vz;
}

void func_80193524(void) {
    D_801C5B3C_Struct *src = func_8019123C(*D_801C5B3C->unkA0);
    D_801C5B3C_Struct *dst = D_801C5B3C;
    s32 val5E = dst->unk50[3].half.unk2;
    s32 val62 = dst->unk50[4].half.unk2;
    s32 val66 = dst->unk50[5].half.unk2;

    dst->unk94.vx = src->unk94.vx + val5E;
    dst->unk94.vy = src->unk94.vy + val62;
    dst->unk94.vz = src->unk94.vz + val66;
}

void func_801935A0(void) {
    D_801C5B3C_Struct *entry = func_8019123C(D_801C5B3C->unkB0.parts.unk0);
    s32 *src = ((func_801935A0_entry *)entry)->unkB0;
    s32 *cur;
    s32 *saved;
    s32 i;

    D_801C5B20->unk20.words.unk0 = D_801C5B3C->unk50[3].word;
    D_801C5B20->unk20.words.unk4 = D_801C5B3C->unk50[4].word;
    D_801C5B20->unk20.words.unk8 = D_801C5B3C->unk50[5].word;
    // Indexing the arrays in the two loops swaps registers and breaks the match.
    cur = ((func_801935A0_entry *)D_801C5B3C)->unkB0;
    saved = ((func_801935A0_scratch *)D_801C5B20)->unk30;
    for (i = 0; i < FUNC_801935A0_COUNT; i++) {
        *saved = *cur;
        *cur = *src++;
        saved++;
        cur++;
    }
    D_801C5B3C->unk50[3].word += entry->unk50[3].word;
    D_801C5B3C->unk50[4].word += entry->unk50[4].word;
    D_801C5B3C->unk50[5].word += entry->unk50[5].word;
    D_801A8D5C[entry->unk18.bytes[0]]();
    D_801C5B3C->unk50[3].word = D_801C5B20->unk20.words.unk0;
    D_801C5B3C->unk50[4].word = D_801C5B20->unk20.words.unk4;
    D_801C5B3C->unk50[5].word = D_801C5B20->unk20.words.unk8;
    cur = ((func_801935A0_entry *)D_801C5B3C)->unkB0;
    saved = ((func_801935A0_scratch *)D_801C5B20)->unk30;
    for (i = 0; i < FUNC_801935A0_COUNT; i++) {
        *cur++ = *saved++;
    }
}

void func_801936E8(void) {
    D_801C5B3C_Struct *src = func_8019123C(D_801C5B3C->unkB0.parts.unk0);
    s32 angle = D_801C5B3C->unk50[5].half.unk2;
    s32 offset;
    s32 val62;

    offset = rcos(angle) >> 4;
    offset *= D_801C5B3C->unk50[3].word >> 8;
    D_801C5B3C->unk94.vz = src->unk94.vz + (offset >> 16);
    offset = rsin(angle) >> 4;
    offset *= D_801C5B3C->unk50[3].word >> 8;
    val62 = D_801C5B3C->unk50[4].half.unk2;
    D_801C5B3C->unk94.vx = src->unk94.vx + (offset >> 16);
    D_801C5B3C->unk94.vy = src->unk94.vy + val62;
}

void func_801937B8(void) {
}

void func_801937C0(void) {
}

void func_801937C8(void) {
    s16 *args = D_801C5B3C->unkA0;
    D_801C5B3C_Struct *from = func_8019123C(args[0]);
    D_801C5B3C_Struct *to = func_8019123C(args[1]);
    D_801C5B3C_Struct *dst;
    s32 delta;
    s32 offset;

    delta = to->unk94.vx - from->unk94.vx;
    dst = D_801C5B3C;
    delta = delta * dst->unk50[0].half.unk2 / 256;
    offset = dst->unk50[3].half.unk2;
    dst->unk94.vx = from->unk94.vx + delta + offset;

    delta = to->unk94.vy - from->unk94.vy;
    delta = delta * dst->unk50[1].half.unk2 / 256;
    offset = dst->unk50[4].half.unk2;
    dst->unk94.vy = from->unk94.vy + delta + offset;

    delta = to->unk94.vz - from->unk94.vz;
    delta = delta * dst->unk50[2].half.unk2 / 256;
    offset = dst->unk50[5].half.unk2;
    dst->unk94.vz = from->unk94.vz + delta + offset;
}

void func_801938D4(void) {
}

void func_801938DC(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    EffectSkeleton *skeleton = D_801C5B30->unk60[temp->unk18.bytes[3]]->unk060.mesh->skeleton;
    s32 flags = *temp->unkA0;
    s32 scale = skeleton->unk002;
    s32 value;

    value = temp->unk50[3].half.unk2;
    if (flags & D_801C5B3C_STRUCT_UNKA0_FLAG_1000) {
        temp->unk94.vx = value + skeleton->unk008 * scale / 256;
    } else {
        temp->unk94.vx = value;
    }
    value = temp->unk50[4].half.unk2;
    if (flags & D_801C5B3C_STRUCT_UNKA0_FLAG_800) {
        temp->unk94.vy = value + skeleton->unk00A * scale / 256;
    } else {
        temp->unk94.vy = value;
    }
    value = temp->unk50[5].half.unk2;
    if (flags & D_801C5B3C_STRUCT_UNKA0_FLAG_400) {
        temp->unk94.vz = value + skeleton->unk00C * scale / 256;
    } else {
        temp->unk94.vz = value;
    }
}

void func_801939D8(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    s32 val52 = temp->unk50[0].half.unk2;
    s32 val56 = temp->unk50[1].half.unk2;
    s32 val5A = temp->unk50[2].half.unk2;

    temp->unk8C.vx = val52;
    temp->unk8C.vy = val56;
    temp->unk8C.vz = val5A;
}

void func_80193A00(void) {
}

void func_80193A08(void) {
}

void func_80193A10(void) {
}

void func_80193A18(void) {
    s16 *args = D_801C5B3C->unkB8[0].ptr;
    D_801C5B28_Struct_Unk9C *entry;
    RECT *rect;
    s16 *dst; // The match needs rect filled through this; storing to its fields moves a later load up.
    s32 x;
    s32 y;
    s32 offset; // The match needs this product in a local; written inline, the two loads swap.

    func_80191A44(args[0]);
    D_801C5B20->unk64.halfPtr = D_801C5B20->unkF0.fields.unkC.halfPtr;
    entry = D_801C5B20->unkF0.fields.unk0.structPtr;
    x = args[1];
    y = args[2];
    D_801C5B20->unk78 = entry->unk4;
    D_801C5B20->unk7C = entry->unk6;
    D_801C5B20->unk70 = D_801C5B3C->unk94.vy;
    D_801C5B20->unk70 &= D_801C5B20->unk7C - 1;

    rect = func_80191924();
    dst = &rect->x;
    *dst++ = x;
    *dst++ = y;
    *dst++ = D_801C5B20->unk78;
    *dst = D_801C5B20->unk7C - D_801C5B20->unk70;
    offset = D_801C5B20->unk70 * sizeof(u16);
    // The match needs the byte offset added first; indexing unk64 swaps the operands.
    func_800BB024(rect, GET_OFFSET(u16, D_801C5B20->unk64.halfPtr, D_801C5B20->unk78 * offset));

    if (D_801C5B20->unk70 != 0) {
        rect = func_80191924();
        dst = &rect->x;
        *dst++ = x;
        *dst++ = D_801C5B20->unk7C - D_801C5B20->unk70 + y;
        *dst++ = D_801C5B20->unk78;
        *dst = D_801C5B20->unk70;
        func_800BB024(rect, D_801C5B20->unk64.halfPtr);
    }
}

void func_80193B78(void) {
}

void func_80193B80(void) {
}

void func_80193B88(void) {
}

void func_80193B90(void) {
}

void func_80193B98(void) {
}

void func_80193BA0(struct EffectAttachment *arg0) {
    func_80193BA0_skeleton *skeleton;
    EffectJoint *joint;
    EffectJoint *parent;
    EffectJoint *entries;
    func_80193BA0_work *work;
    s16 scale;
    s32 i;

    work = func_800B3698(sizeof(func_80193BA0_work));
    skeleton = (func_80193BA0_skeleton *)arg0->mesh->skeleton;
    entries = skeleton->entries;
    if (!(skeleton->unk0.hw & FUNC_80193BA0_UNK_100)) {
        for (i = 0; i < skeleton->unk0.b; i++) {
            joint = &entries[i];
            if (joint->unk000 == -1) {
                RotMatrixYXZ(&joint->unk004, &joint->mtx);
                scale = skeleton->unk2;
                work->unk20.vz = scale;
                work->unk20.vy = scale;
                work->unk20.vx = scale;
                ScaleMatrix(&joint->mtx, &work->unk20);
                joint->mtx.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                joint->mtx.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                joint->mtx.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
            } else {
                RotMatrixYXZ(&joint->unk004, &work->unk0);
                parent = &entries[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
        }
    } else {
        for (i = 0; i < skeleton->unk0.b; i++) {
            joint = &entries[i];
            RotMatrixYXZ(&joint->unk004, &work->unk0);
            work->unk20.vx = joint->unk004.pad;
            work->unk20.vy = joint->unk00C;
            work->unk20.vz = joint->unk00E;
            ScaleMatrixL(&work->unk0, &work->unk20);
            if (joint->unk000 == -1) {
                scale = skeleton->unk2;
                work->unk20.vz = scale;
                work->unk20.vy = scale;
                work->unk20.vx = scale;
                ScaleMatrix(&work->unk0, &work->unk20);
                work->unk0.t[0] = (skeleton->unk8 * skeleton->unk2) >> 8;
                work->unk0.t[1] = (skeleton->unkA * skeleton->unk2) >> 8;
                work->unk0.t[2] = (skeleton->unkC * skeleton->unk2) >> 8;
                joint->mtx = work->unk0;
            } else {
                parent = &entries[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
            work->unk20.vz = 0x4000;
            work->unk20.vy = 0x4000;
            work->unk20.vx = 0x4000;
            ScaleMatrix(&joint->mtx, &work->unk20);
        }
    }
    func_800B36B8(sizeof(func_80193BA0_work));
}

void func_80193E8C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

#ifdef NON_MATCHING
void func_80193F08(s16 *arg0, func_800BB368_out *arg1) {
    D_801C5B20_Struct *scratch = D_801C5B20;
    s32 count = (u16)*arg0++;

    scratch->unkF0.fields.unk0.word = count;
    scratch->unkF0.fields.unk4 = (s32)arg0;
    scratch->unkF0.fields.unk8 = (s32)arg1;
    do {
        gte_func_801A459C(arg0);
        gte_rtps();
        arg0 += 3;
        gte_stsxy(&arg1->unk0);
        arg1++;
        gte_stsz(&arg1->unk4); // the original stores each depth one point further on than its position
        count--;
    } while (count > 0);
    scratch->unkF0.fields.unkC.word = (s32)arg1;
    scratch->unkF0.fields.unk8 = (s32)arg0;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193F08);
#endif

#ifdef NON_MATCHING
s32 func_80193F90(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    func_80193F90_view *view = (func_80193F90_view *)D_801C5B20;
    func_800BB368_out *verts[4];
    func_801A5118_triangle *triangle;
    func_801A5118_quad *quad;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    u32 *table;
    s32 xy[4];
    s32 bothSides;
    s32 clip;
    s32 depth;
    s32 count;
    s32 colour;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u16 page;
    s32 i;

    // What is read and written goes in the original's order: the arguments can lie in the memory it writes.
    view->unkF0 = arg0->unk00;
    view->unkF4 = (void *)arg3;
    bothSides = D_801C5B3C->unkDE;
    view->unkE0 = arg1;
    view->unkFC = bothSides;
    view->unkE4 = arg0->unk04;
    view->unkE8 = (D_801C5B3C->unkCC & FUNC_80191818_MASK_2FFFFFF) | 0x24000000;
    view->unkD0 = arg0->unk08;
    view->unkD2 = arg0->unk0A;
    view = (func_80193F90_view *)D_801C5B20;
    poly3 = view->unkF4;
    triangle = view->unkF0;
    table = view->unkE0;
    count = view->unkD0;
    bothSides = view->unkFC;
    // Each loop runs at least once, as in the original.
    do {
        for (i = 0; i < 3; i++) {
            verts[i] = &view->unkE4[triangle->unk0[i] & FUNC_80194544_MASK_FFF];
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly3->x0 = xy[0];
        *(s32 *)&poly3->x1 = xy[1];
        *(s32 *)&poly3->x2 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        depth = (u16)verts[0]->unk4 + (u16)verts[1]->unk4 + (u16)verts[2]->unk4;
        setlen(poly3, 7);
        page = triangle->unkE;
        uv1 = triangle->unkA;
        poly3->tpage = page;
        uv0 = triangle->unk8;
        poly3->clut = uv1;
        *(u16 *)&poly3->u0 = uv0;
        uv1 = triangle->unkC;
        uv2 = triangle->unk6;
        colour = view->unkE8;
        *(u16 *)&poly3->u1 = uv1;
        *(u16 *)&poly3->u2 = uv2;
        *(s32 *)&poly3->r0 = colour;
        addPrim(&table[depth / 3 >> 4], poly3);
        poly3 = (POLY_FT3 *)PSX_LINK_ADDR(poly3) + 1;
    } while (triangle++, --count > 0);
    view->unkE8 = (view->unkE8 & FUNC_80191818_MASK_2FFFFFF) | 0x2C000000;
    quad = (func_801A5118_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    count = view->unkD2;
    do {
        for (i = 0; i < 4; i++) {
            verts[i] = &view->unkE4[quad->unk0[i] & FUNC_80194544_MASK_FFF];
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly4->x0 = xy[0];
        *(s32 *)&poly4->x1 = xy[1];
        *(s32 *)&poly4->x2 = xy[2];
        *(s32 *)&poly4->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        depth = (u16)verts[0]->unk4 + (u16)verts[1]->unk4 + (u16)verts[2]->unk4 + (u16)verts[3]->unk4;
        setlen(poly4, 9);
        page = quad->unkE;
        uv1 = quad->unkA;
        poly4->tpage = page;
        poly4->clut = uv1;
        uv0 = quad->unk8;
        uv1 = quad->unkC;
        uv2 = quad->unk10;
        uv3 = quad->unk12;
        colour = view->unkE8;
        *(u16 *)&poly4->u0 = uv0;
        *(u16 *)&poly4->u1 = uv1;
        *(u16 *)&poly4->u2 = uv2;
        *(u16 *)&poly4->u3 = uv3;
        *(s32 *)&poly4->r0 = colour;
        addPrim(&table[depth >> 6], poly4);
        poly4 = (POLY_FT4 *)PSX_LINK_ADDR(poly4) + 1;
    } while (quad++, --count > 0);
    view->unkF4 = poly4;
    view->unkF0 = quad;
    return (s32)poly4;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193F90);
#endif

s32 func_801942C4(EffectMesh *arg0, func_800BB1B4_arg1 *arg1, u32 *arg2, s32 arg3, s32 arg4) {
    EffectSkeleton *skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    func_800BB368_out *points;
    u32 *list;
    s16 *data;
    s32 count;
    s32 parts;
    s32 i;
    s32 j;

    list = arg0->parts;
    skeleton = arg0->skeleton;
    joints = skeleton->joints;
    count = *list++;
    SetFarColor(arg1->unk1C.byte.unk1C, arg1->unk1C.byte.unk1D, arg1->unk1C.byte.unk1E);
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        if (arg1->unk20 & (1 << i)) {
            parts = *data++;
            points = arg1->unk04;
            for (j = 0; j < parts; j++) {
                joint = &joints[*data++];
                SetRotMatrix(&joint->mtx);
                SetTransMatrix(&joint->mtx);
                func_80193F08(data, points);
                data = (s16 *)D_801C5B20->unkF0.fields.unk8;
                points = (func_800BB368_out *)D_801C5B20->unkF0.fields.unkC.word;
            }
            data = (s16 *)(((intrptr_t)data + 3) & ~3);
            arg1->unk08 = *data++;
            arg1->unk0A = *data;
            data += 5;
            arg1->unk0C = 0;
            arg1->unk0E = 0;
            arg1->unk00 = data;
            arg1->unk10 = -1;
            arg4 = func_80193F90(arg1, arg2, arg3, arg4);
        }
    }
    return arg4;
}

s32 func_8019447C(EffectMesh *arg0) {
    s32 total = 0;
    u32 *list;
    s16 *data;
    s32 count;
    s32 parts;
    s32 size;
    s32 i;
    s32 j;

    D_801C5B20->unkF0.fields.unkC.word = 0;
    D_801C5B20->unkF0.fields.unk8 = 0;
    list = arg0->parts;
    count = *list++;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)arg0->parts + *list++);
        parts = *data++;
        for (j = 0; j < parts; j++) {
            data++;
            size = *data++;
            total += size;
            size *= 3 * sizeof(s16);
            data = GET_OFFSET(s16, data, size);
        }
        data = (s16 *)(((intrptr_t)data + 3) & ~3);
        size = *data++;
        D_801C5B20->unkF0.fields.unkC.word += size;
        D_801C5B20->unkF0.fields.unk8 += *data;
    }
    return total;
}

#ifdef NON_MATCHING
void func_80194544(struct EffectAttachment *arg0, SVECTOR *arg1) {
    EffectMesh *mesh;
    EffectJoint *joints;
    u32 *list;
    s16 *data;
    u16 *prim;
    SVECTOR *points;
    SVECTOR *point;
    SVECTOR *vertex0;
    SVECTOR *vertex1;
    SVECTOR *vertex2;
    VECTOR moved;
    s32 count;
    s32 parts;
    s32 triangles;
    s32 quads;
    s32 size;
    s32 i;
    s32 j;

    func_800BC420(arg0);
    mesh = arg0->mesh;
    size = func_8019447C(mesh);
    points = (SVECTOR *)D_801C5B28->unk74.ptr + size;
    list = mesh->parts;
    count = *list++;
    joints = mesh->skeleton->joints;
    for (i = 0; i < count; i++) {
        data = (s16 *)((u8 *)mesh->parts + *list++);
        point = points;
        parts = *data++;
        for (j = 0; j < parts; j++) {
            EffectJoint *joint = &joints[*data++];

            SetRotMatrix(&joint->mtx);
            SetTransMatrix(&joint->mtx);
            for (size = *data++; size > 0; size--) {
                gte_func_801A459C(data);
                gte_rt();
                data += 3;
                // The original stores the three halves straight from the GTE, for which the SDK has no macro.
                gte_stlvnl(&moved);
                point->vx = moved.vx;
                point->vy = moved.vy;
                point->vz = moved.vz;
                point++;
            }
        }
        data = (s16 *)(((intrptr_t)data + 3) & ~3);
        triangles = data[0];
        quads = data[1];
        prim = (u16 *)(data + 6);
        for (; triangles > 0; triangles--) {
            VECTOR *edge = (VECTOR *)&D_801C5B20->unkD0.words[4];

            vertex0 = &points[prim[0] & FUNC_80194544_MASK_FFF];
            vertex1 = &points[prim[1] & FUNC_80194544_MASK_FFF];
            vertex2 = &points[prim[2] & FUNC_80194544_MASK_FFF];
            edge->vx = vertex1->vx - vertex0->vx;
            edge->vy = vertex1->vy - vertex0->vy;
            edge->vz = vertex1->vz - vertex0->vz;
            D_801C5B20->unkF0.vec.vx = vertex2->vx - vertex0->vx;
            D_801C5B20->unkF0.vec.vy = vertex2->vy - vertex0->vy;
            D_801C5B20->unkF0.vec.vz = vertex2->vz - vertex0->vz;
            OuterProduct12(edge, &D_801C5B20->unkF0.vec, &D_801C5B20->unkF0.vec);
            VectorNormalS(&D_801C5B20->unkF0.vec, arg1++);
            prim += 8;
        }
        for (; quads > 0; quads--) {
            VECTOR *edge = (VECTOR *)&D_801C5B20->unkD0.words[4];

            vertex0 = &points[prim[0] & FUNC_80194544_MASK_FFF];
            vertex1 = &points[prim[1] & FUNC_80194544_MASK_FFF];
            vertex2 = &points[prim[2] & FUNC_80194544_MASK_FFF];
            edge->vx = vertex1->vx - vertex0->vx;
            edge->vy = vertex1->vy - vertex0->vy;
            edge->vz = vertex1->vz - vertex0->vz;
            D_801C5B20->unkF0.vec.vx = vertex2->vx - vertex0->vx;
            D_801C5B20->unkF0.vec.vy = vertex2->vy - vertex0->vy;
            D_801C5B20->unkF0.vec.vz = vertex2->vz - vertex0->vz;
            OuterProduct12(edge, &D_801C5B20->unkF0.vec, &D_801C5B20->unkF0.vec);
            VectorNormalS(&D_801C5B20->unkF0.vec, arg1++);
            prim += 10;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194544);
#endif

D_801C5B3C_Struct_UnkBC_Struct *func_801948C0(s32 arg0) {
    s32 *data = func_8019175C(arg0 & 0xFF);
    D_801C5B3C_Struct_UnkBC_Struct *block = func_80191664(sizeof(D_801C5B3C_Struct_UnkBC_Struct));
    D_801C5B3C_Struct_UnkBC_Struct_Unk10 *attach = &block->unk10;
    EffectMesh *mesh = &block->unk30;
    struct EffectAttachment_unk00C *state;
    D_801C5B3C_Struct_UnkBC_Struct_Unk40 *entry;

    block->unk8.half = arg0;
    attach->unk4 = mesh;
    mesh->skeleton = (EffectSkeleton *)((u8 *)data + data[1]);
    mesh->parts = (u32 *)((u8 *)data + data[2]);
    mesh->unk008 = (u8 *)data + data[3];
    entry = &block->unk40;
    state = &block->unk20;
    block->unk40.words[6] = (208 << 16) | 320;
    block->unk40.words[5] = 0;
    entry->arg.unk1C.word = 0x808080;
    entry->arg.unk20 = -1;
    entry->arg.unk24 = 0;
    entry->words[10] = 0;
    entry->arg.unk10 = -1;
    block->unk0 = 0;
    block->unk2 = 0;
    state->unk0.bytes[1] = 0;
    block->unk78 = 0x808080;
    func_800BCF6C((struct EffectAttachment *)attach, state, block->unk8.bytes[1]);
    return block;
}

D_801C5B3C_Struct_UnkBC_Struct *func_80194998(BattleEffectSlot *arg0) {
    D_801C5B3C_Struct_UnkBC_Struct *block = func_80191664(sizeof(D_801C5B3C_Struct_UnkBC_Struct));
    D_801C5B3C_Struct_UnkBC_Struct_Unk40 *entry;
    struct EffectAttachment_unk00C *state;

    block->unkC = arg0;
    // The match needs this address taken before the call.
    state = &block->unk20;
    func_80194B58(block);
    entry = &block->unk40;
    // The match needs these two stores made through block.
    block->unk40.words[5] = 0;
    block->unk40.words[6] = (208 << 16) | 320;
    block->unk78 = arg0->unk028.word;
    entry->arg.unk1C.word = block->unk78;
    entry->arg.unk20 = arg0->unk07C;
    entry->arg.unk24 = 0;
    entry->words[10] = 0;
    entry->arg.unk10 = -1;
    block->unk0 = 0;
    block->unk2 = 0;
    state->unk0.bytes[1] = 0;
    return block;
}

// The match needs a return type here, but the original returns no value and no caller uses one.
s32 func_80194A28(D_801C5B3C_Struct_UnkBC_Struct *arg0) {
    struct EffectAttachment *attach = (struct EffectAttachment *)&arg0->unk10;
    struct EffectAttachment_unk00C *state = &arg0->unk20;

    if (D_801C5B24->unk45 == 0 && !(arg0->unk2 & D_801C5B3C_STRUCT_UNKBC_UNK2_FLAG_1) &&
        (arg0->unk0 == 0 || !(arg0->unk2 & D_801C5B3C_STRUCT_UNKBC_UNK2_FLAG_2))) {
        if (arg0->unk0 != 0) {
            if (func_800BCA3C(attach, state) == 1) {
                func_800BCF6C(attach, state, arg0->unk8.bytes[1]);
            }
            arg0->unk0++;
        }
    } else {
        func_800BC420(attach);
    }
    func_800BD1B4(attach, (MATRIX *)&D_801C5B20->unkD0.words[4]);
    if (arg0->unk0 == 0) {
        arg0->unk0++;
    }
}

void func_80194B0C(D_801C5B3C_Struct_UnkBC_Struct *arg0) {
    func_80192AA8();
    arg0->unk2 &= ~D_801C5B3C_STRUCT_UNKBC_UNK2_FLAG_2;
    func_80194A28(arg0);
    arg0->unk2 |= D_801C5B3C_STRUCT_UNKBC_UNK2_FLAG_2;
}

void func_80194B58(D_801C5B3C_Struct_UnkBC_Struct *arg0) {
    BattleEffectSlot *slot = arg0->unkC;

    memcpy(&arg0->unk10, &slot->unk060, sizeof(arg0->unk10));
    arg0->unk30 = *slot->unk060.mesh;
}

void func_80194BA8(void) {
    D_801C5B3C->unkB8[1].unkBCPtr = func_801948C0(D_801C5B40[1]);
    func_801911E8(3);
    D_801C5B40 += 2;
}

void func_80194C00(void) {
    s16 *args = D_801C5B40;
    s32 flags = args[1];
    D_801C5B3C_Struct_UnkBC_Struct *entry = D_801C5B3C->unkB8[1].unkBCPtr;

    switch (D_801C5B24->unk4A >> 12) {
    case 1:
        entry->unk7C = &args[1];
        D_801C5B40 += 3;
        entry->unk2 |= D_801C5B3C_STRUCT_UNKBC_UNK2_FLAG_4;
        break;
    case 8:
        D_801C5B40 += 2;
        entry->unk2 |= flags;
        break;
    case 0:
        D_801C5B40 += 2;
        flags = ~flags; // The match needs this as its own statement; written inline, the registers differ.
        entry->unk2 &= flags;
        break;
    }
}

void func_80194CA8(void) {
    func_80194B0C(D_801C5B3C->unkB8[1].unkBCPtr);
    D_801C5B40++;
}

void func_80194CE4(void) {
}

void func_80194CEC(void) {
    D_801C5B3C_Struct_UnkBC_Struct *entry;
    func_800BB1B4_arg1 *arg;
    EffectMesh *mesh;
    u32 *ot;

    func_80192AA8();
    func_80194A28(D_801C5B3C->unkB8[1].unkBCPtr);
    entry = D_801C5B3C->unkB8[1].unkBCPtr;
    mesh = &entry->unk30;
    arg = &entry->unk40.arg;
    arg->unk04 = D_801C5B28->unk74.structPtr;
    ot = D_801C5B24->unk4C;
    D_801C5B28->unk7C = func_800BB1B4(mesh, arg, ot, 4, D_801C5B28->unk7C);
}

void func_80194D74(void) {
}

void func_80194D7C(void) {
    u8 *data = (u8 *)func_8019175C(D_801C5B40[1]);
    s32 frame = D_801C5B3C->unk94.vx % D_801C5B40[3];
    u8 *frames;
    s32 index;
    s32 x;
    s32 y;

    index = D_801C5B40[2];
    data += ((s32 *)data)[4];
    data += data[index];
    index = data[0];
    x = D_801A8DA4[index];
    y = D_801A8DB0[index];
    frames = &data[frame * 2 + 5];
    D_801C5B20->unkA0.rect.x = frames[0] + x;
    D_801C5B20->unkA0.rect.y = frames[1] + y;
    D_801C5B20->unkA0.rect.w = data[3];
    D_801C5B20->unkA0.rect.h = data[4];
    func_80192970(&D_801C5B20->unkA0.rect, x + data[1], y + data[2]);
    D_801C5B40 += 4;
}

void func_80194EA0(void) {
}

void func_80194EA8(void) {
}

void func_80194EB0(void) {
}

void func_80194EB8(void) {
}

void func_80194EC0(void) {
}

static void func_80194EC8(D_801C5B3C_Struct_UnkBC_Struct *arg0, s16 *arg1, s32 arg2) {
    s32 count;
    u8 *colours;
    func_800BB1B4_arg1 *mesh;
    func_80194EC8_quad *quad;
    func_800BB368_out *vertices;
    func_80194EC8_triangle *triangle;
    POLY_GT3 *poly3;
    POLY_GT4 *poly4;
    s32 index0;
    s32 index1;
    s32 index2;
    s32 index3;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 depth; // also holds the fourth vertex's position, which the match needs
    u8 *depths;

    index0 = arg1[arg2 + 8];
    mesh = &arg0->unk40.arg;
    triangle = (func_80194EC8_triangle *)mesh->unk00;
    count = mesh->unk08;
    vertices = mesh->unk04;
    poly3 = (POLY_GT3 *)D_801C5B28->unk7C;
    colours = D_801C5B28->unk74.ptr + index0 * sizeof(s16);
    // The match needs both loops to count down.
    for (; count > 0; count--) {
        // The indices are turned into byte offsets into the vertices, and later into the colours.
        index0 = (triangle->unk0[0] & FUNC_80194EC8_MASK_FFF) * sizeof(*vertices);
        index1 = (triangle->unk0[1] & FUNC_80194EC8_MASK_FFF) * sizeof(*vertices);
        index2 = (triangle->unk0[2] & FUNC_80194EC8_MASK_FFF) * sizeof(*vertices);
        xy0 = *(s32 *)((u8 *)vertices + index0);
        xy1 = *(s32 *)((u8 *)vertices + index1);
        xy2 = *(s32 *)((u8 *)vertices + index2);
        if (NormalClip(xy0, xy1, xy2) >= 0) {
            *(s32 *)&poly3->x0 = xy0;
            *(s32 *)&poly3->x1 = xy1;
            *(s32 *)&poly3->x2 = xy2;
            depths = (u8 *)&vertices->unk4;
            depth = *(u16 *)(depths + index0);
            depth += *(u16 *)(depths + index1);
            depth += *(u16 *)(depths + index2);
            index0 = index0 / (s32)sizeof(*vertices) * sizeof(s32);
            index1 = index1 / (s32)sizeof(*vertices) * sizeof(s32);
            index2 = index2 / (s32)sizeof(*vertices) * sizeof(s32);
            *(s32 *)&poly3->r0 = *(s32 *)(colours + index0);
            *(s32 *)&poly3->r1 = *(s32 *)(colours + index1);
            *(s32 *)&poly3->r2 = *(s32 *)(colours + index2);
            setcode(poly3, 0x34);
            setPrimLen(poly3, 9);
            poly3->tpage = triangle->unkE;
            poly3->clut = triangle->unkA;
            *(u16 *)&poly3->u0 = triangle->unk8;
            *(u16 *)&poly3->u1 = triangle->unkC;
            *(u16 *)&poly3->u2 = triangle->unk6;
            depth /= 3;
            depth = (depth >> 4) * sizeof(u32);
            AddPrim(GET_OFFSET(u32, D_801C5B24->unk4C, depth), poly3);
            poly3++;
        }
        triangle++;
    }
    count = mesh->unk0A;
    poly4 = (POLY_GT4 *)poly3;
    quad = (func_80194EC8_quad *)triangle;
    for (; count > 0; count--) {
        index0 = (quad->unk0[0] & FUNC_80194EC8_MASK_FFF) * sizeof(*vertices);
        index1 = (quad->unk0[1] & FUNC_80194EC8_MASK_FFF) * sizeof(*vertices);
        index2 = (quad->unk0[2] & FUNC_80194EC8_MASK_FFF) * sizeof(*vertices);
        index3 = (quad->unk0[3] & FUNC_80194EC8_MASK_FFF) * sizeof(*vertices);
        xy0 = *(s32 *)((u8 *)vertices + index0);
        xy1 = *(s32 *)((u8 *)vertices + index1);
        xy2 = *(s32 *)((u8 *)vertices + index2);
        depth = *(s32 *)((u8 *)vertices + index3);
        if (NormalClip(xy0, xy1, xy2) >= 0) {
            *(s32 *)&poly4->x0 = xy0;
            *(s32 *)&poly4->x1 = xy1;
            *(s32 *)&poly4->x2 = xy2;
            *(s32 *)&poly4->x3 = depth;
            depths = (u8 *)&vertices->unk4;
            depth = *(u16 *)(depths + index0);
            depth += *(u16 *)(depths + index1);
            depth += *(u16 *)(depths + index2);
            depth += *(u16 *)(depths + index3);
            index0 = index0 / (s32)sizeof(*vertices) * sizeof(s32);
            index1 = index1 / (s32)sizeof(*vertices) * sizeof(s32);
            index2 = index2 / (s32)sizeof(*vertices) * sizeof(s32);
            index3 = index3 / (s32)sizeof(*vertices) * sizeof(s32);
            *(s32 *)&poly4->r0 = *(s32 *)(colours + index0);
            *(s32 *)&poly4->r1 = *(s32 *)(colours + index1);
            *(s32 *)&poly4->r2 = *(s32 *)(colours + index2);
            *(s32 *)&poly4->r3 = *(s32 *)(colours + index3);
            setcode(poly4, 0x3C);
            setPrimLen(poly4, 12);
            poly4->tpage = quad->unkE;
            poly4->clut = quad->unkA;
            *(u16 *)&poly4->u0 = quad->unk8;
            *(u16 *)&poly4->u1 = quad->unkC;
            *(u16 *)&poly4->u2 = quad->unk10;
            *(u16 *)&poly4->u3 = quad->unk12;
            depth /= 4;
            depth = (depth >> 4) * sizeof(u32);
            AddPrim(GET_OFFSET(u32, D_801C5B24->unk4C, depth), poly4);
            poly4++;
        }
        quad++;
    }
    D_801C5B28->unk7C = (s32)poly4;
}

void func_80195368(void) {
}

#ifdef NON_MATCHING
void func_80195370(BattleEffectSlot *arg0, MATRIX *arg1, SVECTOR *arg2, s32 arg3) {
    func_80195370_view *work = (func_80195370_view *)D_801C5B20;
    struct EffectAttachment *attach = &arg0->unk060;
    EffectSkeleton *skeleton;
    EffectJoint *joint;
    SVECTOR *points;
    func_80195370_prim *prim;
    u32 *ot;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 width;
    s32 depth;
    s32 width2;
    s32 depth2;
    s32 centre;
    s32 cosine;
    s32 colour;
    s32 i;

    arg0->flags |= BATTLE_SLOT_FLAG_UNK20;
    func_800BC420(attach);
    func_800BD1B4(attach, arg1);
    skeleton = attach->mesh->skeleton;
    minX = skeleton->joints[0].mtx.t[0] - 500;
    maxX = skeleton->joints[0].mtx.t[0] + 500;
    minZ = skeleton->joints[0].mtx.t[2] - 500;
    maxZ = skeleton->joints[0].mtx.t[2] + 500;
    work->unkB0.sv.unk20.vx = 0;
    work->unkB0.sv.unk20.vy = 0;
    for (i = 1; i < skeleton->count; i++) {
        joint = &skeleton->joints[i];
        SetRotMatrix(&joint->mtx);
        SetTransMatrix(&joint->mtx);
        work->unkB0.sv.unk20.vz = joint->unk002;
        RotTransSV(&work->unkB0.sv.unk20, &work->unkB0.sv.unk28, &work->unkFC);
        if (work->unkB0.sv.unk28.vx < minX) {
            minX = work->unkB0.sv.unk28.vx;
        } else if (work->unkB0.sv.unk28.vx > maxX) {
            maxX = work->unkB0.sv.unk28.vx;
        }
        if (work->unkB0.sv.unk28.vz < minZ) {
            minZ = work->unkB0.sv.unk28.vz;
        } else if (work->unkB0.sv.unk28.vz > maxZ) {
            maxZ = work->unkB0.sv.unk28.vz;
        }
    }
    centre = (minX + maxX) / 2;
    width = maxX - centre;
    work->unkB0.sv.unk20.vx = arg2->vx + centre;
    centre = (minZ + maxZ) / 2;
    depth = maxZ - centre;
    work->unkB0.sv.unk20.vy = 0;
    work->unkB0.sv.unk20.vz = arg2->vz + centre;
    SetRotMatrix(&D_801C5CCC[0].mtx);
    SetTransMatrix(&D_801C5CCC[0].mtx);
    RotTransSV(&work->unkB0.sv.unk20, &work->unkB0.sv.unk28, &work->unkFC);
    // Without the casts gcc hands the macro the halves without their sign.
    gte_ldtr((s32)work->unkB0.sv.unk28.vx, (s32)work->unkB0.sv.unk28.vy, (s32)work->unkB0.sv.unk28.vz);
    cosine = rcos(0x200);
    width2 = (width * cosine) >> 12;
    depth2 = (depth * cosine) >> 12;
    points = work->unkB0.points;
    points[0].vx = 0;
    points[0].vy = 0;
    points[0].vz = depth;
    points[1].vx = width2;
    points[1].vy = 0;
    points[1].vz = depth2;
    points[2].vx = width;
    points[2].vy = 0;
    points[2].vz = 0;
    points[3].vx = width2;
    points[3].vy = 0;
    points[3].vz = -depth2;
    points[4].vx = 0;
    points[4].vy = 0;
    points[4].vz = -depth;
    points[5].vx = -width2;
    points[5].vy = 0;
    points[5].vz = -depth2;
    points[6].vx = -width;
    points[6].vy = 0;
    points[6].vz = 0;
    points[7].vx = -width2;
    points[7].vy = 0;
    points[7].vz = depth2;
    points[8].vx = 0;
    points[8].vy = 0;
    points[8].vz = 0;
    for (i = 0; i < FUNC_80195370_POINTS_COUNT; i++) {
        RotTransPers(&points[i], (s32 *)&points[i], &work->unkFC, &work->unkFC);
    }
    if (NormalClip(*(s32 *)&points[0], *(s32 *)&points[2], *(s32 *)&points[4]) > 0) {
        ot = D_800FA5E8->unk4064;
        colour = arg0->unk02C.word;
        prim = (func_80195370_prim *)D_801C5B28->unk7C;
        for (i = 0; i < 8; i++) {
            setlen(prim, 8);
            prim->unk8 = 0;
            prim->unk4 = FUNC_80195370_MODE;
            prim->unkC = colour;
            prim->unk14 = 0;
            prim->unk1C = 0;
            prim->unk10 = *(s32 *)&points[8];
            prim->unk18 = *(s32 *)&points[i];
            prim->unk20 = *(s32 *)&points[(i + 1) & 7];
            AddPrim(ot, prim);
            prim++;
        }
        D_801C5B28->unk7C = (s32)prim;
    }
    func_800BC420(attach);
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80195370);
#endif

void func_80195710(void) {
}

void func_80195718(void) {
    D_801C5B3C_Struct *entry = D_801C5B3C;
    BattleEffectSlot *slot;
    SVECTOR *sv;
    s32 value;

    sv = (SVECTOR *)entry->unkB8[0].ptr; // the match needs sv to hold this pointer too
    D_801C5B20->unkF0.vec.vx = sv->vx;
    slot = D_801C5B30->unk60[entry->unk18.bytes[3]];
    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    slot->pos.vx = entry->unk94.vx;
    slot->pos.vy = entry->unk94.vy;
    slot->pos.vz = entry->unk94.vz;
    sv = (SVECTOR *)D_801C5B30->unk120;
    sv += entry->unk18.bytes[3];
    value = sv->vx * D_801C5B20->unkF0.vec.vx / 256;
    slot->unk094 = value;
    value = sv->vy * D_801C5B20->unkF0.vec.vx / 256;
    slot->unk096 = value;
    value = sv->vz * entry->unk8C.vx / 256;
    slot->unk098 = value;
    sv = (SVECTOR *)D_801C5B30->unkD8;
    sv += entry->unk18.bytes[3];
    slot->unkC = 0;
    value = sv->vy;
    slot->facing = value + (entry->unk8C.vy << 4);
    value = sv->vz;
    slot->unk10 = value + (entry->unk8C.vz << 4);
}

#ifdef NON_MATCHING
void func_8019584C(void) {
    BattleEffectSlot *slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
    struct EffectAttachment *attach;
    func_8019584C_view *view;
    SVECTOR *angles;
    SVECTOR *offset;
    SVECTOR *sv;
    s32 scale;
    s32 x;
    s32 y;
    s32 z;

    scale = D_801C5B3C->unkB8[3].word;
    if (scale == 0) {
        D_801C5B3C->unkB8[3].word = -1;
        slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
        D_801C5B20->unkC0.sv.vx = slot->mtx.t[0] - slot->pos.vx;
        D_801C5B20->unkC0.sv.vy = slot->mtx.t[1] - slot->pos.vy;
        D_801C5B20->unkC0.sv.vz = slot->mtx.t[2] - slot->pos.vz;
        angles = (SVECTOR *)D_801C5B30->unkD8;
        angles += D_801C5B3C->unk18.bytes[3];
        D_801C5B20->unkD0.sv.vx = ~angles->vx + 1;
        D_801C5B20->unkD0.sv.vy = ~angles->vy + 1;
        D_801C5B20->unkD0.sv.vz = ~angles->vz + 1;
        RotMatrixYXZ(&D_801C5B20->unkD0.sv, &((func_8019584C_view *)D_801C5B20)->unk60);
        SetRotMatrix(&((func_8019584C_view *)D_801C5B20)->unk60);
        SetTransMatrix(&D_801C5C4C.mtx);
        offset = (SVECTOR *)&D_801C5B3C->unkB8[1];
        RotTransSV(&D_801C5B20->unkC0.sv, offset, &D_801C5B20->unkF0.fields.unkC.word);
    }
    angles = (SVECTOR *)D_801C5B30->unkD8;
    angles += D_801C5B3C->unk18.bytes[3];
    offset = (SVECTOR *)&D_801C5B3C->unkB8[1];
    RotMatrixYXZ(angles, &((func_8019584C_view *)D_801C5B20)->unk60);
    D_801C5B20->unkF0.vec.vx = D_801C5B20->unkF0.vec.vy = D_801C5B20->unkF0.vec.vz = D_801C5B3C->unk8C.vz;
    ScaleMatrix(&((func_8019584C_view *)D_801C5B20)->unk60, &D_801C5B20->unkF0.vec);
    ApplyMatrix(&((func_8019584C_view *)D_801C5B20)->unk60, offset,
                (VECTOR *)((func_8019584C_view *)D_801C5B20)->unk60.t);
    attach = &slot->unk060;
    func_800BC420(attach);
    func_80192258(attach, 241, 4096, &((func_8019584C_view *)D_801C5B20)->unk60);
    x = D_801C5B20->unkF0.vec.vx;
    y = D_801C5B20->unkF0.vec.vy;
    z = D_801C5B20->unkF0.vec.vz;
    slot->unkC = D_801C5B20->unkD0.sv.vx = angles->vx + D_801C5B3C->unk8C.vx;
    slot->facing = D_801C5B20->unkD0.sv.vy = angles->vy + D_801C5B3C->unk8C.vy;
    slot->unk10 = D_801C5B20->unkD0.sv.vz = angles->vz;
    RotMatrixYXZ(&D_801C5B20->unkD0.sv, &((func_8019584C_view *)D_801C5B20)->unk60);
    D_801C5B20->unkF0.vec.vx = D_801C5B20->unkF0.vec.vy = D_801C5B20->unkF0.vec.vz = D_801C5B3C->unk8C.vz;
    ScaleMatrix(&((func_8019584C_view *)D_801C5B20)->unk60, &D_801C5B20->unkF0.vec);
    ApplyMatrix(&((func_8019584C_view *)D_801C5B20)->unk60, offset,
                (VECTOR *)((func_8019584C_view *)D_801C5B20)->unk60.t);
    func_80192258(attach, 241, 4096, &((func_8019584C_view *)D_801C5B20)->unk60);
    x -= D_801C5B20->unkF0.vec.vx;
    y -= D_801C5B20->unkF0.vec.vy;
    z -= D_801C5B20->unkF0.vec.vz;
    view = (func_8019584C_view *)D_801C5B20;
    sv = (SVECTOR *)D_801C5B30->unk120;
    angles = &view->unk50; // the match needs this local reused for the position
    slot->pos.vx = angles->vx = D_801C5B3C->unk94.vx + x;
    slot->pos.vy = angles->vy = D_801C5B3C->unk94.vy + y;
    slot->pos.vz = angles->vz = D_801C5B3C->unk94.vz + z;
    sv += D_801C5B3C->unk18.bytes[3];
    scale = D_801C5B3C->unk8C.vz;
    slot->unk094 = sv->vx * scale / 4096;
    slot->unk096 = sv->vy * scale / 4096;
    slot->unk098 = sv->vz * scale / 4096;
    if (D_801C5B3C->unk4A & D_801C5B3C_STRUCT_UNK4A_FLAG_1) {
        func_80195370(slot, &view->unk60, angles, 4096);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019584C);
#endif

void func_80195BF4(void) {
}

void func_80195BFC(void) {
}

#ifdef NON_MATCHING
static void func_80195C04(s32 arg0, u32 *arg1) {
    if (arg0 < FUNC_80195C04_COUNT) {
        addPrim(&D_801C5B24->unk4C[arg0], arg1);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80195C04);
#endif

void func_80195C68(void) {
}

#ifdef NON_MATCHING
void func_80195C70(void) {
    u8 *rows;
    func_80195C70_unkB8 *args;
    func_80195C70_unkBC *block;
    func_80195C70_scratch *scratch;
    func_80195C70_src src;
    func_80195C70_dst dst;
    POLY_F4 *border;
    POLY_FT3 *poly;
    s16 offset;
    s32 value;
    s32 row;
    s32 x;
    s32 i;
    s32 j;

    if (D_801C5B3C->unkB8[1].unk8Ptr == NULL) {
        block = func_80191664(sizeof(func_80195C70_unkBC));
        src.halves = block->unk8;
        args = D_801C5B3C->unkB8[0].unk6Ptr;
        D_801C5B3C->unkB8[1].unk8Ptr = block;
        value = args->unk4;
        for (j = 0; j < (s32)(sizeof(block->unk8) / sizeof(s16)); j++) {
            src.halves[j] = func_801916D4(value);
        }
        block->unk0 = func_801916D4(60000);
        block->unk2 = func_801916D4(60000);
        block->unk4 = func_801916D4(60000);
    }
    args = D_801C5B3C->unkB8[0].unk6Ptr;
    block = D_801C5B3C->unkB8[1].unk8Ptr;
    value = D_801C5B3C->unk94.vz;
    dst.halves = D_801C5B28->unk74.unk200Ptr->unk0;
    src.halves = block->unk8;
    for (j = 0; j < (s32)(sizeof(block->unk8) / sizeof(s16)); j++) {
        row = src.halves[j];
        dst.halves[j] = row * value;
    }
    src.bytes = &D_801C5B28->unk74.unk200Ptr->unk200[FUNC_80195C70_HALF_COUNT];
    dst.rows = &D_801C5B28->unk74.unk200Ptr->unk300[FUNC_80195C70_HALF_COUNT];
    value = D_801C5B3C->unk94.vy;
    if (value > 0) {
        for (row = -FUNC_80195C70_HALF_COUNT; row < FUNC_80195C70_HALF_COUNT; row++) {
            x = (row * value) >> 8;
            src.bytes[row] = 0;
            dst.rows[row] = x + FUNC_80195C70_HALF_COUNT;
        }
    }
    value = (D_801C5B3C->unk94.vy * 27) >> 6;
    row = FUNC_80195C70_HALF_COUNT - value;
    src.bytes = D_801C5B28->unk74.unk200Ptr->unk200;
    dst.bytes = &D_801C5B28->unk74.unk200Ptr->unk200[FUNC_80195C70_COUNT - 1];
    for (; row > 0; row--) {
        *dst.bytes = -128;
        *src.bytes = -128;
        src.bytes++;
        dst.bytes--;
    }
    if (D_801C5B3C->unk94.vy < 0) {
        src.bytes = D_801C5B28->unk74.unk200Ptr->unk200;
        dst.rows = D_801C5B28->unk74.unk200Ptr->unk300;
        for (row = 0; row < FUNC_80195C70_COUNT; row++) {
            src.bytes[row] = -128;
            dst.rows[row] = FUNC_80195C70_HALF_COUNT;
        }
        src.bytes[FUNC_80195C70_HALF_COUNT] = 0;
    }
    scratch = (func_80195C70_scratch *)D_801C5B20;
    value = block->unk0 += args->unk6;
    scratch->unk80 = value >> 8;
    value = block->unk2 += args->unk8;
    scratch->unk84 = value >> 8;
    value = block->unk4 += args->unkA;
    scratch->unk88 = value >> 8;
    value = (args->unk0 & FUNC_80195C70_MASK_FC0) >> 6;
    x = D_801C5B3C->unk8C.pad & (D_801C5B3C_STRUCT_UNK92_FLAG_20 | D_801C5B3C_STRUCT_UNK92_FLAG_40);
    D_801C5B20->unk64.word = value | ((args->unk2 & FUNC_80195C70_FLAG_100) >> 4) | x |
                               FUNC_80195C70_FLAG_100;
    D_801C5B20->unk6C = D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000;
    D_801C5B20->unk70 = func_801920A0(D_801C5B20->unk6C | 0x24804040, D_801C5B3C->unk8C.vy);
    D_801C5B20->unk74 = func_801920A0(D_801C5B20->unk6C | 0x24404060, D_801C5B3C->unk8C.vy);
    j = D_801C5B3C->unk94.vx;
    if (j < 160) {
        border = (POLY_F4 *)D_801C5B28->unk7C;
        value = 160 - j;
        if (value < 0) {
            value = 160;
        }
        setlen(border, 5);
        *(s32 *)&border->r0 = FUNC_80195C70_CODE_F4;
        *(s32 *)&border->x0 = 0;
        *(s32 *)&border->x1 = value;
        *(s32 *)&border->x2 = 208 << 16;
        *(s32 *)&border->x3 = value + (208 << 16);
        AddPrim(D_801C5B24->unk4C, border);
        border++;
        setlen(border, 5);
        *(s32 *)&border->r0 = FUNC_80195C70_CODE_F4;
        *(s32 *)&border->x0 = 320;
        *(s32 *)&border->x1 = 320 - value;
        *(s32 *)&border->x2 = (208 << 16) | 320;
        *(s32 *)&border->x3 = ((208 << 16) | 320) - value;
        AddPrim(D_801C5B24->unk4C, border);
        border++;
        D_801C5B28->unk7C = (s32)border;
    }
    j = (D_801C5B3C->unk8C.vx - 320) / 2;
    j = -j;
    D_801C5B20->unk60.word = D_801C5B3C->unk8C.vx;
    src.halves = D_801C5B28->unk74.unk200Ptr->unk0;
    dst.bytes = D_801C5B28->unk74.unk200Ptr->unk200;
    rows = D_801C5B28->unk74.unk200Ptr->unk300;
    poly = (POLY_FT3 *)D_801C5B28->unk7C;
    for (i = 0; i < FUNC_80195C70_COUNT; i++) {
        row = rows[i];
        value = dst.bytes[row];
        if (value == 0) {
            dst.bytes[row] |= FUNC_80195C70_UNK200_FLAG_1;
            poly->y0 = poly->y1 = row;
            poly->y2 = row + 1;
            setlen(poly, 7);
            *(s32 *)&poly->r0 = D_801C5B20->unk70;
            poly->tpage = D_801C5B20->unk64.word;
            offset = *src.halves;
            value = j + (offset >> 8);
            poly->x0 = value;
            poly->x1 = poly->x2 = D_801C5B20->unk60.word + value;
            poly->u0 = 0;
            poly->u1 = poly->u2 = 255;
            poly->v0 = poly->v1 = i;
            poly->v2 = i + 1;
            AddPrim(D_801C5B24->unk4C, poly);
            poly++;
            setlen(poly, 7);
            *(s32 *)&poly->r0 = D_801C5B20->unk74;
            poly->tpage = D_801C5B20->unk64.word;
            offset = *src.halves;
            value = j + (offset >> 9);
            poly->x0 = value;
            poly->x1 = poly->x2 = D_801C5B20->unk60.word + value;
            poly->y0 = poly->y1 = row;
            poly->y2 = row + 1;
            poly->u0 = 0;
            poly->u1 = poly->u2 = 255;
            poly->v0 = poly->v1 = i;
            poly->v2 = i + 1;
            AddPrim(D_801C5B24->unk4C, poly);
            poly++;
        }
        src.halves++;
    }
    D_801C5B28->unk7C = (s32)poly;
    if (args->unk6 != 0) {
        func_80196308(scratch->unk80, 1, j, D_801C5B20->unk6C | 0x2C70B0B0);
    }
    if (args->unk8 != 0) {
        func_80196308(scratch->unk84, 1, j, D_801C5B20->unk6C | 0x2E70C070);
    }
    if (args->unkA != 0) {
        func_80196308(scratch->unk88, 1, j, D_801C5B20->unk6C | 0x2EF0F0F0);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80195C70);
#endif

#ifdef NON_MATCHING
void func_80196308(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    POLY_FT4 *poly;
    s32 left;
    s32 right;

    if (D_801C5B28->unk74.unk200Ptr->unk200[arg0] >= 0) {
        poly = (POLY_FT4 *)D_801C5B28->unk7C;
        setlen(poly, 9);
        *(s32 *)&poly->r0 = arg3;
        left = arg2 - 16;
        poly->x0 = poly->x2 = left;
        poly->tpage = D_801C5B20->unk64.word;
        right = D_801C5B20->unk60.word + left;
        poly->u0 = poly->u2 = 0;
        poly->u1 = poly->u3 = 255;
        poly->v0 = poly->v1 = arg0;
        poly->v2 = poly->v3 = arg0 + arg1;
        poly->y0 = poly->y1 = arg0;
        poly->y2 = poly->y3 = arg0 + arg1;
        poly->x1 = poly->x3 = right;
        AddPrim(D_801C5B24->unk4C, poly);
        D_801C5B28->unk7C = (s32)(poly + 1);
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80196308);
#endif

#ifdef NON_MATCHING
void func_801963EC(void) {
    func_801963EC_scratch *scratch;
    s32 *colors;
    s32 *shade;
    func_801963EC_unkBC *block;
    func_801963EC_unkB8 *data;
    s32 *file;
    s32 i;
    s32 j;
    func_801963EC_ptr dst;
    func_801963EC_ptr src;
    func_801963EC_prim *prim;
    s32 temp;
    s32 step;
    s32 value;
    s32 mask;
    s32 color;
    s32 half;
    s32 flag;

    scratch = (func_801963EC_scratch *)D_801C5B20;
    if (D_801C5B3C->unkB8[1].ptr == NULL) {
        data = (func_801963EC_unkB8 *)D_801C5B3C->unkB8[0].ptr;
        D_801C5B3C->unkB8[1].word = (s32)(block = func_80191664(sizeof(func_801963EC_unkBC)));
        block->unk0 = GET_OFFSET(s32, data, data->unk0);
        block->unk4 = 1;
        file = func_8019175C(data->unk4);
        dst.sv = GET_OFFSET(SVECTOR, file, file[5]);
        for (i = 0; i < FUNC_801963EC_COLUMNS; i++) {
            temp = data->unkA[i] * sizeof(SVECTOR);
            src.sv = GET_OFFSET(SVECTOR, dst.sv, temp);
            block->unk8[i] = src.sv->vx;
            block->unk2A[i] = src.sv->vz;
        }
        temp = data->unkA[0] * sizeof(SVECTOR);
        src.sv = GET_OFFSET(SVECTOR, dst.sv, temp);
        block->unk8[FUNC_801963EC_COLUMNS] = src.sv->vx;
        block->unk2A[FUNC_801963EC_COLUMNS] = src.sv->vz;
    }
    data = scratch->unk80 = (func_801963EC_unkB8 *)D_801C5B3C->unkB8[0].ptr;
    block = scratch->unk84 = (func_801963EC_unkBC *)D_801C5B3C->unkB8[1].ptr;
    scratch->unk70 = D_801C5B3C->unk8C.vy;
    scratch->unk74 = D_801C5B3C->unk94.vy & 0x7FFF;
    dst.bytes = scratch->unk60 = scratch->unk64 = (s8 *)D_801C5B28->unk74.ptr;
    step = scratch->unk74 / scratch->unk70;
    value = D_801C5B3C->unk94.vx;
    mask = data->unk8 - 1;
    for (j = 0; j <= data->unk6; j++) {
        for (i = 0; i < FUNC_801963EC_COLUMNS + 1; i++) {
            temp = j + i;
            if (value < temp) {
                *dst.bytes = -128;
            } else {
                *dst.bytes = (temp + value - step) & mask;
            }
            dst.bytes++;
        }
    }
    value = scratch->unk74 % scratch->unk70;
    half = scratch->unk70;
    dst.point = (func_801963EC_point *)((intrptr_t)(dst.bytes + 4) & ~3);
    scratch->unk68 = dst.point;
    half = half * data->unk6 / 2;
    step = value << 12;
    half = value - half;
    scratch->unkD0.vy = half;
    step /= scratch->unk70;
    if (data->unk2 == 0) {
        temp = D_801C5B3C->unk8C.vx << 12;
        scratch->unkE0.words[6] = temp;
        half = D_801C5B3C->unk8C.vz << 12;
        half -= temp;
        value = half / data->unk6;
        temp = value * step >> 12;
        scratch->unkE0.words[6] += temp;
        step = 0;
    }
    if (data->unk2 == 1) {
        scratch->unkE0.words[6] = D_801C5B3C->unk8C.vx << 12;
        value = D_801C5B3C->unk8C.vz << 4;
        step = D_801C5B3C->unk94.vz << 4;
    }
    src.words = func_80191414(D_801C5B3C->unk9C)->words;
    gte_SetRotMatrix(src.words);
    gte_SetTransMatrix(src.words);
    gte_ldv0(&D_801C5C4C.sv[0]);
    gte_rt();
    gte_mvlvtr();
    scratch->unkC0.vy = 0x1000;
    for (j = 0; j <= data->unk6; j++) {
        scratch->unkE0.words[0] = src.words[0];
        scratch->unkE0.words[1] = src.words[1];
        scratch->unkE0.words[2] = src.words[2];
        scratch->unkE0.words[3] = src.words[3];
        scratch->unkE0.words[4] = src.words[4];
        scratch->unkC0.vx = scratch->unkC0.vz = scratch->unkE0.words[6] >> 8;
        ScaleMatrix(&scratch->unkE0.mtx, &scratch->unkC0);
        SetRotMatrix(&scratch->unkE0.mtx);
        for (i = 0; i < FUNC_801963EC_COLUMNS + 1; i++) {
            scratch->unkD0.vx = block->unk8[i];
            scratch->unkD0.vz = block->unk2A[i];
            dst.point->unk4 = RotTransPers(&scratch->unkD0, &dst.point->unk0, &scratch->unkE0.words[7],
                                           &scratch->unkE0.words[7]);
            dst.point++;
        }
        value += step;
        scratch->unkE0.words[6] += value;
        scratch->unkD0.vy += scratch->unk70;
    }
    temp = scratch->unk74 % scratch->unk70;
    half = 0x10000;
    half /= scratch->unk70;
    half = temp * half;
    half >>= 10;
    scratch->unk6C = dst.words;
    value = data->unk6 << 6;
    value -= half;
    for (i = data->unk6; i >= 0; i--) {
        if (value < 0) {
            value = 0;
        }
        *dst.words++ = value;
        value -= 64;
    }
    prim = (func_801963EC_prim *)D_801C5B28->unk7C;
    dst.point = scratch->unk68;
    scratch->unkE0.words[4] = data->unk8 - 1;
    src.bytes = scratch->unk64;
    colors = block->unk0;
    for (j = 0; j < data->unk6; j++) {
        shade = &scratch->unk6C[j];
        value = *shade;
        flag = value < 256;
        for (i = 0; i < FUNC_801963EC_COLUMNS; i++) {
            temp = *src.bytes;
            if (temp >= 0) {
                color = colors[temp];
                if (flag) {
                    color = func_801920A0(color, value);
                }
                *(s32 *)&prim->r0 = color | FUNC_801963EC_CODE;
                color = (temp + 1) & scratch->unkE0.words[4];
                color = colors[color];
                if (flag) {
                    color = func_801920A0(color, value);
                }
                *(s32 *)&prim->r1 = color;
                prim->unk4 = _get_mode(0, 1, 0x20);
                setlen(prim, 6);
                prim->unk8 = 0;
                *(s32 *)&prim->x0 = dst.point[0].unk0;
                *(s32 *)&prim->x1 = dst.point[1].unk0;
                temp = dst.point[0].unk4;
                color = (temp + dst.point[1].unk4) >> 3;
                AddPrim(&D_801C5B24->unk4C[color], prim);
                prim++;
            }
            dst.point++;
            src.bytes++;
        }
        dst.point++;
        src.bytes++;
    }
    dst.point = scratch->unk68;
    // The original stores the size of a row here and reads it back in the loop.
    scratch->unkE0.words[5] = (FUNC_801963EC_COLUMNS + 1) * sizeof(func_801963EC_point);
    src.bytes = scratch->unk64;
    colors = block->unk0;
    for (j = 0; j < data->unk6; j++) {
        shade = &scratch->unk6C[j];
        for (i = 0; i < FUNC_801963EC_COLUMNS; i++) {
            temp = *src.bytes;
            if (temp >= 0) {
                value = shade[0];
                color = colors[temp];
                if (value < 256) {
                    color = func_801920A0(color, value);
                }
                *(s32 *)&prim->r0 = color | FUNC_801963EC_CODE;
                value = shade[1];
                color = (temp + 1) & scratch->unkE0.words[4];
                color = colors[color];
                if (value < 256) {
                    color = func_801920A0(color, value);
                }
                *(s32 *)&prim->r1 = color;
                prim->unk4 = _get_mode(0, 1, 0x20);
                setlen(prim, 6);
                prim->unk8 = 0;
                *(s32 *)&prim->x0 = dst.point[0].unk0;
                *(s32 *)&prim->x1 = dst.point[FUNC_801963EC_COLUMNS + 1].unk0;
                temp = dst.point[0].unk4;
                color = (temp + dst.point[1].unk4) >> 3;
                AddPrim(&D_801C5B24->unk4C[color], prim);
                prim++;
            }
            dst.point++;
            src.bytes++;
        }
        dst.point++;
        src.bytes++;
    }
    D_801C5B28->unk7C = (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801963EC);
#endif

void func_80196D64(void) {
    func_80196D64_file *file;
    func_80196D64_block *block;
    s32 *word;
    s32 i;

    if (D_801C5B3C->unkB8[1].blockPtr == NULL) {
        file = D_801C5B3C->unkB8[0].filePtr;
        block = func_80191664(sizeof(func_80196D64_block));
        D_801C5B3C->unkB8[1].blockPtr = block;
        block->unk0 = GET_OFFSET(u8, file, file->unk0);
        word = func_80191664(FUNC_80196D64_COUNT * sizeof(s32));
        block->unk4 = word;
        for (i = 0; i < FUNC_80196D64_COUNT; i++) {
            *word++ = -1;
        }
    }
    file = D_801C5B3C->unkB8[0].filePtr;
    block = D_801C5B3C->unkB8[1].blockPtr;
    D_801C5B20->unk60.word = D_801C5B3C->unkCC | FUNC_80196D64_CODE_F2;
    D_801C5B20->unk64.word = D_801C5B3C->unkCC | FUNC_80196D64_CODE_G2;
    D_801C5B20->unk68 = file->unk4;
    D_801C5B20->unk6C = file->unk6;
    if (D_801C5B3C->unk4A == 0) {
        func_80196E80(block, file);
    }
    if (D_801C5B3C->unk4A & D_801C5B3C_STRUCT_UNK4A_MASK_3) {
        func_801974C4(block, file);
    }
}

#ifdef NON_MATCHING
void func_80196E80(func_80196D64_block *arg0, func_80196D64_file *arg1) {
    func_80196D64_file *file = arg1;
    s8 *levels = (s8 *)arg0->unk4;
    s8 *centre;
    func_800BB368_out *point;
    SVECTOR *vertex;
    LINE_F2 *line;
    LINE_G2 *shaded;
    s32 limit;
    s32 level;
    s32 step;
    s32 coord;
    s32 depth;
    s32 near;
    s32 far;
    s32 i;
    s32 j;

    centre = levels + 16;
    limit = D_801C5B3C->unk94.vz;
    if (limit > 16) {
        limit = 16;
    }
    for (i = 1; i <= limit; i++) {
        if (centre[i] == -1) {
            centre[i] = 0;
        }
        if (centre[-i] == -1) {
            centre[-i] = 0;
        }
    }
    if (limit > 0 && centre[0] == -1) {
        centre[0] = 0;
    }
    centre = levels + 96;
    limit = D_801C5B3C->unk94.vx;
    if (limit > 32) {
        limit = 32;
    }
    for (i = 1; i <= limit; i++) {
        if (centre[i] == -1) {
            centre[i] = 0;
        }
        if (centre[-i] == -1) {
            centre[-i] = 0;
        }
    }
    if (limit > 0 && centre[0] == -1) {
        centre[0] = 0;
    }
    for (i = 0; i < FUNC_80196E80_LEVELS_COUNT; i++) {
        level = levels[i];
        if (level >= 0) {
            level++;
        }
        if (level >= 16) {
            level = 16;
        }
        levels[i] = level;
        level = levels[FUNC_80196E80_COLUMNS_OFFSET + i];
        if (level >= 0) {
            level++;
        }
        if (level >= 16) {
            level = 16;
        }
        levels[FUNC_80196E80_COLUMNS_OFFSET + i] = level;
    }
    func_80192EB4(&D_801C5C4C.sv[0], 0x1000);
    point = D_801C5B28->unk74.structPtr;
    vertex = &D_801C5B20->unkC0.sv;
    D_801C5B20->unkF0.fields.unk0.word = -file->unk4 * 32;
    D_801C5B20->unkC0.sv.vy = 0;
    D_801C5B20->unkC0.sv.vz = -file->unk6 * 16;
    step = file->unk4 * 4;
    for (i = 0; i < 33; i++) {
        D_801C5B20->unkC0.sv.vx = (i - 15) * file->unk6;
        coord = -file->unk4 * 32;
        for (j = 0; j < 13; j++) {
            vertex->vz = coord;
            gte_func_801A459C(vertex);
            gte_rtps();
            gte_stsxy(&point->unk0);
            gte_stsz(&depth);
            *(s16 *)&point->unk4 = depth;
            coord += step;
            point++;
        }
    }
    line = (LINE_F2 *)D_801C5B28->unk7C;
    point = D_801C5B28->unk74.structPtr;
    for (i = 0; i < 32; i++) {
        level = levels[i];
        if (level == -1) {
            point += 13;
            continue;
        }
        D_801C5B20->unkF0.fields.unk4 = func_801920A0(D_801C5B20->unk60.word, level * D_801A8DBC[i]);
        for (j = 0; j < 12; j++) {
            setlen(line, 3);
            *(s32 *)&line->r0 = D_801C5B20->unkF0.fields.unk4;
            *(s32 *)&line->x0 = point[0].unk0;
            *(s32 *)&line->x1 = point[1].unk0;
            AddPrim(&D_801C5B24->unk4C[(*(u16 *)&point[0].unk4 + *(u16 *)&point[1].unk4) >> 5], line);
            line++;
            point++;
        }
        point++;
    }
    point = D_801C5B28->unk74.structPtr;
    vertex = &D_801C5B20->unkC0.sv;
    D_801C5B20->unkF0.fields.unk0.word = -file->unk4 * 32;
    D_801C5B20->unkC0.sv.vy = 0;
    D_801C5B20->unkC0.sv.vz = -file->unk6 * 16;
    step = file->unk6 * 4;
    for (i = 0; i < 49; i++) {
        D_801C5B20->unkC0.sv.vz = (i - 31) * file->unk4;
        coord = -file->unk6 * 16;
        for (j = 0; j < 9; j++) {
            vertex->vx = coord;
            gte_func_801A459C(vertex);
            gte_rtps();
            gte_stsxy(&point->unk0);
            gte_stsz(&depth);
            *(s16 *)&point->unk4 = depth;
            coord += step;
            point++;
        }
    }
    point = D_801C5B28->unk74.structPtr;
    D_801C5B28->unk7C = (s32)line;
    for (i = 0; i < FUNC_80196E80_LEVELS_COUNT; i++) {
        level = levels[FUNC_80196E80_COLUMNS_OFFSET + i];
        if (level == -1) {
            point += 9;
            continue;
        }
        D_801C5B20->unkF0.fields.unk4 = func_801920A0(D_801C5B20->unk60.word, level * 16);
        for (j = 0; j < 8; j++) {
            near = D_801A8DBC[j * 4];
            far = D_801A8DBC[j * 4 + 3];
            if (near == far) {
                setlen(line, 3);
                *(s32 *)&line->x0 = point[0].unk0;
                *(s32 *)&line->x1 = point[1].unk0;
                *(s32 *)&line->r0 = D_801C5B20->unkF0.fields.unk4;
                depth = (*(u16 *)&point[0].unk4 + *(u16 *)&point[1].unk4) >> 5;
                AddPrim(&D_801C5B24->unk4C[depth], line);
                line++;
            } else {
                shaded = (LINE_G2 *)line;
                setlen(shaded, 4);
                *(s32 *)&shaded->x0 = point[0].unk0;
                *(s32 *)&shaded->x1 = point[1].unk0;
                *(s32 *)&shaded->r0 = func_801920A0(D_801C5B20->unk64.word, level * near);
                *(s32 *)&shaded->r1 = func_801920A0(D_801C5B20->unk64.word, level * far);
                depth = (*(u16 *)&point[0].unk4 + *(u16 *)&point[1].unk4) >> 5;
                AddPrim(&D_801C5B24->unk4C[depth], shaded);
                line = (LINE_F2 *)(shaded + 1);
            }
            point++;
        }
        point++;
    }
    D_801C5B28->unk7C = (s32)line;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80196E80);
#endif

#ifdef NON_MATCHING
void func_801974C4(func_80196D64_block *arg0, func_80196D64_file *arg1) {
    SVECTOR *sv;
    func_801974C4_point *point;
    func_801974C4_prim prim;
    s32 i;
    s32 j;
    s32 value;
    s32 step;
    s32 x;
    s32 offset;
    s32 depth;
    func_801974C4_view *view;

    view = (func_801974C4_view *)D_801C5B20;
    sv = D_801C5B28->unk74.svPtr;
    *(s32 *)&sv->vx = 0;
    sv->vz = 0;
    view->unkB0.words[0] = 0;
    view->unkB0.sv.vz = -(D_801C5B3C->unk94.vy % arg1->unk4);
    view->unkC0.words[0] = 0;
    view->unkC0.sv.vz = -arg1->unk4;
    view->unkD0.words[0] = 0;
    view->unkD0.sv.vz = 0;
    sv += 2;
    SetTransMatrix(&D_801C5C4C.mtx);
    for (i = 0; i < 33; i++) {
        view->unkD0.sv.vx += D_801C5B3C->unk8C.vy;
        RotMatrix(&view->unkD0.sv, &view->unkE0.mtx);
        SetRotMatrix(&view->unkE0.mtx);
        RotTransSV(&view->unkC0.sv, sv, &view->unkE0.words.unk1C);
        RotTransSV(&view->unkB0.sv, sv - 1, &view->unkE0.words.unk1C);
        gte_ldtr((s32)sv->vx, (s32)sv->vy, (s32)sv->vz);
        sv += 2;
    }
    view->unk94 = sv[-4].vy;
    view->unk90 = (func_801974C4_point *)sv;
    func_80192EB4(&D_801C5C4C.sv[0], ONE);
    point = view->unk90;
    view->unkC0.sv.vx = -arg1->unk6 * 16;
    step = arg1->unk6;
    for (j = 0; j < 33; j++) {
        sv = D_801C5B28->unk74.svPtr;
        view->unkC0.sv.vx += step;
        for (i = 0; i < 33; i++) {
            sv->vx = view->unkC0.sv.vx;
            gte_func_801A459C(sv);
            gte_rtps();
            gte_stsxy(&point->unk0);
            gte_stsz(&depth);
            point->unk4 = depth;
            sv += 2;
            point++;
        }
    }
    prim.bytes = (u8 *)D_801C5B28->unk7C;
    point = view->unk90;
    for (j = 0; j < 32; j++) {
        view->unkE0.words.unk14 = func_801920A0(view->unk60, D_801A8DBC[j] * 16);
        for (i = 0; i < 32; i++) {
            setlen(prim.f2, 3);
            *(s32 *)&prim.f2->r0 = view->unkE0.words.unk14;
            *(s32 *)&prim.f2->x0 = point[0].unk0;
            *(s32 *)&prim.f2->x1 = point[1].unk0;
            AddPrim(&D_801C5B24->unk4C[(point[0].unk4 + point[1].unk4) >> 5], prim.f2);
            prim.f2++;
            point++;
        }
        point++;
    }
    D_801C5B28->unk7C = (s32)prim.bytes;
    func_80192EB4(&D_801C5C4C.sv[0], ONE);
    sv = D_801C5B28->unk74.svPtr + 1;
    point = view->unk90;
    step = arg1->unk6 * 4;
    for (i = 0; i < 33; i++) {
        value = -arg1->unk6 * 16;
        for (j = 0; j < 9; j++) {
            sv->vx = value;
            gte_func_801A459C(sv);
            gte_rtps();
            gte_stsxy(&point->unk0);
            gte_stsz(&depth);
            point->unk4 = depth;
            point++;
            value += step;
        }
        sv += 2;
    }
    prim.bytes = (u8 *)D_801C5B28->unk7C;
    point = view->unk90;
    for (j = 0; j < 32; j++) {
        for (i = 0; i < 8; i++) {
            step = D_801A8DBC[i * 4];
            value = D_801A8DBC[i * 4 + 3];
            if (step == value) {
                setlen(prim.f2, 3);
                *(s32 *)&prim.f2->r0 = view->unk60;
                *(s32 *)&prim.f2->x0 = point[0].unk0;
                *(s32 *)&prim.f2->x1 = point[1].unk0;
                value = sizeof(LINE_F2);
            } else {
                setlen(prim.g2, 4);
                *(s32 *)&prim.g2->x0 = point[0].unk0;
                *(s32 *)&prim.g2->x1 = point[1].unk0;
                *(s32 *)&prim.g2->r0 = func_801920A0(view->unk64, step * 16);
                *(s32 *)&prim.g2->r1 = func_801920A0(view->unk64, value * 16);
                value = sizeof(LINE_G2);
            }
            AddPrim(&D_801C5B24->unk4C[(point[0].unk4 + point[1].unk4) >> 5], prim.bytes);
            prim.bytes += value;
            point++;
        }
        point++;
    }
    D_801C5B28->unk7C = (s32)prim.bytes;
    if (D_801C5B3C->unk4A & D_801C5B3C_STRUCT_UNK4A_FLAG_1) {
        func_80192EB4(&D_801C5C4C.sv[0], ONE);
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        view->unkC0.sv.vy = 0;
        sv = &view->unkC0.sv;
        step = arg1->unk4 * 4;
        for (j = 0; j < 33; j++) {
            x = arg1->unk6 * -15;
            x += j * arg1->unk6;
            view->unkC0.sv.vx = x;
            value = 0;
            for (i = 0; i < 5; i++) {
                view->unkC0.sv.vz = value;
                gte_func_801A459C(sv);
                gte_rtps();
                gte_stsxy(&point->unk0);
                gte_stsz(&depth);
                point->unk4 = depth;
                point++;
                value += step;
            }
        }
        prim.bytes = (u8 *)D_801C5B28->unk7C;
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        for (j = 0; j < 32; j++) {
            view->unkE0.words.unk14 = func_801920A0(view->unk60, D_801A8DBC[j] * 16);
            for (i = 0; i < 4; i++) {
                setlen(prim.f2, 3);
                *(s32 *)&prim.f2->r0 = view->unkE0.words.unk14;
                *(s32 *)&prim.f2->x0 = point[0].unk0;
                *(s32 *)&prim.f2->x1 = point[1].unk0;
                AddPrim(&D_801C5B24->unk4C[(point[0].unk4 + point[1].unk4) >> 5], prim.f2);
                prim.f2++;
                point++;
            }
            point++;
        }
        D_801C5B28->unk7C = (s32)prim.bytes;
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        view->unkC0.sv.vy = 0;
        offset = D_801C5B3C->unk94.vy % arg1->unk4;
        view->unkC0.sv.vz = arg1->unk4 - offset;
        sv = &view->unkC0.sv;
        step = arg1->unk6 * 4;
        for (i = 0; i < 17; i++) {
            value = -arg1->unk6 * 16;
            for (j = 0; j < 9; j++) {
                view->unkC0.sv.vx = value;
                gte_func_801A459C(sv);
                gte_rtps();
                gte_stsxy(&point->unk0);
                gte_stsz(&depth);
                point->unk4 = depth;
                point++;
                value += step;
            }
            view->unkC0.sv.vz += arg1->unk4;
        }
        prim.bytes = (u8 *)D_801C5B28->unk7C;
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 8; j++) {
                step = D_801A8DBC[j * 4];
                value = D_801A8DBC[j * 4 + 3];
                if (step == value) {
                    setlen(prim.f2, 3);
                    *(s32 *)&prim.f2->r0 = view->unk60;
                    *(s32 *)&prim.f2->x0 = point[0].unk0;
                    *(s32 *)&prim.f2->x1 = point[1].unk0;
                    value = sizeof(LINE_F2);
                } else {
                    setlen(prim.g2, 4);
                    *(s32 *)&prim.g2->x0 = point[0].unk0;
                    *(s32 *)&prim.g2->x1 = point[1].unk0;
                    *(s32 *)&prim.g2->r0 = func_801920A0(view->unk64, step * 16);
                    *(s32 *)&prim.g2->r1 = func_801920A0(view->unk64, value * 16);
                    value = sizeof(LINE_G2);
                }
                AddPrim(&D_801C5B24->unk4C[(point[0].unk4 + point[1].unk4) >> 5], prim.bytes);
                prim.bytes += value;
                point++;
            }
            point++;
        }
        D_801C5B28->unk7C = (s32)prim.bytes;
    }
    if (D_801C5B3C->unk4A & D_801C5B3C_STRUCT_UNK4A_FLAG_2) {
        sv = &view->unkC0.sv;
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        view->unkC0.sv.vy = view->unk94;
        step = arg1->unk4 * 4;
        for (j = 0; j < 33; j++) {
            x = arg1->unk6 * -15;
            x += j * arg1->unk6;
            view->unkC0.sv.vx = x;
            value = arg1->unk4;
            for (i = 0; i < 5; i++) {
                view->unkC0.sv.vz = value;
                gte_func_801A459C(sv);
                gte_rtps();
                gte_stsxy(&point->unk0);
                gte_stsz(&depth);
                point->unk4 = depth;
                point++;
                value += step;
            }
        }
        prim.bytes = (u8 *)D_801C5B28->unk7C;
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        for (j = 0; j < 32; j++) {
            view->unkE0.words.unk14 = func_801920A0(view->unk60, D_801A8DBC[j] * 16);
            for (i = 0; i < 4; i++) {
                setlen(prim.f2, 3);
                *(s32 *)&prim.f2->r0 = view->unkE0.words.unk14;
                *(s32 *)&prim.f2->x0 = point[0].unk0;
                *(s32 *)&prim.f2->x1 = point[1].unk0;
                AddPrim(&D_801C5B24->unk4C[(point[0].unk4 + point[1].unk4) >> 5], prim.f2);
                prim.f2++;
                point++;
            }
            point++;
        }
        D_801C5B28->unk7C = (s32)prim.bytes;
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        view->unkC0.sv.vy = view->unk94;
        offset = D_801C5B3C->unk94.vy % arg1->unk4;
        view->unkC0.sv.vz = arg1->unk4 + offset;
        sv = &view->unkC0.sv;
        step = arg1->unk6 * 4;
        for (i = 0; i < 17; i++) {
            value = -arg1->unk6 * 16;
            for (j = 0; j < 9; j++) {
                view->unkC0.sv.vx = value;
                gte_func_801A459C(sv);
                gte_rtps();
                gte_stsxy(&point->unk0);
                gte_stsz(&depth);
                point->unk4 = depth;
                point++;
                value += step;
            }
            view->unkC0.sv.vz += arg1->unk4;
        }
        prim.bytes = (u8 *)D_801C5B28->unk7C;
        point = (func_801974C4_point *)D_801C5B28->unk74.svPtr;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 8; j++) {
                step = D_801A8DBC[j * 4];
                value = D_801A8DBC[j * 4 + 3];
                if (step == value) {
                    setlen(prim.f2, 3);
                    *(s32 *)&prim.f2->r0 = view->unk60;
                    *(s32 *)&prim.f2->x0 = point[0].unk0;
                    *(s32 *)&prim.f2->x1 = point[1].unk0;
                    value = sizeof(LINE_F2);
                } else {
                    setlen(prim.g2, 4);
                    *(s32 *)&prim.g2->x0 = point[0].unk0;
                    *(s32 *)&prim.g2->x1 = point[1].unk0;
                    *(s32 *)&prim.g2->r0 = func_801920A0(view->unk64, step * 16);
                    *(s32 *)&prim.g2->r1 = func_801920A0(view->unk64, value * 16);
                    value = sizeof(LINE_G2);
                }
                AddPrim(&D_801C5B24->unk4C[(point[0].unk4 + point[1].unk4) >> 5], prim.bytes);
                prim.bytes += value;
                point++;
            }
            point++;
        }
        D_801C5B28->unk7C = (s32)prim.bytes;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801974C4);
#endif

#ifdef NON_MATCHING
void func_80198210(void) {
    BattleEffectSlot *slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
    func_80198210_view *view;
    D_801C5B3C_Struct *entry;
    SVECTOR *sv;
    s32 count;
    s32 value;
    s32 start;
    s32 i;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    D_801C5B20->unk80.vec.vy = D_801C5B3C->unkB8[0].ptr[1];
    sv = (SVECTOR *)D_801C5B30->unk120[D_801C5B3C->unk18.bytes[3]];
    slot->unk094 = sv->vx * D_801C5B20->unk80.vec.vy >> 12;
    slot->unk096 = sv->vy * D_801C5B20->unk80.vec.vy >> 12;
    slot->unk098 = sv->vz * D_801C5B20->unk80.vec.vy >> 12;
    sv = &D_801C5B30->unk84[D_801C5B3C->unk18.bytes[3]].sv;
    D_801C5B20->unkA0.sv.vy = 0;
    D_801C5B20->unkA0.sv.vx = sv->vx * D_801C5B20->unk80.vec.vy >> 12;
    D_801C5B20->unkA0.sv.vz = ((sv->vz + 2048) * D_801C5B20->unk80.vec.vy >> 12) - 1024;
    D_801C5B20->unk6C = -D_801C5B20->unkA0.sv.vz;
    value = D_801C5B3C->unk8C.vy;
    D_801C5B20->unk80.structPtr = D_801C5B3C;
    D_801C5B20->unk64.word = value << 4;
    D_801C5B3C = func_8019123C(D_801C5B3C->unkB8[0].ptr[0]);
    entry = func_8019123C(D_801C5B3C->unk9C);
    D_801C5B20->unk60.word = (u16)D_801C5B3C->unkB8[0].ptr[2];
    value = D_801C5B20->unk64.word + D_801C5B20->unk6C;
    start = -entry->unk94.vz;
    D_801C5B20->unk68 = start;
    view = (func_80198210_view *)D_801C5B20;
    if (start >= value) {
        slot->pos.vy = 0;
        slot->pos.vz = start - value - D_801C5B20->unk68;
        slot->unkC = 0;
        slot->pos.vx = D_801C5B20->unkA0.sv.vx;
    } else if (value < start + D_801C5B20->unk60.word * 32) {
        value -= start;
        count = value / D_801C5B20->unk60.word;
        view->unkB0.vx = 0;
        view->unkB0.vy = 0;
        view->unkB0.vz = -(value % D_801C5B20->unk60.word);
        view->unkC0.vx = 0;
        view->unkC0.vy = 0;
        view->unkC0.vz = -D_801C5B20->unk60.word;
        view->unkD0.vx = 0;
        view->unkD0.vy = 0;
        view->unkD0.vz = 0;
        view->unkE0.sv.vx = 0;
        view->unkE0.sv.vy = 0;
        view->unkE0.sv.vz = 0;
        view->unkE0.sv.pad = 0;
        for (i = 0; i <= count; i++) {
            view = (func_80198210_view *)D_801C5B20;
            view->unkD0.vx += D_801C5B3C->unk8C.vy;
            gte_ldtr((s32)view->unkE0.sv.vx, (s32)view->unkE0.sv.vy, (s32)view->unkE0.sv.vz);
            RotMatrix(&view->unkD0, &view->unkE0.mtx);
            SetRotMatrix(&view->unkE0.mtx);
            RotTransSV(&view->unkC0, &view->unkE0.sv, &view->unkE0.mtx.t[2]);
        }
        view = (func_80198210_view *)D_801C5B20;
        RotTransSV(&view->unkB0, &view->unkC0, &view->unkE0.mtx.t[2]);
        slot->pos.vy = view->unkC0.vy;
        slot->pos.vz = view->unkC0.vz - D_801C5B20->unk68;
        slot->pos.vx = D_801C5B20->unkA0.sv.vx;
        slot->unkC = -view->unkD0.vx;
    } else {
        view->unkC0.vx = 0;
        view->unkC0.vy = 0;
        view->unkC0.vz = -D_801C5B20->unk60.word;
        view->unkD0.vx = 0;
        view->unkD0.vy = 0;
        view->unkD0.vz = 0;
        view->unkE0.sv.vx = 0;
        view->unkE0.sv.vy = 0;
        view->unkE0.sv.vz = 0;
        view->unkE0.sv.pad = 0;
        for (i = 0; i < 32; i++) {
            view = (func_80198210_view *)D_801C5B20;
            view->unkD0.vx += D_801C5B3C->unk8C.vy;
            gte_ldtr((s32)view->unkE0.sv.vx, (s32)view->unkE0.sv.vy, (s32)view->unkE0.sv.vz);
            RotMatrix(&view->unkD0, &view->unkE0.mtx);
            SetRotMatrix(&view->unkE0.mtx);
            RotTransSV(&view->unkC0, &view->unkE0.sv, &view->unkE0.mtx.t[2]);
        }
        value -= D_801C5B20->unk68 + D_801C5B20->unk60.word * 32;
        slot->pos.vz = D_801C5B20->unk60.word + value - D_801C5B20->unk68;
        slot->pos.vy = ((func_80198210_view *)D_801C5B20)->unkE0.sv.vy;
        slot->unkC = 0x800;
        slot->pos.vx = D_801C5B20->unkA0.sv.vx;
    }
    entry = D_801C5B20->unk80.structPtr;
    entry->unk94.vx = slot->pos.vx;
    entry->unk50[3].word = slot->pos.vx << 16;
    entry->unk94.vy = slot->pos.vy;
    entry->unk50[4].word = slot->pos.vy << 16;
    entry->unk94.vz = slot->pos.vz;
    entry->unk50[5].word = slot->pos.vz << 16;
    D_801C5B3C = entry;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80198210);
#endif

#ifdef NON_MATCHING
void func_801986A0(void) {
    func_801986A0_block *block;
    D_801C5B3C_Struct *entry;
    CVECTOR *colour;
    CVECTOR *palette;
    SVECTOR *vertex;
    func_800BB368_out *point;
    u16 *args;
    s16 *source;
    s32 *file;
    s32 *out;
    s32 count;
    s32 value;
    s32 level;
    s32 rest;

    if (D_801C5B3C->unkB8[1].blockPtr2 == NULL) {
        args = (u16 *)D_801C5B3C->unkB8[0].ptr;
        file = func_8019175C(args[0]);
        block = func_80191664(sizeof(func_801986A0_block));
        D_801C5B3C->unkB8[1].blockPtr2 = block;
        block->unk0 = file;
        if (args[2] == 0xFFFF) {
            block->unk8 = NULL;
        } else {
            colour = func_80191664(args[3] * sizeof(CVECTOR));
            block->unk8 = colour;
            func_80191B08(args[2]);
            source = (s16 *)D_801C5B20->unkF0.fields.unkC.word;
            for (count = args[3]; count > 0; count--) {
                value = *source++;
                colour->r = (value & 0x1F) << 3;
                colour->g = (value & 0x3E0) >> 2;
                colour->b = (value & 0x7C00) >> 7;
                colour->cd = 0;
                colour++;
            }
        }
    }
    args = (u16 *)D_801C5B3C->unkB8[0].ptr;
    block = D_801C5B3C->unkB8[1].blockPtr2;
    entry = func_8019123C(args[5]);
    out = (s32 *)D_801C5B28->unk74.word;
    D_801C5B20->unk80.pointers.unk0 = out;
    file = block->unk0;
    palette = block->unk8;
    D_801C5B20->unkC0.sv.vx = entry->unk94.vx;
    D_801C5B20->unkC0.sv.vy = entry->unk94.vy;
    D_801C5B20->unkC0.sv.vz = entry->unk94.vz;
    D_801C5B20->unkF0.vec.vx = D_801C5B3C->unk8C.vx;
    D_801C5B20->unkF0.vec.vy = D_801C5B3C->unk8C.vy;
    D_801C5B20->unkF0.vec.vz = D_801C5B3C->unk8C.vz;
    value = D_801C5B3C->unk94.vz;
    vertex = GET_OFFSET(SVECTOR, file, file[5]);
    D_801C5B20->unkF0.vec.pad = value;
    if (value <= 0) {
        D_801C5B20->unkF0.vec.pad = 1;
    }
    D_801C5B20->unkD0.words[4] = args[3];
    D_801C5B20->unkD0.words[5] = args[4];
    for (count = file[6]; count > 0; count--) {
        s32 dx = vertex->vx - D_801C5B20->unkC0.sv.vx;
        s32 dy = vertex->vy - D_801C5B20->unkC0.sv.vy;
        s32 dz;

        value = SquareRoot0(dx * dx + dy * dy);
        dz = vertex->vz - D_801C5B20->unkC0.sv.vz;
        value = SquareRoot0(value * value + dz * dz);
        rest = D_801C5B20->unkF0.vec.vx - value;
        if (rest <= 0) {
            *out = 0;
        } else {
            level = rest * D_801C5B20->unkF0.vec.vy / D_801C5B20->unkF0.vec.vx;
            if (level > D_801C5B20->unkD0.words[5]) {
                level = D_801C5B20->unkD0.words[5];
            }
            if (level < 0) {
                level = 0;
            }
            if (palette == NULL) {
                value = D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_MASK_FFFFFF;
            } else {
                value = value / D_801C5B20->unkF0.vec.pad + D_801C5B20->unkF0.vec.vz;
                if (value < 0) {
                    value = 0;
                }
                value = *(s32 *)&palette[value % D_801C5B20->unkD0.words[4]];
            }
            *out = func_801920A0(value, level);
        }
        vertex++;
        out++;
    }
    D_801C5B20->unk80.pointers.unk4 = (func_800BB368_out *)out;
    func_80192EB4(&D_801C5C4C.sv[0], args[1] << 4);
    SetRotMatrix((MATRIX *)&D_801C5B20->unkD0.words[4]);
    vertex = GET_OFFSET(SVECTOR, file, file[5]);
    point = D_801C5B20->unk80.pointers.unk4;
    for (count = file[6]; count > 0; count--) {
        gte_func_801A459C(vertex);
        gte_rtps();
        gte_stsxy(&point->unk0);

        gte_stsz(&value);
        *(s16 *)&point->unk4 = value;
        vertex++;
        point++;
    }
    source = GET_OFFSET(s16, file, file[2]);
    while (1) {
        value = *source;

        if (value == 0xFFFF) {
            return;
        }
        if (value == 9) {
            source = (s16 *)func_80198BC8((func_80198BC8_arg0 *)source, D_801C5B20->unk80.pointers.unk4,
                                          D_801C5B20->unk80.pointers.unk0);
        } else if (value == 19) {
            source = (s16 *)func_80198E88((func_80198E88_arg0 *)source, D_801C5B20->unk80.pointers.unk4,
                                          (u8 *)D_801C5B20->unk80.pointers.unk0);
        } else if (value == 8) {
            source = (s16 *)func_801991AC((func_801991AC_arg0 *)source, D_801C5B20->unk80.pointers.unk4,
                                          D_801C5B20->unk80.pointers.unk0);
        } else if (value == 18) {
            source = (s16 *)func_80199448((func_80199448_arg0 *)source, D_801C5B20->unk80.pointers.unk4,
                                          (u8 *)D_801C5B20->unk80.pointers.unk0);
        } else {
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801986A0);
#endif

func_80198BC8_triangle *func_80198BC8(func_80198BC8_arg0 *arg0, func_800BB368_out *arg1, s32 *arg2) {
    func_80198BC8_data data;
    s32 count;
    func_80198BC8_triangle *triangle;
    POLY_GT3 *poly;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 value;
    u8 *colours;
    u8 *depths;
    u32 *ot;

    data.list = arg0;
    triangle = data.list->unk4;
    count = data.list->unk2;
    data.vertices = arg1;
    colours = (u8 *)arg2;
    poly = (POLY_GT3 *)D_801C5B28->unk7C;
    D_801C5B20->unkF0.fields.unk0.word =
        D_801C5B3C->unk8C.pad & (D_801C5B3C_STRUCT_UNK92_FLAG_20 | D_801C5B3C_STRUCT_UNK92_FLAG_40);
    D_801C5B20->unkF0.fields.unk4 =
        (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | FUNC_80198BC8_VALUE_34000000;
    value = D_801C5B3C->unkB8[2].half[0];
    if (value == 0) {
        D_801C5B20->unkF0.fields.unk8 = 0;
    } else {
        D_801C5B20->unkF0.fields.unk8 = (value & FUNC_80198BC8_MASK_3FFC) + (s32)D_801C5B24->unk4C;
    }
    while (count > 0) {
        // The triangles hold byte offsets into the vertices, and twice the byte offsets into the colours.
        value = triangle->unk12;
        xy0 = *(s32 *)&data.bytes[value];
        value = triangle->unk14;
        xy1 = *(s32 *)&data.bytes[value];
        value = triangle->unk16;
        xy2 = *(s32 *)&data.bytes[value];
        if (NormalClip(xy0, xy1, xy2) > 0) {
            setPrimLen(poly, 9);
            poly->tpage = triangle->unk1A | D_801C5B20->unkF0.fields.unk0.word;
            poly->clut = triangle->unk18;
            *(s32 *)&poly->x0 = xy0;
            *(s32 *)&poly->x1 = xy1;
            *(s32 *)&poly->x2 = xy2;
            value = triangle->unk12 >> 1;
            *(s32 *)&poly->r0 = func_801920A0(*(s32 *)(colours + value), triangle->unk0) |
                                D_801C5B20->unkF0.fields.unk4;
            value = triangle->unk14 >> 1;
            *(s32 *)&poly->r1 = func_801920A0(*(s32 *)(colours + value), triangle->unk4);
            value = triangle->unk16 >> 1;
            *(s32 *)&poly->r2 = func_801920A0(*(s32 *)(colours + value), triangle->unk8);
            *(u16 *)&poly->u0 = triangle->unkC;
            *(u16 *)&poly->u1 = triangle->unkE;
            *(u16 *)&poly->u2 = triangle->unk10;
            ot = (u32 *)D_801C5B20->unkF0.fields.unk8;
            if (ot == NULL) {
                depths = (u8 *)&data.vertices->unk4;
                value = *(u16 *)(depths + triangle->unk12) + *(u16 *)(depths + triangle->unk14) +
                        *(u16 *)(depths + triangle->unk16);
                value /= 3;
                value = (value >> 4) * sizeof(u32);
                AddPrim(GET_OFFSET(u32, D_801C5B24->unk4C, value), poly);
            } else {
                AddPrim(ot, poly);
            }
            poly++;
        }
        triangle++;
        count--;
    }
    D_801C5B28->unk7C = (s32)poly;
    return triangle;
}

func_80198E88_quad *func_80198E88(func_80198E88_arg0 *arg0, func_800BB368_out *arg1, u8 *arg2) {
    func_80198E88_data data;
    s32 count;
    func_80198E88_quad *quad;
    POLY_GT4 *poly;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 value;
    u8 *colours;
    u8 *depths;
    u32 *ot;

    data.list = arg0;
    quad = data.list->unk4;
    count = data.list->unk2;
    data.vertices = arg1;
    colours = arg2;
    poly = (POLY_GT4 *)D_801C5B28->unk7C;
    D_801C5B20->unkF0.fields.unk0.word =
        D_801C5B3C->unk8C.pad & (D_801C5B3C_STRUCT_UNK92_FLAG_20 | D_801C5B3C_STRUCT_UNK92_FLAG_40);
    D_801C5B20->unkF0.fields.unk4 =
        (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | FUNC_80198E88_VALUE_3C000000;
    value = D_801C5B3C->unkB8[2].half[0];
    if (value == 0) {
        D_801C5B20->unkF0.fields.unk8 = 0;
    } else {
        D_801C5B20->unkF0.fields.unk8 = (value & FUNC_80198E88_MASK_3FFC) + (s32)D_801C5B24->unk4C;
    }
    while (count > 0) {
        // The quads hold byte offsets into the vertices, and twice the byte offsets into the colours.
        value = quad->unk18;
        xy0 = *(s32 *)&data.bytes[value];
        value = quad->unk1A;
        xy1 = *(s32 *)&data.bytes[value];
        value = quad->unk1C;
        xy2 = *(s32 *)&data.bytes[value];
        if (NormalClip(xy0, xy1, xy2) > 0) {
            setPrimLen(poly, 12);
            poly->tpage = quad->unk22 | D_801C5B20->unkF0.fields.unk0.word;
            poly->clut = quad->unk20;
            *(s32 *)&poly->x0 = xy0;
            *(s32 *)&poly->x1 = xy1;
            *(s32 *)&poly->x2 = xy2;
            value = quad->unk1E;
            *(s32 *)&poly->x3 = *(s32 *)&data.bytes[value];
            value = quad->unk18 >> 1;
            *(s32 *)&poly->r0 = func_801920A0(*(s32 *)(colours + value), quad->unk0) |
                                D_801C5B20->unkF0.fields.unk4;
            value = quad->unk1A >> 1;
            *(s32 *)&poly->r1 = func_801920A0(*(s32 *)(colours + value), quad->unk4);
            value = quad->unk1C >> 1;
            *(s32 *)&poly->r2 = func_801920A0(*(s32 *)(colours + value), quad->unk8);
            value = quad->unk1E >> 1;
            *(s32 *)&poly->r3 = func_801920A0(*(s32 *)(colours + value), quad->unkC);
            *(u16 *)&poly->u0 = quad->unk10;
            *(u16 *)&poly->u1 = quad->unk12;
            *(u16 *)&poly->u2 = quad->unk14;
            *(u16 *)&poly->u3 = quad->unk16;
            ot = (u32 *)D_801C5B20->unkF0.fields.unk8;
            if (ot == NULL) {
                depths = (u8 *)&data.vertices->unk4;
                value = *(u16 *)(depths + quad->unk18) + *(u16 *)(depths + quad->unk1A) +
                        *(u16 *)(depths + quad->unk1C) + *(u16 *)(depths + quad->unk1E);
                value /= 4;
                value = (value >> 4) * sizeof(u32);
                AddPrim(GET_OFFSET(u32, D_801C5B24->unk4C, value), poly);
            } else {
                AddPrim(ot, poly);
            }
            poly++;
        }
        quad++;
        count--;
    }
    D_801C5B28->unk7C = (s32)poly;
    return quad;
}

func_801991AC_triangle *func_801991AC(func_801991AC_arg0 *arg0, func_800BB368_out *arg1, s32 *arg2) {
    func_801991AC_data data;
    u8 *colours;
    s32 count;
    func_801991AC_triangle *triangle;
    POLY_GT3 *poly;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 value;
    u8 *depths;
    u32 *ot;

    data.list = arg0;
    triangle = data.list->unk4;
    count = data.list->unk2;
    data.vertices = arg1;
    colours = (u8 *)arg2;
    poly = (POLY_GT3 *)D_801C5B28->unk7C;
    D_801C5B20->unkF0.fields.unk0.word =
        D_801C5B3C->unk8C.pad & (D_801C5B3C_STRUCT_UNK92_FLAG_20 | D_801C5B3C_STRUCT_UNK92_FLAG_40);
    D_801C5B20->unkF0.fields.unk4 =
        (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | FUNC_801991AC_VALUE_34000000;
    value = D_801C5B3C->unkB8[2].half[0];
    if (value == 0) {
        D_801C5B20->unkF0.fields.unk8 = 0;
    } else {
        D_801C5B20->unkF0.fields.unk8 = (value & FUNC_801991AC_MASK_3FFC) + (s32)D_801C5B24->unk4C;
    }
    while (count > 0) {
        // The triangles hold byte offsets into the vertices, and twice the byte offsets into the colours.
        value = triangle->unkA;
        xy0 = *(s32 *)&data.bytes[value];
        value = triangle->unkC;
        xy1 = *(s32 *)&data.bytes[value];
        value = triangle->unkE;
        xy2 = *(s32 *)&data.bytes[value];
        if (NormalClip(xy0, xy1, xy2) > 0) {
            setPrimLen(poly, 9);
            poly->tpage = triangle->unk12 | D_801C5B20->unkF0.fields.unk0.word;
            poly->clut = triangle->unk10;
            *(s32 *)&poly->x0 = xy0;
            *(s32 *)&poly->x1 = xy1;
            *(s32 *)&poly->x2 = xy2;
            value = triangle->unkA >> 1;
            value = *(s32 *)(colours + value);
            *(s32 *)&poly->r0 = value | D_801C5B20->unkF0.fields.unk4;
            value = triangle->unkC >> 1;
            value = *(s32 *)(colours + value);
            *(s32 *)&poly->r1 = value;
            value = triangle->unkE >> 1;
            value = *(s32 *)(colours + value);
            *(s32 *)&poly->r2 = value;
            *(u16 *)&poly->u0 = triangle->unk4;
            *(u16 *)&poly->u1 = triangle->unk6;
            *(u16 *)&poly->u2 = triangle->unk8;
            ot = (u32 *)D_801C5B20->unkF0.fields.unk8;
            if (ot == NULL) {
                depths = (u8 *)&data.vertices->unk4;
                value = *(u16 *)(depths + triangle->unkA) + *(u16 *)(depths + triangle->unkC) +
                        *(u16 *)(depths + triangle->unkE);
                value /= 3;
                value = (value >> 4) * sizeof(u32);
                AddPrim(GET_OFFSET(u32, D_801C5B24->unk4C, value), poly);
            } else {
                AddPrim(ot, poly);
            }
            poly++;
        }
        triangle++;
        count--;
    }
    D_801C5B28->unk7C = (s32)poly;
    return triangle;
}

func_80199448_quad *func_80199448(func_80199448_arg0 *arg0, func_800BB368_out *arg1, u8 *arg2) {
    func_80199448_data data;
    s32 count;
    func_80199448_quad *quad;
    POLY_GT4 *poly;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 value;
    u8 *colours;
    u8 *depths;
    u32 *ot;

    data.list = arg0;
    quad = data.list->unk4;
    count = data.list->unk2;
    data.vertices = arg1;
    colours = arg2;
    poly = (POLY_GT4 *)D_801C5B28->unk7C;
    D_801C5B20->unkF0.fields.unk0.word =
        D_801C5B3C->unk8C.pad & (D_801C5B3C_STRUCT_UNK92_FLAG_20 | D_801C5B3C_STRUCT_UNK92_FLAG_40);
    D_801C5B20->unkF0.fields.unk4 =
        (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | FUNC_80199448_VALUE_3C000000;
    value = D_801C5B3C->unkB8[2].half[0];
    if (value == 0) {
        D_801C5B20->unkF0.fields.unk8 = 0;
    } else {
        D_801C5B20->unkF0.fields.unk8 = (value & FUNC_80199448_MASK_3FFC) + (s32)D_801C5B24->unk4C;
    }
    while (count > 0) {
        // The quads hold byte offsets into the vertices, and twice the byte offsets into the colours.
        value = quad->unkC;
        xy0 = *(s32 *)&data.bytes[value];
        value = quad->unkE;
        xy1 = *(s32 *)&data.bytes[value];
        value = quad->unk10;
        xy2 = *(s32 *)&data.bytes[value];
        if ((D_801C5B3C->unkDE & FUNC_80199448_FLAG_10) || NormalClip(xy0, xy1, xy2) > 0) {
            setPrimLen(poly, 12);
            poly->tpage = quad->unk16 | D_801C5B20->unkF0.fields.unk0.word;
            poly->clut = quad->unk14;
            *(s32 *)&poly->x0 = xy0;
            *(s32 *)&poly->x1 = xy1;
            *(s32 *)&poly->x2 = xy2;
            value = quad->unk12;
            *(s32 *)&poly->x3 = *(s32 *)&data.bytes[value];
            value = quad->unkC >> 1;
            value = *(s32 *)(colours + value);
            *(s32 *)&poly->r0 = value | D_801C5B20->unkF0.fields.unk4;
            value = quad->unkE >> 1;
            value = *(s32 *)(colours + value);
            *(s32 *)&poly->r1 = value;
            value = quad->unk10 >> 1;
            value = *(s32 *)(colours + value);
            *(s32 *)&poly->r2 = value;
            value = quad->unk12 >> 1;
            value = *(s32 *)(colours + value);
            *(s32 *)&poly->r3 = value;
            *(u16 *)&poly->u0 = quad->unk4;
            *(u16 *)&poly->u1 = quad->unk6;
            *(u16 *)&poly->u2 = quad->unk8;
            *(u16 *)&poly->u3 = quad->unkA;
            ot = (u32 *)D_801C5B20->unkF0.fields.unk8;
            if (ot == NULL) {
                depths = (u8 *)&data.vertices->unk4;
                value = *(u16 *)(depths + quad->unkC) + *(u16 *)(depths + quad->unkE) +
                        *(u16 *)(depths + quad->unk10) + *(u16 *)(depths + quad->unk12);
                value /= 4;
                value = (value >> 4) * sizeof(u32);
                AddPrim(GET_OFFSET(u32, D_801C5B24->unk4C, value), poly);
            } else {
                AddPrim(ot, poly);
            }
            poly++;
        }
        quad++;
        count--;
    }
    D_801C5B28->unk7C = (s32)poly;
    return quad;
}

#ifdef NON_MATCHING
void func_80199750(void) {
    func_801986A0_block *block;
    D_801C5B3C_Struct *entry;
    SVECTOR *vertex;
    func_800BB368_out *point;
    u16 *args;
    s16 *source;
    s32 *file;
    s32 *out;
    s32 count;
    s32 value;
    s32 level;
    s32 rest;

    if (D_801C5B3C->unkB8[1].blockPtr2 == NULL) {
        args = (u16 *)D_801C5B3C->unkB8[0].ptr;
        file = func_8019175C(args[0]);
        block = func_80191664(sizeof(func_801986A0_block));
        D_801C5B3C->unkB8[1].blockPtr2 = block;
        block->unk0 = file;
    }
    args = (u16 *)D_801C5B3C->unkB8[0].ptr;
    block = D_801C5B3C->unkB8[1].blockPtr2;
    entry = func_8019123C(args[3]);
    out = (s32 *)D_801C5B28->unk74.word;
    D_801C5B20->unk80.pointers.unk0 = out;
    file = block->unk0;
    D_801C5B20->unkC0.sv.vx = entry->unk94.vx;
    D_801C5B20->unkC0.sv.vy = entry->unk94.vy;
    D_801C5B20->unkC0.sv.vz = entry->unk94.vz;
    D_801C5B20->unkF0.vec.vx = D_801C5B3C->unk8C.vx;
    D_801C5B20->unkF0.vec.vy = D_801C5B3C->unk8C.vy;
    vertex = GET_OFFSET(SVECTOR, file, file[5]);
    D_801C5B20->unkD0.words[5] = args[2];
    func_80026CF0();
    for (count = file[6]; count > 0; count--) {
        s32 dx = vertex->vx - D_801C5B20->unkC0.sv.vx;
        s32 dy = vertex->vy - D_801C5B20->unkC0.sv.vy;
        s32 dz;

        value = SquareRoot0(dx * dx + dy * dy);
        dz = vertex->vz - D_801C5B20->unkC0.sv.vz;
        value = SquareRoot0(value * value + dz * dz);
        rest = D_801C5B20->unkF0.vec.vx - value;
        if (rest <= 0) {
            *out = 256;
        } else {
            level = rest * D_801C5B20->unkF0.vec.vy / D_801C5B20->unkF0.vec.vx;
            if (level > D_801C5B20->unkD0.words[5]) {
                level = D_801C5B20->unkD0.words[5];
            }
            if (level < 0) {
                level = 0;
            }
            *out = 256 - level;
        }
        vertex++;
        out++;
    }
    D_801C5B20->unk80.pointers.unk4 = (func_800BB368_out *)out;
    func_80192EB4(&D_801C5C4C.sv[0], args[1] << 4);
    SetRotMatrix((MATRIX *)&D_801C5B20->unkD0.words[4]);
    vertex = GET_OFFSET(SVECTOR, file, file[5]);
    point = D_801C5B20->unk80.pointers.unk4;
    for (count = file[6]; count > 0; count--) {
        gte_func_801A459C(vertex);
        gte_rtps();
        gte_stsxy(&point->unk0);
        gte_stsz(&value);
        *(s16 *)&point->unk4 = value;
        vertex++;
        point++;
    }
    source = GET_OFFSET(s16, file, file[2]);
    while (1) {
        value = *source;
        if (value == 0xFFFF) {
            return;
        }
        if (value == 9) {
            source = (s16 *)func_80199AA8((func_80199AA8_arg0 *)source, (u8 *)D_801C5B20->unk80.pointers.unk4,
                                          (u8 *)D_801C5B20->unk80.pointers.unk0);
        } else if (value == 19) {
            source = (s16 *)func_80199CD4((func_80199CD4_arg0 *)source, (u8 *)D_801C5B20->unk80.pointers.unk4,
                                          (u8 *)D_801C5B20->unk80.pointers.unk0);
        } else {
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80199750);
#endif

func_80199AA8_triangle *func_80199AA8(func_80199AA8_arg0 *arg0, u8 *arg1, u8 *arg2) {
    func_80199AA8_data data;
    func_80199AA8_triangle *triangle;
    s32 count;
    POLY_GT3 *poly;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 value;
    u8 *colours;

    data.list = arg0;
    triangle = data.list->unk4;
    count = data.list->unk2;
    data.vertices = arg1;
    colours = arg2;
    poly = (POLY_GT3 *)D_801C5B28->unk7C;
    D_801C5B20->unkF0.fields.unk0.word =
        D_801C5B3C->unk8C.pad & (D_801C5B3C_STRUCT_UNK92_FLAG_20 | D_801C5B3C_STRUCT_UNK92_FLAG_40);
    D_801C5B20->unkF0.fields.unk4 =
        (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | FUNC_80199AA8_VALUE_34000000;
    value = D_801C5B3C->unkB8[2].half[0];
    D_801C5B20->unkF0.fields.unk8 = value + (s32)D_801C5B24->unk4C;
    while (count > 0) {
        // The triangles hold byte offsets into the vertices, and twice the byte offsets into the colours.
        value = triangle->unk12;
        xy0 = *(s32 *)&data.bytes[value];
        value = triangle->unk14;
        xy1 = *(s32 *)&data.bytes[value];
        value = triangle->unk16;
        xy2 = *(s32 *)&data.bytes[value];
        if (NormalClip(xy0, xy1, xy2) > 0) {
            setPrimLen(poly, 9);
            poly->tpage = triangle->unk1A | D_801C5B20->unkF0.fields.unk0.word;
            poly->clut = triangle->unk18;
            *(s32 *)&poly->x0 = xy0;
            *(s32 *)&poly->x1 = xy1;
            *(s32 *)&poly->x2 = xy2;
            value = triangle->unk12 >> 1;
            *(s32 *)&poly->r0 = func_801920A0(triangle->unk0, *(s32 *)(colours + value)) |
                                D_801C5B20->unkF0.fields.unk4;
            value = triangle->unk14 >> 1;
            *(s32 *)&poly->r1 = func_801920A0(triangle->unk4, *(s32 *)(colours + value));
            value = triangle->unk16 >> 1;
            *(s32 *)&poly->r2 = func_801920A0(triangle->unk8, *(s32 *)(colours + value));
            *(u16 *)&poly->u0 = triangle->unkC;
            *(u16 *)&poly->u1 = triangle->unkE;
            *(u16 *)&poly->u2 = triangle->unk10;
            AddPrim((u32 *)D_801C5B20->unkF0.fields.unk8, poly);
            poly++;
        }
        triangle++;
        count--;
    }
    D_801C5B28->unk7C = (s32)poly;
    return triangle;
}

func_80199CD4_quad *func_80199CD4(func_80199CD4_arg0 *arg0, u8 *arg1, u8 *arg2) {
    func_80199CD4_data data;
    func_80199CD4_quad *quad;
    s32 count;
    POLY_GT4 *poly;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 value;
    u8 *colours;

    data.list = arg0;
    quad = data.list->unk4;
    count = data.list->unk2;
    data.vertices = arg1;
    colours = arg2;
    poly = (POLY_GT4 *)D_801C5B28->unk7C;
    D_801C5B20->unkF0.fields.unk0.word =
        D_801C5B3C->unk8C.pad & (D_801C5B3C_STRUCT_UNK92_FLAG_20 | D_801C5B3C_STRUCT_UNK92_FLAG_40);
    D_801C5B20->unkF0.fields.unk4 =
        (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | FUNC_80199CD4_VALUE_3C000000;
    value = D_801C5B3C->unkB8[2].half[0];
    D_801C5B20->unkF0.fields.unk8 = value + (s32)D_801C5B24->unk4C;
    while (count > 0) {
        // The quads hold byte offsets into the vertices, and twice the byte offsets into the colours.
        value = quad->unk18;
        xy0 = *(s32 *)&data.bytes[value];
        value = quad->unk1A;
        xy1 = *(s32 *)&data.bytes[value];
        value = quad->unk1C;
        xy2 = *(s32 *)&data.bytes[value];
        if (NormalClip(xy0, xy1, xy2) > 0) {
            setPrimLen(poly, 12);
            poly->tpage = quad->unk22 | D_801C5B20->unkF0.fields.unk0.word;
            poly->clut = quad->unk20;
            *(s32 *)&poly->x0 = xy0;
            *(s32 *)&poly->x1 = xy1;
            *(s32 *)&poly->x2 = xy2;
            value = quad->unk1E;
            *(s32 *)&poly->x3 = *(s32 *)&data.bytes[value];
            value = quad->unk18 >> 1;
            *(s32 *)&poly->r0 = func_801920A0(quad->unk0, *(s32 *)(colours + value)) |
                                D_801C5B20->unkF0.fields.unk4;
            value = quad->unk1A >> 1;
            *(s32 *)&poly->r1 = func_801920A0(quad->unk4, *(s32 *)(colours + value));
            value = quad->unk1C >> 1;
            *(s32 *)&poly->r2 = func_801920A0(quad->unk8, *(s32 *)(colours + value));
            value = quad->unk1E >> 1;
            *(s32 *)&poly->r3 = func_801920A0(quad->unkC, *(s32 *)(colours + value));
            *(u16 *)&poly->u0 = quad->unk10;
            *(u16 *)&poly->u1 = quad->unk12;
            *(u16 *)&poly->u2 = quad->unk14;
            *(u16 *)&poly->u3 = quad->unk16;
            AddPrim((u32 *)D_801C5B20->unkF0.fields.unk8, poly);
            poly++;
        }
        quad++;
        count--;
    }
    D_801C5B28->unk7C = (s32)poly;
    return quad;
}

#ifdef NON_MATCHING
void func_80199F4C(void) {
    s16 *args = D_801C5B3C->unkB8[0].ptr;
    s32 *file = func_8019175C(args[0]);
    s32 *fromFile = func_8019175C(args[1]);
    s32 *toFile = func_8019175C(args[2]);
    SVECTOR *from = GET_OFFSET(SVECTOR, fromFile, fromFile[5]);
    SVECTOR *to = GET_OFFSET(SVECTOR, toFile, toFile[5]);
    s32 scale = D_801C5B3C->unk94.vx;
    SVECTOR *vertices = D_801C5B28->unk74.svPtr;
    SVECTOR *vertex = vertices;
    func_80199F4C_header *header;
    func_80199F4C_quad *quad;
    func_80199F4C_quad2 *quad2;
    s32 count;
    s32 depth;
    s32 i;

    for (count = file[6]; count > 0; count--) {
        vertex->vx = (to->vx - from->vx) * scale / 256 + from->vx;
        vertex->vy = (to->vy - from->vy) * scale / 256 + from->vy;
        vertex->vz = (to->vz - from->vz) * scale / 256 + from->vz;
        from++;
        to++;
        vertex++;
    }
    func_80192D48();
    vertices = D_801C5B28->unk74.svPtr;
    vertex = vertices;
    for (count = file[6]; count > 0; count--) {
        gte_func_801A459C(vertex);
        gte_rtps();
        gte_stsxy(&vertex->vx);
        gte_stsz(&depth);
        vertex->vz = depth;
        vertex->pad = 0;
        vertex++;
    }
    D_801C5B20->unkF0.fields.unk0.word = D_801C5B3C->unkCC | FUNC_80199F4C_CODE_40000000;
    depth = D_801C5B3C->unkB8[2].half[0];
    if (depth == 0) {
        D_801C5B20->unkF0.fields.unk4 = 0;
    } else {
        D_801C5B20->unkF0.fields.unk4 = (s32)GET_OFFSET(u32, D_801C5B24->unk4C, (depth & FUNC_80199F4C_MASK_3FFC));
    }
    header = GET_OFFSET(func_80199F4C_header, file, file[2]);
    vertices = D_801C5B28->unk74.svPtr;
    while (1) {
        if (header->unk0 == 16) {
            quad = (func_80199F4C_quad *)(header + 1);
            for (i = header->unk2; i > 0; i--) {
                func_8019A228((func_8019A228_vertex *)vertices, quad->unk4[0], quad->unk4[1], quad->unk4[2],
                              quad->unk4[3]);
                quad++;
            }
            header = (func_80199F4C_header *)quad;
        } else if (header->unk0 == 18) {
            quad2 = (func_80199F4C_quad2 *)(header + 1);
            for (i = header->unk2; i > 0; i--) {
                func_8019A228((func_8019A228_vertex *)vertices, quad2->unkC[0], quad2->unkC[1], quad2->unkC[2],
                              quad2->unkC[3]);
                quad2++;
            }
            header = (func_80199F4C_header *)quad2;
        } else {
            return;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80199F4C);
#endif

// The last four arguments are byte offsets into the vertices.
void func_8019A228(func_8019A228_vertex *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 bits;
    u8 *flags = &arg0->unk6;
    u8 *flags1 = flags + arg1;
    u8 *flags2 = flags + arg2;
    u8 *flags3 = flags + arg3;
    u8 *flags4 = flags + arg4;
    s32 old1 = *flags1;
    s32 old2 = *flags2;
    s32 old3 = *flags3;
    s32 old4 = *flags4;
    LINE_F2 *line = (LINE_F2 *)D_801C5B28->unk7C;

    bits = (old1 & FUNC_8019A228_FLAG_2) | (old2 & FUNC_8019A228_FLAG_1);
    if (bits != (FUNC_8019A228_FLAG_2 | FUNC_8019A228_FLAG_1)) {
        *flags1 = old1 | FUNC_8019A228_FLAG_2;
        *flags2 |= FUNC_8019A228_FLAG_1;
        line = func_8019A3DC((func_8019A228_vertex *)((u8 *)arg0 + arg1),
                             (func_8019A228_vertex *)((u8 *)arg0 + arg2), line);
    }
    bits = (old3 & FUNC_8019A228_FLAG_8) | (old4 & FUNC_8019A228_FLAG_4);
    if (bits != (FUNC_8019A228_FLAG_8 | FUNC_8019A228_FLAG_4)) {
        *flags3 |= FUNC_8019A228_FLAG_8;
        *flags4 |= FUNC_8019A228_FLAG_4;
        line = func_8019A3DC((func_8019A228_vertex *)((u8 *)arg0 + arg3),
                             (func_8019A228_vertex *)((u8 *)arg0 + arg4), line);
    }
    *flags1 |= FUNC_8019A228_FLAG_4;
    *flags3 |= FUNC_8019A228_FLAG_1;
    line = func_8019A3DC((func_8019A228_vertex *)((u8 *)arg0 + arg1),
                         (func_8019A228_vertex *)((u8 *)arg0 + arg3), line);
    bits = (old2 & FUNC_8019A228_FLAG_8) | (old4 & FUNC_8019A228_FLAG_2);
    if (bits != (FUNC_8019A228_FLAG_8 | FUNC_8019A228_FLAG_2)) {
        *flags2 |= FUNC_8019A228_FLAG_8;
        *flags4 |= FUNC_8019A228_FLAG_2;
        line = func_8019A3DC((func_8019A228_vertex *)((u8 *)arg0 + arg2),
                             (func_8019A228_vertex *)((u8 *)arg0 + arg4), line);
    }
    D_801C5B28->unk7C = (s32)line;
}

#ifdef NON_MATCHING
LINE_F2 *func_8019A3DC(func_8019A228_vertex *arg0, func_8019A228_vertex *arg1, LINE_F2 *arg2) {
    u32 *ot;

    setlen(arg2, 3);
    *(s32 *)&arg2->r0 = D_801C5B20->unkF0.fields.unk0.word;
    *(s32 *)&arg2->x0 = arg0->unk0;
    *(s32 *)&arg2->x1 = arg1->unk0;
    ot = (u32 *)D_801C5B20->unkF0.fields.unk4;
    if (ot == NULL) {
        ot = &D_801C5B24->unk4C[(arg0->unk4 + arg1->unk4) >> 5];
    }
    AddPrim(ot, arg2);
    return arg2 + 1;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019A3DC);
#endif

void func_8019A488(void) {
    BattleEffectSlot *slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
    s16 *args = D_801C5B3C->unkB8[0].ptr;
    SVECTOR *sv;
    s32 value; // The match needs one local for the scaled offsets, the distance and the added height.
    s32 scale;
    s32 square;
    s32 square2;
    s32 x;
    s32 y;
    s32 z;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    sv = &D_801C5B30->unk84[0].sv;
    sv += D_801C5B3C->unk18.bytes[3];
    value = sv->vx - args[3];
    scale = args[2];
    value = value * scale / 256;
    x = value + args[3];
    value = sv->vy - args[4];
    value = value * scale / 256;
    y = value + args[4];
    value = sv->vz - args[5];
    value = value * scale / 256;
    z = value + args[5];
    value = x - args[3];
    square = value * value;
    value = y - args[4];
    square2 = SquareRoot0(square + value * value);
    square2 *= square2;
    value = z - args[5];
    value = SquareRoot0(square2 + value * value);
    if (value < args[1]) {
        value = args[1] - value;
        value = value * args[0] / args[1];
        value = value * D_801C5B3C->unk94.vx / 256;
        y += value;
    }
    slot->pos.vx = x;
    slot->pos.vy = y;
    slot->pos.vz = z;
    scale = args[2];
    sv = (SVECTOR *)D_801C5B30->unk120;
    sv += D_801C5B3C->unk18.bytes[3];
    slot->unk094 = sv->vx * scale / 256;
    slot->unk096 = sv->vy * scale / 256;
    slot->unk098 = sv->vz * scale / 256;
}

void func_8019A6F4(void) {
}

void func_8019A6FC(void) {
}

void func_8019A704(void) {
}

void func_8019A70C(void) {
}

void func_8019A714(void) {
}

void func_8019A71C(void) {
}

void func_8019A724(void) {
}

#ifdef NON_MATCHING
void func_8019A72C(void) {
    func_8019A72C_view *view;
    func_8019A72C_unkB8 *source;
    func_8019A72C_unkBC *block = (func_8019A72C_unkBC *)D_801C5B3C->unkB8[1].word;
    func_8019A72C_prim *prim;
    func_8019A72C_vertex *verts;
    func_8019A72C_vertex *ends[2];
    func_8019A72C_colour *colours;
    // As in the original, target isn't set for a ring that exists and gets no new points.
    D_801C5B3C_Struct *target;
    D_801C5B3C_Struct *other;
    u32 inner;
    u32 outer;
    SVECTOR *from;
    SVECTOR *to;
    s32 count;
    s32 width;
    s32 angle;
    s32 limit;
    s32 side;
    s32 step;
    s32 x;
    s32 y;
    s32 z;
    s32 a;
    s32 b;
    s32 i;

    if (block == NULL) {
        source = (func_8019A72C_unkB8 *)D_801C5B3C->unkB8[0].word;
        count = source->unk8;
        block = func_80191664(count * sizeof(block->unk20[0]) + sizeof(func_8019A72C_unkBC));
        D_801C5B3C->unkB8[1].word = (s32)block;
        block->unk2 = count;
        block->unk0 = 1;
        block->unk4 = 1;
        block->unk8 = source->unkE;
        block->unkA = source->unkA;
        block->unkE = 0;
        block->unkC = source->unkC;
        block->unk10 = source->unk10;
        block->unk6 = source->unk0;
        target = func_8019123C(source->unk0);
        ((func_8019A72C_view *)D_801C5B20)->unk98 = target;
        x = D_801C5B3C->unk94.vx;
        y = D_801C5B3C->unk94.vy;
        z = D_801C5B3C->unk94.vz;
        from = block->unk20[0];
        from[0].vx = x;
        from[0].vy = y;
        from[0].vz = z;
        to = block->unk20[1];
        // The points' pads hold the ring's two angles.
        if (block->unk10 & FUNC_8019A72C_UNK10_FLAG_1) {
            angle = func_801921F4(x, z, x + (D_801C5B3C->unk68.parts.unk0[3] >> 16),
                                  z + (D_801C5B3C->unk68.parts.unk0[5] >> 16));
            to[0].pad = angle & 0xFFF;
            from[0].pad = angle & 0xFFF;
            angle = func_801921F4(y, z, y + (D_801C5B3C->unk68.parts.unk0[4] >> 16),
                                  z + (D_801C5B3C->unk68.parts.unk0[5] >> 16));
        } else {
            angle = func_801921F4(x, z, x + source->unk2, z + source->unk6);
            to[0].pad = angle & 0xFFF;
            from[0].pad = angle & 0xFFF;
            angle = func_801921F4(y, z, y + source->unk4, z + source->unk6);
        }
        to[1].pad = angle & 0xFFF;
        from[1].pad = angle & 0xFFF;
        x = rsin(angle);
        ((func_8019A72C_view *)D_801C5B20)->unkD0.vy = x;
        angle = from[0].pad;
        x = rcos(angle);
        ((func_8019A72C_view *)D_801C5B20)->unkD0.vz = x;
        x = rsin(angle);
        ((func_8019A72C_view *)D_801C5B20)->unkD0.vx = x;
        view = (func_8019A72C_view *)D_801C5B20;
        side = func_80192748(D_801C5C4C.sv, &view->unkD0, &view->unkA0);
        SetRotMatrix(&((func_8019A72C_view *)D_801C5B20)->unkA0);
        x = from[0].vx;
        y = from[0].vy;
        z = from[0].vz;
        gte_ldtr(x, y, z);
        func_8019B884(D_801C5B3C->unk8C.vz, 0, from, side);
        width = 0;
        if (!(block->unk10 & FUNC_8019A72C_UNK10_FLAG_1)) {
            width = D_801C5B3C->unk8C.vx;
        }
        func_8019B884(D_801C5B3C->unk8C.vz, width, to, side);
        view = (func_8019A72C_view *)D_801C5B20;
        view->unk68 = from;
        view->unk6C = to;
        view->unk80 = block->unk0;
        view->unk78 = block->unk4;
        other = func_8019123C(block->unk8);
        ((func_8019A72C_view *)D_801C5B20)->unk9C = other;
    } else {
        other = func_8019123C(block->unk6);
        ((func_8019A72C_view *)D_801C5B20)->unk98 = other;
        other = func_8019123C(block->unk8);
        ((func_8019A72C_view *)D_801C5B20)->unk9C = other;
        if (D_801C5B24->unk45 == 0) {
            if (D_801C5B3C->unk8C.vx < 0) {
                if (D_801C5B3C->unk8C.vx != -2) {
                    count = block->unkE + 1;
                    block->unkE = count;
                    if ((count & 0xFFFF) >= block->unk2) {
                        return;
                    }
                }
                ((func_8019A72C_view *)D_801C5B20)->unk6C =
                    ((func_8019A72C_unkBC *)D_801C5B3C->unkB8[1].word)->unk20[(u32)block->unk0 % block->unk2];
            } else {
                count = block->unk4 + 1;
                block->unk0++;
                if (count < block->unk2) {
                    block->unk4 = count;
                }
                block = (func_8019A72C_unkBC *)D_801C5B3C->unkB8[1].word;
                view = (func_8019A72C_view *)D_801C5B20;
                count = block->unk0;
                view->unk80 = count;
                limit = block->unk2;
                target = view->unk98;
                view->unk6C = block->unk20[count % limit];
                to = view->unk6C;
                view->unk68 = block->unk20[(count - 1) % limit];
                view->unk78 = block->unk4;
                from = view->unk68;
                if (block->unk10 & FUNC_8019A72C_UNK10_FLAG_1) {
                    width = func_8019B7F0(&D_801C5B3C->unk94, from, to);
                    ((func_8019A72C_view *)D_801C5B20)->unk94 = width;
                } else {
                    func_8019B620(&target->unk94, from, to);
                }
                view = (func_8019A72C_view *)D_801C5B20;
                side = func_80192748(D_801C5C4C.sv, &view->unkE0, &view->unkA0);
                SetRotMatrix(&((func_8019A72C_view *)D_801C5B20)->unkA0);
                x = from[0].vx;
                y = from[0].vy;
                z = from[0].vz;
                gte_ldtr(x, y, z);
                if (block->unk10 & FUNC_8019A72C_UNK10_FLAG_1) {
                    func_8019B884(D_801C5B3C->unk8C.vz, ((func_8019A72C_view *)D_801C5B20)->unk94, to, side);
                    x = D_801C5B3C->unk94.vx - to[0].vx;
                    y = D_801C5B3C->unk94.vy - to[0].vy;
                    z = D_801C5B3C->unk94.vz - to[0].vz;
                    for (i = 0; i < FUNC_8019A72C_POINTS; i++) {
                        to[i].vx += x;
                        to[i].vy += y;
                        to[i].vz += z;
                    }
                } else {
                    func_8019B884(D_801C5B3C->unk8C.vz, D_801C5B3C->unk8C.vx, to, side);
                    x = to[0].vx;
                    D_801C5B3C->unk94.vx = x;
                    D_801C5B3C->unk50[3].word = x << 16;
                    y = to[0].vy;
                    D_801C5B3C->unk94.vy = y;
                    D_801C5B3C->unk50[4].word = y << 16;
                    z = to[0].vz;
                    D_801C5B3C->unk94.vz = z;
                    D_801C5B3C->unk50[5].word = z << 16;
                    x = target->unk94.vx - x;
                    y = target->unk94.vy - y;
                    z = target->unk94.vz - z;
                    if (target->unk8C.vy >= SquareRoot0(x * x + y * y + z * z)) {
                        D_801C5B3C->unk4A |= 1;
                    } else {
                        D_801C5B3C->unk4A &= 0xFFFE;
                    }
                }
            }
        }
    }

    block = (func_8019A72C_unkBC *)D_801C5B3C->unkB8[1].word;
    if (block->unk10 & FUNC_8019A72C_UNK10_FLAG_1) {
        width = D_801C5B3C->unk8C.vy;
    } else {
        width = target->unk8C.vx;
    }
    view = (func_8019A72C_view *)D_801C5B20;
    view->unk90 = width << 4;
    target = view->unk9C;
    inner = target->unk94.vx | (target->unk94.vy << 8) | (target->unk94.vz << 16) | FUNC_8019A72C_UNKCC_FLAG_2000000;
    outer = target->unk8C.vx | (target->unk8C.vy << 8) | (target->unk8C.vz << 16) | FUNC_8019A72C_UNKCC_FLAG_2000000;
    colours = (func_8019A72C_colour *)(D_801C5B28->unk74.ptr + 0x100);
    view->unk84 = colours;
    view->unkF0 = block->unkA;
    view->unkF4 = block->unkC;
    view->unkF8 = block->unk2;
    func_8019BA40(inner, outer, (CVECTOR *)colours);
    func_801931E4();
    from = ((func_8019A72C_unkBC *)D_801C5B3C->unkB8[1].word)->unk20[(u32)block->unk0 % block->unk2];
    prim = (func_8019A72C_prim *)D_801C5B28->unk7C;
    ((func_8019A72C_view *)D_801C5B20)->unk6C = from;
    verts = (func_8019A72C_vertex *)D_801C5B28->unk74.ptr;
    for (i = 0; i < FUNC_8019A72C_POINTS; i++, from++, verts++) {
        view = (func_8019A72C_view *)D_801C5B20;
        verts->unk4.word = RotTransPers(from, &verts->unk0, &view->unkFC, &view->unkFC);
    }
    view = (func_8019A72C_view *)D_801C5B20;
    view->unk7C = 0;
    view->unk60 = (D_801C5B3C->unkCC & FUNC_8019A72C_UNKCC_FLAG_2000000) | FUNC_8019A72C_VALUE_38000000;
    view->unk64 = D_801C5B3C->unk8C.pad | FUNC_8019A72C_VALUE_E1000000;
    view->unk88 = block->unk4;
    colours = view->unk84;
    count = block->unkE;
    if (count != 0) {
        colours += count;
        view->unk88 = block->unk4 - count;
    }
    while (1) {
        view = (func_8019A72C_view *)D_801C5B20;
        step = view->unk7C + 1;
        view->unk7C = step;
        if (view->unk88 < step) {
            break;
        }
        from = ((func_8019A72C_unkBC *)D_801C5B3C->unkB8[1].word)->unk20[(block->unk0 - step) % block->unk2];
        view->unk68 = from;
        // The two halves of the buffer take turns as the near and the far ring.
        verts = (func_8019A72C_vertex *)D_801C5B28->unk74.ptr;
        if (step & 1) {
            view->unk74 = verts;
            view->unk70 = verts + 16;
            verts += 16;
        } else {
            view->unk70 = verts;
            view->unk74 = verts + 16;
        }
        for (i = 0; i < FUNC_8019A72C_POINTS; i++, from++, verts++) {
            gte_func_801A459C(from);
            gte_rtps();
            gte_stsxy(&verts->unk0);
            gte_stsz(&a);
            verts->unk4.half = a;
        }
        view = (func_8019A72C_view *)D_801C5B20;
        ends[0] = view->unk74;
        ends[1] = view->unk70;
        // Points 1 to 4 and 5 to 8 are two crosses around point 0: each has two outer faces and two inner ones.
        for (i = 0; i < FUNC_8019A72C_SIDES; i++) {
            view = (func_8019A72C_view *)D_801C5B20;
            a = i + 1;
            setlen(prim, 10);
            prim->unk8 = 0;
            prim->unk4 = view->unk64;
            if (i & 2) {
                b = 0;
                prim->unkC = colours[0].unk4;
                prim->unk14 = colours[0].unk0;
                prim->unk1C = colours[1].unk4;
                prim->unk24 = colours[1].unk0;
            } else {
                b = i + 3;
                prim->unkC = view->unk60;
                x = colours[0].unk4;
                prim->unk1C = 0;
                prim->unk14 = x;
                prim->unk24 = colours[1].unk4;
            }
            prim->unk10 = ends[0][a].unk0;
            prim->unk18 = ends[0][b].unk0;
            prim->unk20 = ends[1][a].unk0;
            prim->unk28 = ends[1][b].unk0;
            func_8019B5BC(ends[0][a].unk4.half + ends[0][b].unk4.half + ends[1][a].unk4.half + ends[1][b].unk4.half, &prim->tag);
            prim++;
        }
        colours++;
    }
    D_801C5B28->unk7C = (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019A72C);
#endif

#ifdef NON_MATCHING
void func_8019B5BC(s32 arg0, u32 *arg1) {
    addPrim(&D_801C5B24->unk4C[arg0 / 4 >> 4], arg1);
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019B5BC);
#endif

void func_8019B620(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    s32 x = arg1->vx;
    s32 targetX = arg0->vx;
    s32 z = arg1->vz;
    s32 targetZ = arg0->vz;
    s32 y = arg1->vy;
    s32 targetY = arg0->vy;
    D_801C5B20_Struct *scratch;
    SVECTOR *delta;
    SVECTOR *pos;
    s32 step;
    s32 angle;

    arg2[0].pad = func_8019B760(arg1[0].pad, func_801921F4(x, z, targetX, targetZ), D_801C5B3C->unk8C.vy);
    arg2[1].pad = func_8019B760(arg1[1].pad, func_801921F4(y, z, targetY, targetZ), D_801C5B3C->unk8C.vy);
    scratch = D_801C5B20;
    delta = &((func_8019F060_view *)scratch)->unkC0[1].parts.unk0;
    pos = &scratch->unkF0.sv;
    step = (rsin(arg2[1].pad) << 12) >> 12;
    delta->vy = step;
    pos->vy = step + y;
    angle = arg2[0].pad;
    step = (rcos(angle) << 12) >> 12;
    delta->vz = step;
    pos->vz = step + z;
    step = (rsin(angle) << 12) >> 12;
    delta->vx = step;
    pos->vx = step + x;
}

static s32 func_8019B760(s32 arg0, s32 arg1, s32 arg2) {
    s32 target;

    arg1 &= 0xFFF;
    arg0 &= 0xFFF;
    target = arg1;
    if (target < arg0) {
        target += 0x1000;
    }
    if (target - arg0 >= 0x800) {
        target = arg1;
        arg0 = (arg0 - arg2) & 0xFFF;
        if (target < arg0) {
            target += 0x1000;
        }
        if (target - arg0 < 0x800) {
            arg0 = target;
        }
    } else {
        target = arg1;
        arg0 = (arg0 + arg2) & 0xFFF;
        if (target < arg0) {
            target += 0x1000;
        }
        if (target - arg0 >= 0x800) {
            arg0 = target;
        }
    }
    return arg0 & 0xFFF;
}

s32 func_8019B7F0(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    // The match needs these three locals for the squares too; with separate ones, the registers differ.
    s32 x1 = arg1->vx;
    s32 y1 = arg1->vy;
    s32 z1 = arg1->vz;
    s32 x0 = arg0->vx;
    s32 y0 = arg0->vy;
    s32 z0 = arg0->vz;
    s32 dx = x0 - x1;
    s32 dy = y0 - y1;
    s32 dz = z0 - z1;
    D_801C5B20_Struct *scratch = D_801C5B20;
    SVECTOR *pos = &scratch->unkF0.sv;
    SVECTOR *delta;

    pos->vx = x0;
    pos->vy = y0;
    pos->vz = z0;
    delta = &((func_8019F060_view *)scratch)->unkC0[1].parts.unk0;
    delta->vx = dx;
    delta->vy = dy;
    delta->vz = dz;
    x1 = dx * dx;
    y1 = dy * dy;
    z1 = dz * dz;
    return SquareRoot0(x1 + y1 + z1);
}

void func_8019B884(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3) {
    func_8019B884_view *view = (func_8019B884_view *)&D_801C5B20;
    D_801C5B20_Struct *scratch = view->unk0;
    s16 pad0 = arg2[0].pad;
    s16 pad1 = arg2[1].pad;
    s32 half;
    SVECTOR *sv = &scratch->unkF0.sv;

    if (arg3 != 0) {
        // Written as a ones' complement plus one because a minus sign compiles to negu, not the original's nor and
        // addiu.
        arg0 = ~arg0 + 1;
    }
    sv->vx = 0;
    sv->vy = 0;
    sv->vz = -arg1;
    RotTransSV(sv, &arg2[0], &scratch->unkF0.vec.pad);
    sv->vx = arg0;
    sv->vy = 0;
    sv->vz = -arg1;
    RotTransSV(sv, &arg2[1], &view->unk0->unkF0.vec.pad);
    sv->vx = -arg0;
    RotTransSV(sv, &arg2[2], &view->unk0->unkF0.vec.pad);
    half = arg0 * 0x600 / 0x1000;
    sv->vx = half;
    RotTransSV(sv, &arg2[3], &view->unk0->unkF0.vec.pad);
    sv->vx = -half;
    RotTransSV(sv, &arg2[4], &view->unk0->unkF0.vec.pad);
    sv->vx = 0;
    sv->vy = arg0;
    sv->vz = -arg1;
    RotTransSV(sv, &arg2[5], &view->unk0->unkF0.vec.pad);
    sv->vy = -arg0;
    RotTransSV(sv, &arg2[6], &view->unk0->unkF0.vec.pad);
    sv->vy = half;
    RotTransSV(sv, &arg2[7], &view->unk0->unkF0.vec.pad);
    sv->vy = -half;
    RotTransSV(sv, &arg2[8], &view->unk0->unkF0.vec.pad);
    arg2[0].pad = pad0;
    arg2[1].pad = pad1;
}

#ifdef NON_MATCHING
void func_8019BA40(u32 arg0, u32 arg1, CVECTOR *arg2) {
    CVECTOR *from;
    SVECTOR colour;
    u32 code = FUNC_8019BA40_CODE_G4 << 24;
    s32 count;
    s32 weight;
    s32 step;
    u32 inner;
    u32 outer;

    // The original loads the colour register straight from a register, for which the SDK has no macro.
    gte_ldrgb(&code);
    D_801C5B20->unkD0.words[4] = (arg0 & FUNC_8019BA40_MASK_2FFFFFF) | FUNC_8019BA40_VALUE_38000000;
    D_801C5B20->unkD0.words[5] = (arg1 & FUNC_8019BA40_MASK_2FFFFFF) | FUNC_8019BA40_VALUE_38000000;
    from = (CVECTOR *)&D_801C5B20->unkD0.words[4];
    count = D_801C5B20->unkF0.vec.vx;
    if (count != 0) {
        step = ONE / count;
        weight = 0;
        for (; count > 0; count--) {
            gte_lddp(weight);
            colour.vx = from[0].r;
            colour.vy = from[0].g;
            colour.vz = from[0].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[0].r = colour.vx;
            arg2[0].g = colour.vy;
            arg2[0].b = colour.vz;
            arg2[0].cd = FUNC_8019BA40_CODE_G4;
            gte_lddp(weight);
            colour.vx = from[1].r;
            colour.vy = from[1].g;
            colour.vz = from[1].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[1].r = colour.vx;
            arg2[1].g = colour.vy;
            arg2[1].b = colour.vz;
            arg2[1].cd = FUNC_8019BA40_CODE_G4;
            arg2 += 2;
            weight += step;
        }
    }
    count = D_801C5B20->unkF0.vec.vy - D_801C5B20->unkF0.vec.vx;
    inner = D_801C5B20->unkD0.words[4];
    outer = D_801C5B20->unkD0.words[5];
    for (; count > 0; count--) {
        *(u32 *)&arg2[0] = inner;
        *(u32 *)&arg2[1] = outer;
        arg2 += 2;
    }
    count = D_801C5B20->unkF0.vec.vz - D_801C5B20->unkF0.vec.vy;
    if (count != 0) {
        weight = ONE;
        step = ONE / count;
        for (; count > 0; count--) {
            gte_lddp(weight);
            colour.vx = from[0].r;
            colour.vy = from[0].g;
            colour.vz = from[0].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[0].r = colour.vx;
            arg2[0].g = colour.vy;
            arg2[0].b = colour.vz;
            arg2[0].cd = FUNC_8019BA40_CODE_G4;
            gte_lddp(weight);
            colour.vx = from[1].r;
            colour.vy = from[1].g;
            colour.vz = from[1].b;
            gte_ldsv(&colour);
            gte_gpf1();
            gte_stsv(&colour);
            arg2[1].r = colour.vx;
            arg2[1].g = colour.vy;
            arg2[1].b = colour.vz;
            arg2[1].cd = FUNC_8019BA40_CODE_G4;
            arg2 += 2;
            weight -= step;
        }
    }
    for (count = D_801C5B20->unkF0.vec.vz; count > 0; count--) {
        *(u32 *)&arg2[0] = FUNC_8019BA40_CODE_G4 << 24;
        *(u32 *)&arg2[1] = FUNC_8019BA40_CODE_G4 << 24;
        arg2 += 2;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019BA40);
#endif

void func_8019BCE8(void) {
    DR_STP *stp = (DR_STP *)D_801C5B28->unk7C;
    DR_MOVE *move;
    DRAWENV *env = &D_800FA508[D_800E3F78];
    s32 x;
    s32 y;
    s32 i;

    SetDrawStp(stp, 0);
    AddPrim(&D_801C5B24->unk4C[1], stp);
    move = (DR_MOVE *)(stp + 1);
    x = D_801C5B20->unkF0.fields.unk0.word;
    y = D_801C5B20->unkF0.fields.unk4;
    D_801C5B20->unkF0.rects.unk8.rect.x = env->clip.x;
    D_801C5B20->unkF0.rects.unk8.rect.y = env->clip.y;
    D_801C5B20->unkF0.rects.unk8.words[1] = (224 << 16) | 64;
    for (i = 0; i < 5; i++) {
        SetDrawMove(move, &D_801C5B20->unkF0.rects.unk8.rect, x, y);
        x += 64;
        AddPrim(&D_801C5B24->unk4C[1], move);
        move++;
        D_801C5B20->unkF0.rects.unk8.words[0] += 64;
    }
    stp = (DR_STP *)move;
    SetDrawStp(stp, 1);
    AddPrim(&D_801C5B24->unk4C[1], stp);
    stp++;
    D_801C5B28->unk7C = (s32)stp;
}

#ifdef NON_MATCHING
void func_8019BE50(void) {
    func_8019BE50_scratch *scratch = (func_8019BE50_scratch *)D_801C5B20;
    s16 *position = D_801C5B3C->unkB8[0].ptr;
    POLY_FT4 *poly;
    s32 y;
    s32 i;

    scratch->unk90 = position[0];
    scratch->unk94 = position[1];
    if (D_801C5B3C->unkB8[3].word == 0) {
        D_801C5B3C->unkB8[3].word = -1;
    } else {
        poly = (POLY_FT4 *)D_801C5B28->unk7C;
        scratch->unk80 = ((scratch->unk90 & FUNC_8019BE50_MASK_3C0) >> 6) | ((position[1] & FUNC_8019BE50_FLAG_100) >> 4) | D_801C5B3C->unk8C.pad | FUNC_8019BE50_TPAGE_FLAG_100;
        scratch->unk84 = D_801C5B3C->unkCC | FUNC_8019BE50_CODE_FT4;
        scratch->unk60 = D_801C5B3C->unk94.vx;
        scratch->unk64 = D_801C5B3C->unk94.vy;
        for (i = 0; i < 5; i++) {
            setlen(poly, 9);
            *(s32 *)&poly->r0 = scratch->unk84;
            poly->tpage = scratch->unk80;
            poly->x0 = poly->x2 = scratch->unk60 + i * 64;
            poly->x1 = poly->x3 = scratch->unk60 + 64 + i * 64;
            poly->y0 = poly->y1 = scratch->unk64;
            y = scratch->unk64 + 224;
            setUV4(poly, 0, 0, 64, 0, 0, 224, 64, 224);
            poly->y2 = poly->y3 = y;
            AddPrim(&D_801C5B24->unk4C[2], poly);
            scratch->unk80++;
            poly++;
        }
        D_801C5B28->unk7C = (s32)poly;
    }
    D_801C5B20->unkF0.fields.unk0.word = scratch->unk90;
    D_801C5B20->unkF0.fields.unk4 = scratch->unk94;
    func_8019BCE8();
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019BE50);
#endif

void func_8019C040(void) {
}

void func_8019C048(void) {
}

void func_8019C050(void) {
    D_801C5B3C_Struct_UnkB8_Struct *args;
    D_801C5B28_Struct_Unk74_Env *env;
    DRAWENV *source;
    DR_ENV *prim;
    s32 *dst;
    s32 *src;

    if (D_801C5B3C->unkB8[1].drEnvPtr == NULL) {
        D_801C5B3C->unkB8[1].drEnvPtr = func_80191664(FUNC_8019C050_COUNT * sizeof(*D_801C5B3C->unkB8[1].drEnvPtr));
    }
    args = D_801C5B3C->unkB8[0].structPtr;
    env = D_801C5B28->unk74.envPtr;
    source = &D_800FA508[(D_800E3F78 + 1) & 1];
    // Only the first seven words of the DRAWENV are copied. Indexing them breaks the match.
    dst = env->words;
    src = (s32 *)source;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    *dst++ = *src++;
    // source still has this value, but the match needs it set again from src.
    source = (DRAWENV *)(src - D_801C5B28_STRUCT_UNK74_ENV_WORDS_COUNT);
    prim = D_801C5B3C->unkB8[1].drEnvPtr[D_801C5B24->unk40.bytes[1]];
    env->env.clip.x = env->env.ofs[0] = args->unk2;
    env->env.clip.y = env->env.ofs[1] = args->unk4;
    env->env.clip.w = args->unk6;
    env->env.clip.h = FUNC_8019C050_HEIGHT;
    env->halves[11] = FUNC_8019C050_VALUE_101;
    env->words[6] = 1;
    SetDrawEnv(&prim[0], &env->env);
    SetDrawEnv(&prim[1], source);
    AddPrim(&D_801C5B24->unk4C[(args->unk0 >> 2) & FUNC_8019C050_MASK_FFF], &prim[1]);
    AddPrim(&D_801C5B24->unk4C[FUNC_8019C050_INDEX], &prim[0]);
}

void func_8019C1EC(void) {
    s32 i;
    s32 j;
    s32 *xy;
    POLY_FT4 *poly;
    s32 tpage;
    DISPENV *disp;

    disp = &D_800FA5C0[(D_800E3F78 + 1) & 1];
    j = disp->disp.x;
    i = disp->disp.y;
    ((func_8019C1EC_scratch *)D_801C5B20)->unk80 = ((j & FUNC_8019C1EC_MASK_3C0) >> 6) | ((i & FUNC_8019C1EC_FLAG_100) >> 4) | D_801C5B3C->unk8C.pad | FUNC_8019C1EC_FLAG_100;
    ((func_8019C1EC_scratch *)D_801C5B20)->unk84 = D_801C5B3C->unkCC | FUNC_8019C1EC_CODE_FT4;
    func_80192AA8();
    xy = D_801C5B28->unk74.wordPtr;
    D_801C5B20->unkC0.sv.vy = -112;
    D_801C5B20->unkC0.sv.vz = 0;
    for (i = 0; i < 5; i++) {
        D_801C5B20->unkC0.sv.vx = -160;
        for (j = 0; j < 6; j++) {
            RotTransPers(&D_801C5B20->unkC0.sv, xy, &D_801C5B20->unkF0.vec.pad, &D_801C5B20->unkF0.vec.pad);
            xy++;
            D_801C5B20->unkC0.sv.vx += 64;
        }
        D_801C5B20->unkC0.sv.vy += 56;
    }
    poly = (POLY_FT4 *)D_801C5B28->unk7C;
    xy = D_801C5B28->unk74.wordPtr;
    for (i = 0; i < 4; i++) {
        tpage = ((func_8019C1EC_scratch *)D_801C5B20)->unk80;
        for (j = 0; j < 5; j++) {
            setPrimLen(poly, 9);
            *(s32 *)&poly->r0 = ((func_8019C1EC_scratch *)D_801C5B20)->unk84;
            poly->tpage = tpage;
            *(s32 *)&poly->x0 = xy[0];
            *(s32 *)&poly->x1 = xy[1];
            *(s32 *)&poly->x2 = xy[6];
            *(s32 *)&poly->x3 = xy[7];
            poly->u0 = poly->u2 = 0;
            poly->u1 = poly->u3 = 64;
            poly->v0 = poly->v1 = i * 56;
            poly->v2 = poly->v3 = i * 56 + 56;
            AddPrim(D_801C5B24->unk4C, poly);
            poly++;
            xy++;
            tpage++;
        }
        xy++;
    }
    D_801C5B28->unk7C = (s32)poly;
}

void func_8019C454(void) {
}

void func_8019C45C(void) {
}

void func_8019C464(void) {
    D_801C5B3C->unk18.bytes[0] = 0;
    D_801C5B3C->unk48 = 0;
    func_801911E8(4);
    D_801C5B40++;
}

#ifdef NON_MATCHING
void func_8019C4A8(void) {
    POLY_F4 *poly;
    DR_MODE *mode;
    s32 depth = 0;
    s32 red;
    s32 green;
    s32 blue;
    u32 colour;

    if (D_801C5B3C->unkDE & 0x60) {
        depth = D_801C5B3C->unkB8[2].word;
    }
    ((func_8019C9DC_view *)D_801C5B20)->unkF0.word = getTPage(0, 1, 0, 0);
    red = D_801C5B3C->unk94.vx;
    green = D_801C5B3C->unk94.vy;
    blue = D_801C5B3C->unk94.vz;
    if (red < 0) {
        red = -red;
        ((func_8019C9DC_view *)D_801C5B20)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (red > 255) {
        red = 255;
    }
    if (green < 0) {
        green = -green;
        ((func_8019C9DC_view *)D_801C5B20)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (green > 255) {
        green = 255;
    }
    if (blue < 0) {
        blue = -blue;
        ((func_8019C9DC_view *)D_801C5B20)->unkF0.word = getTPage(0, 2, 0, 0);
    }
    if (blue > 255) {
        blue = 255;
    }
    poly = (POLY_F4 *)D_801C5B28->unk7C;
    setlen(poly, 5);
    colour = red | (green << 8) | (blue << 16);
    if (colour == 0) {
        return;
    }
    *(u32 *)&poly->r0 = colour | 0x2A000000;
    setXYWH(poly, 0, 0, 320, 256);
    addPrim(&D_801C5B24->unk4C[depth], poly);
    mode = (DR_MODE *)((POLY_F4 *)PSX_LINK_ADDR(poly) + 1);
    SetDrawMode(mode, 0, 0, ((func_8019C9DC_view *)D_801C5B20)->unkF0.word, NULL);
    addPrim(&D_801C5B24->unk4C[0], mode);
    D_801C5B28->unk7C = (s32)(mode + 1);
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C4A8);
#endif

void func_8019C6B0(void) {
}

void func_8019C6B8(void) {
}

void func_8019C6C0(void) {
}

void func_8019C6C8(void) {
}

void func_8019C6D0(void) {
    D_801C5B20->unk48 = 0;
    D_801C5B20->unk44.word = 0;
    D_801C5B20->unk40 = 0;
    D_801C5B20->unk4C = D_801C5B3C->unkB8[1].ptr;
    func_801929FC();
    func_8019C9DC(NULL);
}

void func_8019C718(void) {
    D_801C5B20->unk4C = D_801C5B3C->unkB8[1].ptr;
    D_801C5B20->unk48 = 0;
    D_801C5B20->unk44.word = 0;
    D_801C5B20->unk40 = 0;
    func_80192AA8();
    func_8019C9DC(NULL);
}

void func_8019C760(void) {
    s16 *dest;

    D_801C5B20->unk4C = D_801C5B3C->unkB8[1].ptr;
    D_801C5B20->unk48 = 0;
    D_801C5B20->unk44.word = 0;
    D_801C5B20->unk40 = 0;
    func_80192D48();
    dest = D_801C5B20->unk20.half;
    dest[0] = D_801C5B3C->unk94.vx;
    dest[1] = D_801C5B3C->unk94.vy;
    dest[2] = D_801C5B3C->unk94.vz;
    dest[3] = D_801C5B3C->unkB8[2].half[1];
    func_8019C9DC(dest);
}

void func_8019C7E8(void) {
    MATRIX *matrix;
    D_801C5B20_Struct *unk5C;

    SetRotMatrix(&D_801C5CCC[0].mtx);
    SetTransMatrix(&D_801C5CCC[0].mtx);
    gte_ldv0(&D_801C5B3C->unk94);
    gte_rt();
    gte_mvlvtr();
    matrix = &D_801C5B20->unk20.mtx;
    RotMatrix(&D_801C5B3C->unk8C, matrix);
    MulMatrix2(&D_801C5CCC[0].mtx, matrix);
    SetRotMatrix(matrix);
    unk5C = D_801C5B20;
    unk5C->unk40 = unk5C->unk44.word = unk5C->unk48 = D_801C5B3C->unkB8[0].word;
    unk5C->unk4C = D_801C5B3C->unkB8[1].ptr;
    func_8019C9DC(NULL);
}

void func_8019C8CC(void) {
    D_801C5B3C_Struct *src = D_801C5B3C;
    SVECTOR *rotation = &D_801C5B20->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_80192F80(&src->unk94, rotation, src->unk8C.vz * 16, 0);
    D_801C5B20->unk48 = 0;
    D_801C5B20->unk44.word = 0;
    D_801C5B20->unk40 = 0;
    D_801C5B20->unk4C = D_801C5B3C->unkB8[1].ptr;
    func_8019C9DC(NULL);
}

void func_8019C954(void) {
    D_801C5B3C_Struct *src = D_801C5B3C;
    SVECTOR *rotation = &D_801C5B20->unk90.sv;

    rotation->vx = src->unk8C.vx;
    rotation->vy = src->unk8C.vy;
    rotation->vz = 0;
    func_80192F80(&src->unk94, rotation, src->unk8C.vz * 16, 3);
    D_801C5B20->unk48 = 0;
    D_801C5B20->unk44.word = 0;
    D_801C5B20->unk40 = 0;
    D_801C5B20->unk4C = D_801C5B3C->unkB8[1].ptr;
    func_8019C9DC(NULL);
}

#ifdef NON_MATCHING
void func_8019C9DC(s16 *arg0) {
    func_8019C9DC_view *view = (func_8019C9DC_view *)D_801C5B20;
    func_8019C9DC_mesh *mesh;
    func_8019C9DC_mesh *mesh0;
    func_8019C9DC_mesh *mesh1;
    func_8019C9DC_vertex *out;
    D_801C5B3C_Struct *entry;
    SVECTOR *source;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *cues;
    SVECTOR *result;
    SVECTOR vert;
    s16 *part;
    s32 count;
    s32 depth;
    s32 flags;
    s32 type;
    s32 mode;
    s32 bias;
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;

    view->unk60 = (void *)D_801C5B28->unk7C;
    view->unk50 = D_801C5B3C->unk8C.pad | 0xE1000200;
    view->unk54 = D_801C5B3C->unk94.pad;
    view->unk84 = D_801C5B3C->unkCC & FUNC_80191818_MASK_2FFFFFF;
    view->unk8C = view->unk84 & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000;
    view->unk5C = D_801C5B24->unk4C;
    view->unk90 = D_801C5B3C->unkDE;
    view->unk94 = D_801C5B3C->unkB8[2].half[0];
    view->unk98 = (u16)D_801C5B3C->unk9E;
    mesh = (func_8019C9DC_mesh *)D_801C5B3C->unkD8;
    view->unk68 = mesh;
    view->unk6C = GET_OFFSET(void, mesh, mesh->unk8);
    view->unk74 = GET_OFFSET(SVECTOR, mesh, mesh->unk14);
    view->unk78 = GET_OFFSET(SVECTOR, mesh, mesh->unk1C);
    view->unk7C = (func_8019C9DC_vertex *)D_801C5B28->unk74.word;
    view->unk80 = (SVECTOR *)&view->unk7C[mesh->unk18];
    view->unk88 = &view->unk80[mesh->unk20];
    if (view->unk4C != NULL) {
        part = view->unk4C;
        entry = func_8019123C(part[0]);
        mesh0 = (func_8019C9DC_mesh *)func_8019175C(part[1]);
        mesh1 = (func_8019C9DC_mesh *)func_8019175C(part[2]);
        view = (func_8019C9DC_view *)D_801C5B20;
        view->unkE0.vx = entry->unk94.vx;
        view->unkE0.vy = entry->unk94.vy;
        view->unkE0.vz = entry->unk94.vz;
        flags = mesh0->unk0 & mesh1->unk0;
        if (flags & 0x2) {
            view->unk74 = (SVECTOR *)view->unk7C;
            view->unkF0.from = GET_OFFSET(SVECTOR, mesh0, mesh0->unk14);
            view->unkF4 = GET_OFFSET(SVECTOR, mesh1, mesh1->unk14);
            view->unkF8 = mesh0->unk18;
            from = view->unkF0.from;
            to = view->unkF4;
            result = (SVECTOR *)view->unk7C;
            count = view->unkF8;
            do {
                result->vx = ((s16)view->unkE0.vx * (to->vx - from->vx) >> 8) + from->vx;
                result->vy = ((s16)view->unkE0.vy * (to->vy - from->vy) >> 8) + from->vy;
                result->vz = ((s16)view->unkE0.vz * (to->vz - from->vz) >> 8) + from->vz;
                from++;
                to++;
                result++;
            } while (--count > 0);
        }
        if (flags & 0x4) {
            result = view->unk80;
            view->unk78 = result;
            from = GET_OFFSET(SVECTOR, mesh0, mesh0->unk1C);
            to = GET_OFFSET(SVECTOR, mesh1, mesh1->unk1C);
            for (count = mesh0->unk20; count > 0; count--, from++, to++, result++) {
                result->vx = from->vx + (to->vx - from->vx) * view->unkE0.vx / 256;
                result->vy = from->vy + (to->vy - from->vy) * view->unkE0.vy / 256;
                result->vz = from->vz + (to->vz - from->vz) * view->unkE0.vz / 256;
            }
        }
    }
    if (arg0 != NULL && (arg0[3] & 0xC)) {
        view = (func_8019C9DC_view *)D_801C5B20;
        result = (SVECTOR *)view->unk7C;
        source = view->unk74;
        view->unk74 = result;
        // Every y is held at arg0[1] or above it, or at arg0[1] or below it.
        for (count = view->unk68->unk18; count > 0; count--, source++, result++) {
            if (arg0[3] & 0x8 ? arg0[1] < source->vy : source->vy < arg0[1]) {
                result->vy = arg0[1];
            } else {
                result->vy = source->vy;
            }
            result->vx = source->vx;
            result->vz = source->vz;
        }
    }
    view = (func_8019C9DC_view *)D_801C5B20;
    source = view->unk74;
    out = view->unk7C;
    cues = view->unk88;
    count = view->unk68->unk18;
    mode = view->unk90 & 0x60;
    bias = view->unk94;
    scaleX = view->unk40;
    scaleY = view->unk44;
    scaleZ = view->unk48;
    if ((scaleX | scaleY | scaleZ) == 0) {
        if (!(D_801C5B3C->unk4C & 0x2)) {
            do {
                vert = *source++;
                vert.pad = 0;
                gte_ldv0(&vert);
                gte_rtps();
                gte_stsxy(&out->unk0);
                gte_stsz(&depth);
                gte_stdp(cues);
                gte_stflg(&flags);
                if (mode) {
                    if (mode & 0x20) {
                        depth = bias;
                    } else {
                        depth = (depth >> 2) + bias;
                    }
                } else {
                    depth >>= 2;
                }
                out->unk4.word = flags << 4;
                out->unk4.half.unk0 = depth;
                out++;
                cues++;
            } while (--count > 0);
        } else {
            do {
                vert = *source++;
                vert.pad = 0;
                gte_ldv0(&vert);
                gte_rtps();
                gte_stsxy(&out->unk0);
                gte_stdp(cues);
                flags = 0;
                if ((s16)out->unk0 < 0) {
                    flags |= 0x8;
                } else if ((s16)out->unk0 >= 320) {
                    flags |= 0x2;
                }
                if (out->unk0 >> 16 < 0) {
                    flags |= 0x4;
                } else if (out->unk0 >> 16 >= 224) {
                    flags |= 0x1;
                }
                out->unk4.half.unk2 = flags;
                gte_stsz(&depth);
                if (mode) {
                    if (mode & 0x20) {
                        depth = bias;
                    } else {
                        depth = (depth >> 2) + bias;
                    }
                } else {
                    depth >>= 2;
                }
                out->unk4.half.unk0 = depth;
                out++;
                cues++;
            } while (--count > 0);
        }
    } else {
        do {
            vert.vx = source->vx * scaleX >> 12;
            vert.vy = source->vy * scaleY >> 12;
            *(s32 *)&vert.vz = source->vz * scaleZ >> 12;
            source++;
            gte_ldv0(&vert);
            gte_rtps();
            gte_stsxy(&out->unk0);
            gte_stsz(&depth);
            gte_stdp(cues);
            gte_stflg(&flags);
            if (mode) {
                if (mode & 0x20) {
                    depth = bias;
                } else {
                    depth = (depth >> 2) + bias;
                }
            } else {
                depth >>= 2;
            }
            // the original keeps this where the x scale was, so every later vertex uses it as its scale
            scaleX = flags << 4;
            out->unk4.word = scaleX;
            out->unk4.half.unk0 = depth;
            out++;
            cues++;
        } while (--count > 0);
    }
    if (D_801C5B3C->unkE1 != 0) {
        view->unkF0.word = (view->unk84 & 0xFF000000) | 0x808080;
        gte_ldrgb(&view->unkF0.word);
        result = view->unk80;
        source = view->unk78;
        count = view->unk68->unk20;
        do {
            gte_ldv0(source);
            gte_nccs();
            gte_strgb(result);
            source++;
            result++;
        } while (--count > 0);
    }
    while (1) {
        view = (func_8019C9DC_view *)D_801C5B20;
        part = view->unk6C;
        if (part[1] == -1) {
            break;
        }
        type = part[0];
        view->unk70 = part[1];
        view->unk6C = part + 2;
        view->unk58 = (u8 *)view->unk6C + D_801A8ECC[type] * view->unk70;
        if (D_801C5B3C->unk4C & 0x2) {
            type += 20;
        }
        if (D_801C5B3C->unk4C & 0x4) {
            type += 40;
        }
        D_801A8DDC[type]();
        view = (func_8019C9DC_view *)D_801C5B20;
        view->unk6C = view->unk58;
    }
    D_801C5B28->unk7C = (s32)view->unk60;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C9DC);
#endif

void func_8019D298(void) {
}

void func_8019D2A0(void) {
}

void func_8019D2A8(void) {
}

void func_8019D2B0(void) {
}

void func_8019D2B8(void) {
}

void func_8019D2C0(void) {
}

#ifdef NON_MATCHING
void func_8019D2C8(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[3];
    func_8019D2C8_record *record;
    func_8019D2C8_prim *poly;
    u32 *ot;
    s32 xy[3];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    u32 page;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unk4[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk14 = xy[1];
        poly->unk18 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 6);
        poly->unk8 = 0;
        colour = record->unk0 | 0x20000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        page = view->unk50;
        gte_strgb(&poly->unkC);
        poly->unk4 = page;
        addPrim(ot, poly);
        poly = (func_8019D2C8_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D2C8);
#endif

#ifdef NON_MATCHING
void func_8019D45C(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[3];
    func_8019D45C_record *record;
    func_8019D45C_prim *poly;
    u32 *ot;
    s32 xy[3];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unkC[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk18 = xy[1];
        poly->unk20 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 8);
        poly->unk4 = view->unk50;
        poly->unk8 = 0;
        colour = record->unk0[0] | 0x30000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->unkC);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->unk14);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->unk1C);
        addPrim(ot, poly);
        poly = (func_8019D45C_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D45C);
#endif

#ifdef NON_MATCHING
void func_8019D620(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[3];
    func_8019D620_record *record;
    POLY_FT3 *poly;
    u32 *ot;
    s32 xy[3];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    s32 offset;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unkA[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &table[(depth & 0x3FFC) >> 2];
        setlen(poly, 7);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk12;
        uv0 = record->unk4[0];
        poly->clut = record->unk10 + clut;
        offset = view->unk98;
        uv1 = record->unk4[1];
        uv2 = record->unk4[2];
        *(u16 *)&poly->u0 = uv0 + offset;
        *(u16 *)&poly->u1 = uv1 + offset;
        *(u16 *)&poly->u2 = uv2 + offset;
        colour = record->unk0 | 0x24000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->r0);
        addPrim(ot, poly);
        poly = (POLY_FT3 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D620);
#endif

#ifdef NON_MATCHING
void func_8019D7F4(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[3];
    func_8019D7F4_record *record;
    POLY_GT3 *poly;
    u32 *ot;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 3; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unk12[i]);
        }
        *(s32 *)&poly->x0 = verts[0]->unk0;
        *(s32 *)&poly->x1 = verts[1]->unk0;
        *(s32 *)&poly->x2 = verts[2]->unk0;
        if (!bothSides) {
            gte_ldsxy3(verts[0]->unk0, verts[1]->unk0, verts[2]->unk0);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = ((verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word) & 0xFFFF) / 3;
        ot = &view->unk5C[(depth & 0x3FFC) >> 2];
        setlen(poly, 9);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk1A;
        uv0 = record->unkC[0];
        poly->clut = record->unk18 + clut;
        *(u16 *)&poly->u0 = uv0;
        uv1 = record->unkC[1];
        uv2 = record->unkC[2];
        *(u16 *)&poly->u1 = uv1;
        *(u16 *)&poly->u2 = uv2;
        colour = record->unk0[0] | 0x34000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->r0);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->r1);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->r2);
        addPrim(ot, poly);
        poly = (POLY_GT3 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D7F4);
#endif

void func_8019D9E8(void) {
}

void func_8019D9F0(void) {
}

void func_8019D9F8(void) {
}

void func_8019DA00(void) {
}

void func_8019DA08(void) {
}

void func_8019DA10(void) {
}

#ifdef NON_MATCHING
void func_8019DA18(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[4];
    func_8019DA18_record *record;
    func_8019DA18_prim *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unk4[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk14 = xy[1];
        poly->unk18 = xy[2];
        poly->unk1C = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 7);
        poly->unk8 = 0;
        colour = record->unk0 | 0x28000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->unkC);
        poly->unk4 = view->unk50;
        addPrim(ot, poly);
        poly = (func_8019DA18_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DA18);
#endif

#ifdef NON_MATCHING
void func_8019DBB0(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[4];
    func_8019DBB0_record *record;
    func_8019DBB0_prim *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    u32 page;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unk10[i]);
            xy[i] = verts[i]->unk0;
        }
        poly->unk10 = xy[0];
        poly->unk18 = xy[1];
        poly->unk20 = xy[2];
        poly->unk28 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 10);
        poly->unk8 = 0;
        colour = record->unk0[0] | 0x38000000 | view->unk8C;
        gte_ldrgb(&colour);
        page = view->unk50;
        gte_nccs();
        poly->unk4 = page;
        gte_strgb(&poly->unkC);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->unk14);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->unk1C);
        gte_ldrgb(&record->unk0[3]);
        gte_nccs();
        gte_strgb(&poly->unk24);
        addPrim(ot, poly);
        poly = (func_8019DBB0_prim *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DBB0);
#endif

#ifdef NON_MATCHING
void func_8019DD90(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[4];
    func_8019DD90_record *record;
    POLY_FT4 *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    s32 offset;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unkC[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        *(s32 *)&poly->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 9);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk16;
        uv0 = record->unk4[0];
        poly->clut = record->unk14 + clut;
        offset = view->unk98;
        uv1 = record->unk4[1];
        uv2 = record->unk4[2];
        uv3 = record->unk4[3];
        *(u16 *)&poly->u0 = uv0 + offset;
        *(u16 *)&poly->u1 = uv1 + offset;
        *(u16 *)&poly->u2 = uv2 + offset;
        *(u16 *)&poly->u3 = uv3 + offset;
        colour = record->unk0 | 0x2C000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        addPrim(ot, poly);
        poly = (POLY_FT4 *)PSX_LINK_ADDR(poly);
        gte_strgb(&poly->r0);
        poly++;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DD90);
#endif

#ifdef NON_MATCHING
void func_8019DF74(void) {
    func_8019C9DC_view *view;
    func_8019C9DC_vertex *verts[4];
    func_8019DF74_record *record;
    POLY_GT4 *poly;
    u32 *ot;
    s32 xy[4];
    u32 *table;
    s32 bothSides;
    s32 count;
    s32 clip;
    s32 flags;
    s32 depth;
    u32 colour;
    s32 clut;
    s32 offset;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    s32 i;

    func_8019E1D8(((func_8019C9DC_view *)D_801C5B20)->unk84);
    view = (func_8019C9DC_view *)D_801C5B20;
    poly = view->unk60;
    record = view->unk6C;
    count = view->unk70;
    table = view->unk5C;
    bothSides = view->unk90 & FUNC_8019C9DC_UNK90_FLAG_10;
    do {
        // The indices are byte offsets into the vertices.
        for (i = 0; i < 4; i++) {
            verts[i] = GET_OFFSET(func_8019C9DC_vertex, view->unk7C, record->unk18[i]);
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly->x0 = xy[0];
        *(s32 *)&poly->x1 = xy[1];
        *(s32 *)&poly->x2 = xy[2];
        *(s32 *)&poly->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        flags = verts[0]->unk4.word | verts[1]->unk4.word | verts[2]->unk4.word | verts[3]->unk4.word;
        if ((flags >> 16) & FUNC_8019C9DC_CLIP_MASK) {
            continue;
        }
        depth = verts[0]->unk4.word + verts[1]->unk4.word + verts[2]->unk4.word + verts[3]->unk4.word;
        ot = &table[((depth >> 2) & 0x3FFC) >> 2];
        setlen(poly, 12);
        clut = view->unk54;
        poly->tpage = view->unk50 | record->unk22;
        uv0 = record->unk10[0];
        poly->clut = record->unk20 + clut;
        offset = view->unk98;
        uv1 = record->unk10[1];
        uv2 = record->unk10[2];
        uv3 = record->unk10[3];
        *(u16 *)&poly->u0 = uv0 + offset;
        *(u16 *)&poly->u1 = uv1 + offset;
        *(u16 *)&poly->u2 = uv2 + offset;
        *(u16 *)&poly->u3 = uv3 + offset;
        colour = record->unk0[0] | 0x3C000000 | view->unk8C;
        gte_ldrgb(&colour);
        gte_nccs();
        gte_strgb(&poly->r0);
        gte_ldrgb(&record->unk0[1]);
        gte_nccs();
        gte_strgb(&poly->r1);
        gte_ldrgb(&record->unk0[2]);
        gte_nccs();
        gte_strgb(&poly->r2);
        gte_ldrgb(&record->unk0[3]);
        gte_nccs();
        gte_strgb(&poly->r3);
        addPrim(ot, poly);
        poly = (POLY_GT4 *)PSX_LINK_ADDR(poly) + 1;
    } while (record++, --count > 0);
    view->unk60 = poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DF74);
#endif

void func_8019E1A0(void) {
}

void func_8019E1A8(void) {
}

void func_8019E1B0(void) {
}

void func_8019E1B8(void) {
}

void func_8019E1C0(void) {
}

void func_8019E1C8(void) {
}

void func_8019E1D0(void) {
}

void func_8019E1D8(u32 arg0) {
    func_8019F060_view *view = (func_8019F060_view *)D_801C5B20;
    func_8019F060_view *vectorView; // reusing view for the last block swaps two registers and breaks the match

    view->unkC0[1].wordArray[0] = ONE;
    view->unkC0[1].wordArray[1] = ONE << 16;
    view->unkC0[1].wordArray[2] = 0;
    view->unkC0[1].wordArray[3] = ONE;
    view->unkC0[1].wordArray[4] = 0;
    SetLightMatrix(&view->unkC0[1].mtx);
    view = (func_8019F060_view *)D_801C5B20;
    view->unkC0[1].wordArray[0] = (arg0 & 0xFF) << 5;
    view->unkC0[1].wordArray[1] = (arg0 & 0xFF00) << 13;
    view->unkC0[1].wordArray[3] = ((arg0 >> 16) & 0xFF) << 5;
    SetColorMatrix(&view->unkC0[1].mtx);
    SetBackColor(0, 0, 0);
    vectorView = (func_8019F060_view *)D_801C5B20;
    vectorView->unkC0[1].wordArray[0] = (ONE << 16) | ONE;
    vectorView->unkC0[1].wordArray[1] = ONE;
    gte_ldv0(&vectorView->unkC0[1]);
}

void func_8019E298(void) {
}

void func_8019E2A0(void) {
}

void func_8019E2A8(void) {
}

void func_8019E2B0(void) {
}

#ifdef NON_MATCHING
void func_8019E2B8(void) {
    func_8019E2B8_block *block;
    func_8019E2B8_entry *entry;
    func_800BB368_out *point;
    TILE_1 *tile;
    u32 *ot;
    s16 *args;
    s32 count;
    s32 value;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;
    s32 x;
    s32 y;
    s32 z;
    s32 spread;

    if (D_801C5B3C->unkB8[1].blockPtr3 == NULL) {
        args = D_801C5B3C->unkB8[0].ptr;
        count = args[0];
        block = func_80191664(count * sizeof(func_8019E2B8_entry) | sizeof(func_8019E2B8_block));
        D_801C5B3C->unkB8[1].blockPtr3 = block;
        block->unk2 = count;
        color = D_801C5B3C->unkCC;
        red = color & 0xFF;
        green = (color & 0xFF00) >> 8;
        blue = ((u32)color >> 16) & 0xFF;
        entry = block->unk4;
        x = args[1];
        y = args[2];
        z = args[3];
        spread = args[4];
        D_801C5B20->unkF0.vec.vx = args[5];
        for (; count > 0; count--) {
            entry->unk0.pad = 0;
            entry->unkC.half = 0;
            entry->unk0.vx = func_801916D4(x);
            entry->unk0.vy = func_801916D4(y);
            entry->unk0.vz = func_801916D4(z);
            value = func_801916D4(spread) + red;
            value |= (func_801916D4(spread) + green) << 8;
            value |= (func_801916D4(spread) + blue) << 16;
            entry->unk8 = value | FUNC_8019E2B8_CODE_68000000;
            if (func_8019172C(256) < D_801C5B20->unkF0.vec.vx) {
                entry->unk0.pad |= FUNC_8019E2B8_FLAG_1;
                value = func_801916D4(64);
                if (value > 0) {
                    entry->unkC.bytes[0] = value;
                } else {
                    entry->unkC.bytes[1] = ~value;
                }
            }
            entry++;
        }
    }
    block = D_801C5B3C->unkB8[1].blockPtr3;
    entry = block->unk4;
    D_801C5B20->unk60.svPtr = &entry->unk0;
    block->unk0++;
    value = (u16)D_801C5B3C->unkB8[2].half[0];
    if (value == 0) {
        D_801C5B20->unk64.word = 0;
    } else {
        D_801C5B20->unk64.word = (s32)GET_OFFSET(u32, D_801C5B24->unk4C, (value & FUNC_8019E2B8_MASK_3FFC));
    }
    func_801929FC();
    point = D_801C5B28->unk74.structPtr;
    for (count = block->unk2; count > 0; count--) {
        gte_ldv0(&entry->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0);
        gte_stszotz(&point->unk4);
        entry++;
        point++;
    }
    count = block->unk2;
    entry = (func_8019E2B8_entry *)D_801C5B20->unk60.svPtr;
    tile = (TILE_1 *)D_801C5B28->unk7C;
    point = D_801C5B28->unk74.structPtr;
    for (; count > 0; count--) {
        if (entry->unk0.pad & FUNC_8019E2B8_FLAG_1) {
            if (entry->unkC.bytes[0] == 0) {
                value = --entry->unkC.bytes[1];
                if (value <= 0) {
                    entry->unkC.bytes[0] = func_8019172C(64);
                    entry->unkC.bytes[1] = 0;
                }
                goto next;
            }
            value = --entry->unkC.bytes[0];
            if (value <= 0) {
                entry->unkC.bytes[1] = func_8019172C(64);
                entry->unkC.bytes[0] = 0;
            }
        }
        setlen(tile, 2);
        *(s32 *)&tile->r0 = entry->unk8;
        *(s32 *)&tile->x0 = point->unk0;
        ot = (u32 *)D_801C5B20->unk64.word;
        if (ot == NULL) {
            ot = &D_801C5B24->unk4C[(s16)point->unk4 >> 2];
        }
        AddPrim(ot, tile);
        tile++;
    next:
        entry++;
        point++;
    }
    D_801C5B28->unk7C = (s32)tile;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019E2B8);
#endif

void func_8019E654(void) {
}

void func_8019E65C(void) {
}

void func_8019E664(void) {
}

void func_8019E66C(void) {
}

void func_8019E674(void) {
}

#ifdef NON_MATCHING
void func_8019E67C(void) {
    D_801C5B3C_Struct_UnkB8_Struct2 *file;
    func_8019E67C_prim prim;
    D_801C5B3C_Struct_UnkBC_Struct3_Unk10 *entry;
    D_801C5B3C_Struct *src;
    u32 *ot;
    s32 x;
    s32 y;
    func_8019E67C_source source;
    s32 z;
    s32 value;
    s32 radius;
    s32 angle;

    if (D_801C5B3C->unkB8[1].unkBCPtr3 == NULL) {
        file = D_801C5B3C->unkB8[0].unkB8Ptr2;
        value = file->unk4;
        prim.block = func_80191664(value * sizeof(D_801C5B3C_Struct_UnkBC_Struct3_Unk10) +
                                   sizeof(D_801C5B3C_Struct_UnkBC_Struct3));
        D_801C5B3C->unkB8[1].unkBCPtr3 = prim.block;
        entry = prim.block->unk10;
        for (; value > 0; value--) {
            entry->unk18 = -1;
            entry++;
        }
        prim.block->unk2 = 0;
        prim.block->unk4 = GET_OFFSET(s32, file, file->unk0);
    }
    file = D_801C5B3C->unkB8[0].unkB8Ptr2;
    prim.block = D_801C5B3C->unkB8[1].unkBCPtr3;
    src = func_8019123C(file->unk6);
    x = src->unk8C.vx;
    y = src->unk8C.vy;
    z = src->unk8C.vz;
    D_801C5B20->unkA0.svs[0].vx = file->unkA[0] * x / 256;
    D_801C5B20->unkA0.svs[0].vy = file->unk12[0] * y / 256;
    D_801C5B20->unkA0.svs[0].vz = file->unk1A[0] * z / 256;
    D_801C5B20->unkA0.svs[1].vx = file->unkA[1] * x / 256;
    D_801C5B20->unkA0.svs[1].vy = file->unk12[1] * y / 256;
    D_801C5B20->unkA0.svs[1].vz = file->unk1A[1] * z / 256;
    D_801C5B20->unkA0.svs[2].vx = file->unkA[2] * x / 256;
    D_801C5B20->unkA0.svs[2].vy = file->unk12[2] * y / 256;
    D_801C5B20->unkA0.svs[2].vz = file->unk1A[2] * z / 256;
    D_801C5B20->unkA0.svs[3].vx = file->unkA[3] * x / 256;
    D_801C5B20->unkA0.svs[3].vy = file->unk12[3] * y / 256;
    D_801C5B20->unkA0.svs[3].vz = file->unk1A[3] * z / 256;
    ((func_8019E67C_view *)D_801C5B20)->unkE0 = prim.block->unk10;
    x = src->unk94.vx;
    y = file->unk4;
    z = prim.block->unk2;
    for (; x > 0; x--) {
        value = z % y;
        value *= sizeof(D_801C5B3C_Struct_UnkBC_Struct3_Unk10);
        entry = GET_OFFSET(D_801C5B3C_Struct_UnkBC_Struct3_Unk10, ((func_8019E67C_view *)D_801C5B20)->unkE0, value);
        entry->unk0 = (D_801C5B3C->unk94.vx + func_801916D4(D_801C5B3C->unk8C.vx)) << 8;
        entry->unk4 = (D_801C5B3C->unk94.vy + func_801916D4(D_801C5B3C->unk8C.vy)) << 8;
        entry->unk8 = (D_801C5B3C->unk94.vz + func_801916D4(D_801C5B3C->unk8C.vz)) << 8;
        entry->unkC = D_801C5B20->unkA0.svs[0].vx + func_801916D4(D_801C5B20->unkA0.svs[1].vx);
        entry->unkE = D_801C5B20->unkA0.svs[2].vx + func_801916D4(D_801C5B20->unkA0.svs[3].vx);
        entry->unk10 = D_801C5B20->unkA0.svs[0].vy + func_801916D4(D_801C5B20->unkA0.svs[1].vy);
        entry->unk12 = D_801C5B20->unkA0.svs[2].vy + func_801916D4(D_801C5B20->unkA0.svs[3].vy);
        entry->unk14 = D_801C5B20->unkA0.svs[0].vz + func_801916D4(D_801C5B20->unkA0.svs[1].vz);
        entry->unk16 = D_801C5B20->unkA0.svs[2].vz + func_801916D4(D_801C5B20->unkA0.svs[3].vz);
        entry->unk18 = file->unk8;
        z++;
    }
    prim.block->unk2 = z;
    value = D_801C5B3C->unkB8[2].half[0];
    if (value == 0) {
        D_801C5B20->unk64.word = 0;
    } else {
        D_801C5B20->unk64.word = (value & FUNC_8019E67C_MASK_3FFC) + (s32)D_801C5B24->unk4C;
    }
    source.matrix = func_80191414(D_801C5B3C->unk9C);
    SetRotMatrix(&source.matrix->mtx);
    SetTransMatrix(&source.matrix->mtx);
    ((func_8019E67C_view *)D_801C5B20)->unkE4 = prim.block->unk4;
    entry = ((func_8019E67C_view *)D_801C5B20)->unkE0;
    prim.tile = (TILE_1 *)D_801C5B28->unk7C;
    for (x = file->unk4; x > 0; x--) {
        if (!(entry->unk18 & D_801C5B3C_STRUCT_UNKBC_STRUCT3_UNK18_FLAG_80)) {
            source.point = &D_801C5B20->unkF0.sv;
            entry->unkC += entry->unkE;
            entry->unk0 += entry->unkC << 4;
            entry->unk10 += entry->unk12;
            entry->unk4 += entry->unk10 << 4;
            entry->unk14 += entry->unk16;
            entry->unk8 += entry->unk14 << 4;
            if (file->unk2 == 0) {
                source.point->vx = entry->unk0 >> 8;
                source.point->vy = entry->unk4 >> 8;
                source.point->vz = entry->unk8 >> 8;
            }
            if (file->unk2 == 1) {
                radius = entry->unk0 >> 8;
                source.point->vy = entry->unk4 >> 8;
                angle = (entry->unk8 >> 8) << 4;
                source.point->vx = D_801C5B3C->unk94.vx + (radius * rsin(angle) >> 12);
                source.point->vz = D_801C5B3C->unk94.vz + (radius * rcos(angle) >> 12);
            }
            setlen(prim.tile, 2);
            source.words = ((func_8019E67C_view *)D_801C5B20)->unkE4;
            source.words += entry->unk18;
            value = *source.words;
            *(s32 *)&prim.tile->r0 = value | FUNC_8019E67C_VALUE_6A000000;
            z = RotTransPers(&D_801C5B20->unkF0.sv, (s32 *)&prim.tile->x0, &D_801C5B20->unkF0.fields.unkC.word,
                                 &D_801C5B20->unkF0.fields.unkC.word);
            ot = (u32 *)D_801C5B20->unk64.word;
            if (ot == NULL) {
                z = (z >> 2) * sizeof(u32);
                AddPrim(GET_OFFSET(u32, D_801C5B24->unk4C, z), prim.tile);
            } else {
                AddPrim(ot, prim.tile);
            }
            prim.tile++;
            entry->unk18--;
        }
        entry++;
    }
    D_801C5B28->unk7C = (s32)prim.tile;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019E67C);
#endif

void func_8019EDD4(void) {
}

void func_8019EDDC(void) {
}

void func_8019EDE4(void) {
}

void func_8019EDEC(void) {
}

void func_8019EDF4(void) {
    D_801C668C_Struct *matrices = D_801C668C; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801C5B3C->unkDE & D_801C5B3C_STRUCT_UNKDE_MASK_3].mtx);
}

void func_8019EE30(void) {
    D_801C668C_Struct *src = D_801C668C;
    D_801C668C_Struct *dst;
    s32 i;

    // The match needs the index added in its own statement; &matrices[...] as in func_8019EDF4 reorders the loads.
    src += D_801C5B3C->unkDE & D_801C5B3C_STRUCT_UNKDE_MASK_3;
    dst = &D_801C5B20->unkD0;
    /**
     * Copies the rotation a word at a time, without the translation. The match needs i to count bytes:
     * indexing an s32 array, in a union or through s32 pointers, makes gcc walk two pointers instead.
     */
    for (i = 0; i < FUNC_8019EE30_SIZE; i += sizeof(s32)) {
        *(s32 *)&dst->bytes[i] = *(s32 *)&src->bytes[i];
    }
    D_801C5B20->unkF0.vec.vx = D_801C5B20->unkF0.vec.vy = D_801C5B20->unkF0.vec.vz = D_801C5B3C->unkB8[0].word << 4;
    ScaleMatrix(&dst->mtx, &D_801C5B20->unkF0.vec);
    SetRotMatrix(&dst->mtx);
}

void func_8019EED8(void) {
}

void func_8019EEE0(void) {
}

void func_8019EEE8(void) {
}

void func_8019EEF0(void) {
    func_8019F060_view *view = (func_8019F060_view *)D_801C5B20;
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);
    D_801C5B20_Struct_Unk20 *unkC0 = &view->unkC0[0];
    // Using view here breaks the match: D_801C5B20 has to be read again after the call.
    MATRIX *matrix = &((func_8019F060_view *)D_801C5B20)->unkC0[1].mtx;

    unkC0->parts.unk10.vx = D_801C5B3C->unk8C.vx << 4;
    unkC0->parts.unk10.vy = D_801C5B3C->unk8C.vy << 4;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0x400;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801C5B3C->unk8C.vz;
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_8019EFAC(void) {
    D_801C5B20_Struct *unk5C = D_801C5B20;
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B3C->unk9C);
    D_801C5B20_Struct_Unk20 *unk20 = &unk5C->unk20;
    MATRIX *matrix;

    unk20->parts.unk10.vx = D_801C5B3C->unk8C.vx << 4;
    unk20->parts.unk10.vy = D_801C5B3C->unk8C.vx << 4;
    unk20->parts.unk10.vz = ONE;
    unk20->parts.unk0.vx = 0;
    unk20->parts.unk0.vy = D_801C5B3C->unk8C.vy;
    unk20->parts.unk0.vz = D_801C5B3C->unk8C.vz;
    matrix = func_801914A0(&unk20->parts.unk0, 1);
    MulMatrix2(&entry->mtx, matrix);
    ScaleMatrix(matrix, &unk20->parts.unk10);
    SetRotMatrix(matrix);
}

void func_8019F060(void) {
    func_8019F060_view *view = (func_8019F060_view *)D_801C5B20;
    D_801C5B20_Struct_Unk20 *unkC0 = &view->unkC0[0];
    MATRIX *matrix;
    // Holds the matrix pointer too: the match needs one variable for the scale values and the pointer.
    s32 value;

    value = D_801C5B3C->unk8C.vx << 4;
    unkC0->parts.unk10.vx = value;
    value = D_801C5B3C->unk8C.vy << 4;
    unkC0->parts.unk10.vy = value;
    unkC0->parts.unk10.vz = ONE;
    unkC0->parts.unk0.vx = 0;
    unkC0->parts.unk0.vy = 0;
    unkC0->parts.unk0.vz = D_801C5B3C->unk8C.vz;
    matrix = &view->unkC0[1].mtx;
    value = (s32)&D_801C668C[D_801C5B3C->unkDE & D_801C5B3C_STRUCT_UNKDE_MASK_3];
    RotMatrix(&unkC0->parts.unk0, matrix);
    MulMatrix2((MATRIX *)value, matrix);
    ScaleMatrix(matrix, &unkC0->parts.unk10);
    SetRotMatrix(matrix);
}

void func_8019F118(void) {
    D_801C5B3C_Struct_UnkD0 *entry;
    D_801C5CCC_Struct *matrix;
    s32 value; // The match needs one variable for all of its values, the D_801A8EE0 index too.

    if (D_801C5B24->unk45 == 0) {
        value = D_801C5B3C->unkCA;
        if (value >= 0) {
            D_801C5B3C->unkDC -= value;
            if (D_801C5B3C->unkDC <= 0) {
                entry = D_801C5B3C->unkD0;
                value = entry->unk0;
                D_801C5B3C->unkD8 = GET_OFFSET(s32, D_801C5B3C->unkE4, value);
                D_801C5B3C->unkDC += entry->unk4;
                value = entry->unk6;
                if (value != 0) {
                    if (value == 1) {
                        D_801C5B3C->unk1C = 0;
                        func_8019114C(D_801C5B24->unk42);
                        D_801C5B20->unk0--;
                        return;
                    }
                    if (value == 2) {
                        entry = D_801C5B3C->unkD4 - 1;
                    }
                }
                D_801C5B3C->unkD0 = entry + 1;
            }
        }
    }
    matrix = func_80191414(D_801C5B3C->unk9C);
    SetRotMatrix(&matrix->mtx);
    SetTransMatrix(&matrix->mtx);
    gte_ldv0(&D_801C5B3C->unk94);
    gte_rt();
    gte_mvlvtr();
    value = D_801C5B3C->unk1E;
    D_801A8EE0[value]();
    D_801C5B20->unk90.words.unk0 = D_801C5B3C->unkD8;
    D_801C5B20->unk90.words.unk4 = D_801C5B3C->unk8C.pad;
    D_801C5B20->unk90.words.unk8 = D_801C5B3C->unkCC;
    D_801C5B20->unk90.words.unkC = D_801C5B3C->unk94.pad;
    func_8019F2F4();
}

#ifdef NON_MATCHING
void func_8019F2F4(void) {
    func_8019F2F4_view *view = (func_8019F2F4_view *)D_801C5B20;
    SVECTOR *corners = view->unkE0.corners;
    s32 *words = D_801C5B20->unk90.words.unk0;
    POLY_FT4 *poly = (POLY_FT4 *)D_801C5B28->unk7C;
    // The original writes the colours and texture coordinates through a pointer of its own.
    POLY_FT4 *attributes = poly;
    func_8019F2F4_record *record;
    s32 count;
    s32 colour;
    s32 width;
    s32 height;
    s32 scaled;
    s32 left;
    s32 top;
    s32 depth;
    s32 tpage;

    count = *words++;
    record = (func_8019F2F4_record *)words;
    corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
    // The original's loop ends on 0, so a count below 0 wouldn't stop it either.
    for (; count != 0; count--, record++) {
        if (record->unk10 == 128 || (D_801C5B3C->unkDE & 0x8)) {
            colour = D_801C5B20->unk90.words.unk8;
        } else {
            colour = (record->unk10 << 16) | (record->unk10 << 8) | record->unk10;
            colour |= D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000;
        }
        *(s32 *)&attributes->r0 = colour | 0x2C000000;
        attributes->clut = record->unkE;
        width = record->unkC & 0xFF;
        height = record->unkC & 0xFF00;
        *(u16 *)&attributes->u0 = record->unkA;
        *(u16 *)&attributes->u1 = record->unkA + width;
        *(u16 *)&attributes->u2 = record->unkA + height;
        *(u16 *)&attributes->u3 = record->unkA + width + height;
        width *= 16;
        scaled = record->unk4 * width / ONE;
        left = record->unk0 + width / 2 - scaled / 2;
        corners[1].vx = corners[3].vx = left + scaled;
        corners[0].vx = corners[2].vx = left;
        height = (height >> 8) * 16;
        scaled = record->unk6 * height / ONE;
        top = record->unk2 + height / 2 - scaled / 2;
        corners[2].vy = corners[3].vy = top + scaled;
        corners[0].vy = corners[1].vy = top;
        corners[0].vz = corners[1].vz = corners[2].vz = corners[3].vz = 0;
        gte_ldv3(&corners[0], &corners[1], &corners[2]);
        gte_rtpt();
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        gte_avsz3();
        gte_stotz(&view->unkE0.depths[0]);
        gte_ldv0(&corners[3]);
        gte_rtps();
        gte_stsxy(&poly->x3);
        gte_stszotz(&view->unkE0.depths[1]);
        depth = (view->unkE0.depths[0] + view->unkE0.depths[1]) / 2 >> 2;
        addPrim(&D_801C5B24->unk4C[depth], poly);
        poly = (POLY_FT4 *)PSX_LINK_ADDR(poly);
        tpage = D_801C5B3C->unkDE & 0x4 ? D_801C5B20->unk90.words.unk4 : record->unk12;
        attributes->tpage = tpage;
        if ((tpage & 0x60) == getTPage(0, 1, 0, 0)) {
            setlen(poly, 9);
            poly++;
            attributes++;
        } else {
            // A draw mode command follows in the same packet.
            setlen(poly, 10);
            *(u32 *)(poly + 1) = _get_mode(0, 1, getTPage(0, 1, 0, 0));
            poly = (POLY_FT4 *)((u32 *)(poly + 1) + 1);
            attributes = (POLY_FT4 *)((u32 *)(attributes + 1) + 1);
        }
    }
    D_801C5B28->unk7C = (s32)poly;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019F2F4);
#endif

void func_8019F658(void) {
}

void func_8019F660(void) {
}

void func_8019F668(void) {
    s32 count = D_801C5B40[1];
    D_801C5B3C_Struct_UnkB8_Struct *block;
    D_801C5B20_Struct_Unk44 *record;

    block = func_80191664(count * sizeof(D_801C5B20_Struct_Unk44) + sizeof(D_801C5B3C_Struct_UnkB8_Struct));
    D_801C5B3C->unkB8[0].structPtr = block;
    block->unk0 = count;
    block->unk2 = 0;
    block->unk4 = 0;
    block->unk6 = 0;
    record = block->unk10;
    // The match needs the count going down and the pointer walk.
    for (; count > 0; record++, count--) {
        record->unk0 = 0;
        record->unk8 = NULL;
        record->unk30 = NULL;
        record->unk4 = NULL;
    }
    func_801911E8(6);
    D_801C5B40 += 2;
}

void func_8019F714(void) {
    D_801C5B3C_Struct *source;
    D_801C5B3C_Struct_UnkB8_Struct *block;
    D_801C5B20_Struct_Unk44 *record;
    D_801C5B20_Struct_Unk44_Words *words;
    s32 index; // The match needs this reused as the byte counter of the loop that clears words.
    s32 value; // The match needs one variable for both of the script's halfwords.
    s32 color;

    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_1000) {
        value = D_801C5B40[1];
        source = func_8019123C(value);
        if (source == D_801C5B28->unk90) {
            goto end; // Repeating the last statement here and returning breaks the match.
        }
        D_801C5B40++;
    } else {
        source = D_801C5B3C;
    }
    block = source->unkB8[0].structPtr;
    index = block->unk2;
    block->unk2 = index + 1;
    index %= block->unk0;
    block->unk8 = source->unk18.bytes[0];
    // The match needs the byte offset added first; indexing unk10 adds the header size to the index instead.
    record = GET_OFFSET(D_801C5B3C_Struct_UnkB8_Struct, block, index * sizeof(D_801C5B20_Struct_Unk44))->unk10;
    record->unk0 = 1;
    record->unk2 = 0;
    value = D_801C5B40[1];
    record->unk4 = GET_OFFSET(s16, D_801C5B40, value);
    D_801C5B20->unk20.words.unk18 = 0;
    D_801C5B20->unk20.words.unk1C = 0;
    // The match needs index to count bytes; indexing the words makes gcc count down by one instead of four.
    words = &record->unk10.wordArrays.unk10;
    for (index = 0; index < (s32)sizeof(*words); index += sizeof(s32)) {
        *(s32 *)&words->bytes[index] = 0;
    }
    record->unk10.words.unk4.words[0] = D_801C5B3C->unk94.vx << 8;
    record->unk10.words.unk4.words[1] = D_801C5B3C->unk94.vy << 8;
    record->unk10.words.unk4.words[2] = D_801C5B3C->unk94.vz << 8;
    record->unk40 = source->unk8C.pad;
    record->unk48 = source->unk94.pad;
    // The match needs unkCC read in its own statement, before the two stores.
    color = source->unkCC;
    record->unk3C.word = 0;
    record->unk37 = 1;
    record->unk38.word =
        color & (D_801C5B3C_STRUCT_UNKCC_FLAG_2000000 | D_801C5B3C_STRUCT_UNKCC_MASK_FFFFFF);
end:
    D_801C5B40 += 2;
}

void func_8019F8CC(void) {
    D_801C5B3C_Struct_UnkB8_Struct *block;
    D_801C5B20_Struct_Unk44 *record;
    D_801C5B3C_Struct_UnkD0 *entry;
    D_801C668C_Struct *matrices;
    // Holds two of the record's pointers and the matrix pointer too: the match needs one variable for all of them.
    s32 value;

    D_801C5B24->unk3E = 0;
    D_801C5B20->unk20.words.unk18 = 0;
    D_801C5B20->unk20.words.unk1C = 0;
    D_801C5B20->unk20.words.unk4 = D_801C5B3C->unkC8;
    D_801C5B20->unk20.words.unk8 = D_801C5B3C->unkCA;
    D_801C5B20->unk20.words.unk10 = func_80191414(D_801C5B3C->unk9C);
    block = D_801C5B3C->unkB8[0].structPtr;
    record = block->unk10;
    D_801C5B20->unk44.ptr = record;
    D_801C5B20->unk20.words.unk0 = block->unk0;
    D_801C5B20->unk20.words.unk14 = block->unk8;
    for (; D_801C5B20->unk20.words.unk0 > 0; record++, D_801C5B20->unk44.ptr = record, D_801C5B20->unk20.words.unk0--) {
        D_801C5B20->unk40 = 0;
        value = (s32)record->unk4;
        if (value != 0) {
            D_801C5B40 = (s16 *)value;
            if (D_801C5B24->unk45 != 0) {
                value = (s32)record->unk30;
                if (value == 0) {
                    continue;
                }
                D_801A8F0C[record->unk37]();
            } else {
                value = record->unk2;
                if (value > 0) {
                    value -= D_801C5B20->unk20.words.unk4;
                    record->unk2 = value;
                } else {
                // The match needs the goto; with a do-while gcc loads the address of D_801A8F20 before the loop.
                loop:
                    value = *D_801C5B40;
                    D_801C5B24->unk4A = value;
                    // The match needs the mask in its own statement.
                    value &= D_801C5B24_STRUCT_UNK4A_MASK_FF;
                    D_801A8F20[value]();
                    if (D_801C5B24->unk3E == 0) {
                        goto loop;
                    }
                    value = D_801C5B24->unk3E - D_801C5B20->unk20.words.unk4;
                    record->unk2 += value;
                    D_801C5B24->unk3E = 0;
                    record->unk4 = D_801C5B40;
                }
                value = record->unk10.halfArrays.unk18.halves[0];
                value += record->unk10.halfArrays.unk10.halves[0];
                record->unk10.halfArrays.unk10.halves[0] = value;
                record->unk10.unk0.words[0] += value << 4;
                value = record->unk10.halfArrays.unk18.halves[1];
                value += record->unk10.halfArrays.unk10.halves[1];
                record->unk10.halfArrays.unk10.halves[1] = value;
                record->unk10.unk0.words[1] += value << 4;
                value = record->unk10.halfArrays.unk18.halves[2];
                value += record->unk10.halfArrays.unk10.halves[2];
                record->unk10.halfArrays.unk10.halves[2] = value;
                record->unk10.unk0.words[2] += value << 4;
                value = record->unk10.halfArrays.unk18.halves[3];
                value += record->unk10.halfArrays.unk10.halves[3];
                record->unk10.halfArrays.unk10.halves[3] = value;
                record->unk10.unk0.words[3] += value << 4;
                D_801A8F0C[record->unk37]();
                value = record->unk38.bytes[0] + record->unk3C.bytes[0];
                if (value > 255) {
                    value = 255;
                }
                if (value <= 0) {
                    value = 0;
                }
                record->unk38.bytes[0] = value;
                value = record->unk38.bytes[1] + record->unk3C.bytes[1];
                if (value > 255) {
                    value = 255;
                }
                if (value <= 0) {
                    value = 0;
                }
                record->unk38.bytes[1] = value;
                value = record->unk38.bytes[2] + record->unk3C.bytes[2];
                if (value > 255) {
                    value = 255;
                }
                if (value <= 0) {
                    value = 0;
                }
                record->unk38.bytes[2] = value;
                if (record->unk8 != NULL) {
                    value = record->unk34;
                    if (value > 0) {
                        value -= D_801C5B20->unk20.words.unk8;
                        record->unk34 = value;
                    }
                    if (value <= 0) {
                        entry = record->unk8;
                        value = entry->unk0;
                        record->unk30 = GET_OFFSET(s32, record->unk4C, value);
                        record->unk34 += entry->unk4;
                        value = entry->unk6;
                        if (value == 1) {
                            entry--;
                            record->unk4 = NULL;
                            record->unk30 = NULL;
                        }
                        if (value == 2) {
                            entry = record->unkC - 1;
                        }
                        record->unk8 = entry + 1;
                    }
                }
            }
            if (record->unk30 != NULL) {
                value = (s32)&D_801C5B20->unk20.words.unk10->mtx;
                SetRotMatrix((MATRIX *)value);
                SetTransMatrix((MATRIX *)value);
                gte_ldv0(&D_801C5B20->unkA0.sv);
                gte_rt();
                gte_mvlvtr();
                value = record->unk10.unk0.words[0] >> 4;
                D_801C5B20->unkA0.words[1] = D_801C5B20->unkA0.words[3] = D_801C5B20->unkA0.words[4] = 0;
                D_801C5B20->unkA0.words[0] = D_801C5B20->unkA0.words[2] = value;
                SetRotMatrix(&D_801C5B20->unkA0.mtx);
                if (D_801C5B20->unk40 != 0) {
                    // The match needs this local; without it gcc adds the element's offset to the symbol.
                    matrices = D_801C668C;
                    SetMulRotMatrix(&matrices[1].mtx);
                }
                D_801C5B20->unk90.words.unk0 = record->unk30;
                D_801C5B20->unk90.words.unk4 = record->unk40;
                D_801C5B20->unk90.words.unk8 = record->unk38.word;
                D_801C5B20->unk90.words.unkC = record->unk48;
                func_8019F2F4();
            }
        }
    }
}

void func_8019FD78(void) {
    D_801C5B20_Struct_Unk44 *unk44;

    unk44 = D_801C5B20->unk44.ptr;
    D_801C5B20->unkA0.sv.vx = (unk44->unk10.words.unk4.words[0] >> 8) - D_801C5B20->unk20.words.unk18;
    D_801C5B20->unkA0.sv.vy = unk44->unk10.words.unk4.words[1] >> 8;
    D_801C5B20->unkA0.sv.vz = (unk44->unk10.words.unk4.words[2] >> 8) - D_801C5B20->unk20.words.unk1C;
}

void func_8019FDC8(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    s32 angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    s32 radius = unk44->unk10.words.unk4.words[0] >> 4;
    s32 z = (rcos(angle) * radius) >> 16;
    s32 x = (rsin(angle) * radius) >> 16;

    D_801C5B20->unkA0.sv.vx = unk44->unk42[0] + x - D_801C5B20->unk20.words.unk18;
    D_801C5B20->unkA0.sv.vy = unk44->unk42[1] + (unk44->unk10.words.unk4.words[1] >> 8);
    D_801C5B20->unkA0.sv.vz = unk44->unk42[2] + z - D_801C5B20->unk20.words.unk1C;
}

void func_8019FE8C(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    D_801C5B3C_Struct *entry = func_8019123C(D_801C5B3C->unkB0.parts.unk6);
    s32 angle = (unk44->unk10.words.unk4.words[1] >> 4) & 0xFFF;
    // Holds the z offset first and the radius later: the match needs one variable for both.
    s32 value = (rsin(angle) * entry->unk94.vz) >> 12;
    s32 x;
    s32 y;

    D_801C5B20->unkA0.sv.vz = unk44->unk42[2] + value;
    value = rcos(angle) * entry->unk94.vz;
    angle = (unk44->unk10.words.unk4.words[2] >> 4) & 0xFFF;
    x = (value * entry->unk94.vx / entry->unk94.vz) >> 4;
    x = (rcos(angle) * x) >> 20;
    D_801C5B20->unkA0.sv.vx = unk44->unk42[0] + x - D_801C5B20->unk20.words.unk18;
    y = (value * entry->unk94.vy / entry->unk94.vz) >> 4;
    y = (rsin(angle) * y) >> 20;
    D_801C5B20->unkA0.sv.vy = unk44->unk42[1] + y - D_801C5B20->unk20.words.unk1C;
}

void func_801A0040(void) {
    D_801C5B20_Struct_Unk44 *unk44;

    unk44 = D_801C5B20->unk44.ptr;
    unk44->unk0 = 0;
    D_801C5B40 = NULL;
    D_801C5B24->unk3E = D_801C5B20->unk20.half[2];
    unk44->unk30 = NULL;
    unk44->unk8 = NULL;
}

void func_801A0078(void) {
    D_801C5B24->unk3E = (D_801C5B24->unk4A >> 8) << 7;
    D_801C5B40++;
}

void func_801A00A4(void) {

    D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
}

void func_801A00C4(void) {
    s32 value = D_801C5B24->unk4A >> 8;
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;

    unk44->unk2 += func_801916D4(value) << 7;
    D_801C5B40++;
}

void func_801A0128(void) {
    s16 flags = D_801C5B24->unk4A;
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    // Holds the flag bits first and each source value later: the match needs one variable for both.
    s32 value = flags & (D_801C5B24_STRUCT_UNK4A_FLAG_100 | D_801C5B24_STRUCT_UNK4A_FLAG_200);
    u8 *dst;
    s16 *src;
    s32 size;
    s32 shift;
    s32 i;
    s32 limit;

    if (value == 0) {
        dst = unk44->unk10.unk0.bytes;
        size = sizeof(s32);
        shift = 8;
    } else {
        if (value == D_801C5B24_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_801A0128_COUNT;
    src = &D_801C5B40[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != D_801C5B40_VALUE_7654) {
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] = value << shift;
                } else {
                    *(s16 *)&dst[i] = value << shift;
                }
            }
            src++;
        }
        flags <<= 1;
    }
    D_801C5B40 = src;
}

void func_801A01EC(void) {
    s16 flags = D_801C5B24->unk4A;
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    s32 bits = flags & (D_801C5B24_STRUCT_UNK4A_FLAG_100 | D_801C5B24_STRUCT_UNK4A_FLAG_200);
    u8 *dst;
    s16 *src;
    s32 size;
    s32 shift;
    s32 i;
    s32 limit;
    s32 value;

    if (bits == 0) {
        dst = unk44->unk10.unk0.bytes;
        size = sizeof(s32);
        shift = 8;
    } else {
        if (bits == D_801C5B24_STRUCT_UNK4A_FLAG_100) {
            dst = unk44->unk10.halfArrays.unk10.bytes;
        } else {
            dst = unk44->unk10.halfArrays.unk18.bytes;
        }
        size = sizeof(s16);
        shift = 0;
    }
    // The match needs the limit in a local.
    limit = size * FUNC_801A01EC_COUNT;
    src = &D_801C5B40[1];
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src;
            if (value != 0) {
                value = func_801916D4(value);
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] += value << shift;
                } else {
                    *(s16 *)&dst[i] += value << shift;
                }
            }
            src++;
        }
        flags <<= 1;
    }
    D_801C5B40 = src;
}

void func_801A0324(void) {
    s32 i;
    s16 *src = &D_801C5B40[1];
    u8 *dst = D_801C5B20->unk44.ptr->unk10.unk0.bytes;
    s16 flags = D_801C5B24->unk4A;
    s32 value;

    for (i = 0; i < 16; i += sizeof(s32)) {
        if (flags < 0) {
            value = *src;
            if (value != D_801C5B40_VALUE_7654) {
                *(s32 *)&dst[i] += value << 8;
            }
            src++;
        }
        flags <<= 1;
    }
    D_801C5B40 = src;
}

void func_801A03A0(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;

    unk44->unk42[0] = 0;
    unk44->unk42[1] = 0;
    unk44->unk42[2] = 0;
    D_801A8F0C[unk44->unk37]();
    unk44->unk42[0] = D_801C5B20->unkA0.sv.vx + D_801C5B20->unk20.words.unk18;
    unk44->unk42[1] = D_801C5B20->unkA0.sv.vy;
    unk44->unk42[2] = D_801C5B20->unkA0.sv.vz + D_801C5B20->unk20.words.unk1C;
    D_801C5B40++;
}

void func_801A0448(void) {
    D_801C5B20->unk44.ptr->unk37 = 2;
    D_801C5B40++;
}

void func_801A0478(void) {
    D_801C5B20->unk44.ptr->unk37 = 3;
    D_801C5B3C->unkB0.parts.unk6 = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A04B0(void) {
    s32 value = D_801C5B24->unk4A;
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    D_801C5B3C_Struct_UnkD0 *record;
    s32 *table;
    // The match needs this local; without it gcc drops the mask.
    s32 low = (value & 0xFF) - 7;

    unk44->unk4A = low;
    // The match needs the pointer to pass through the local that holds the parameter and the offset.
    value = (s32)func_801917C8(value >> 8);
    record = (D_801C5B3C_Struct_UnkD0 *)value;
    // The match needs the table read before the stores.
    table = D_801C5B20->unkF0.fields.unkC.wordPtr;
    unk44->unk8 = record;
    unk44->unkC = record;
    unk44->unk4C = table;
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, D_801C5B20->unkF0.fields.unkC.wordPtr, value);
    unk44->unk34 = D_801C5B3C->unkCA;
    D_801C5B40++;
}

void func_801A0550(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    s32 value;

    unk44->unk38.bytes[0] = D_801C5B24->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801C5B40[1];
    unk44->unk38.bytes[1] = value;
    value >>= 8;
    unk44->unk38.bytes[2] = value;
    D_801C5B40 += 2;
}

void func_801A05A4(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    s32 value;

    unk44->unk3C.bytes[0] = D_801C5B24->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801C5B40[1];
    unk44->unk3C.bytes[1] = value;
    value >>= 8;
    unk44->unk3C.bytes[2] = value;
    D_801C5B40 += 2;
}

void func_801A05F8(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    // The match needs the cast; without it gcc loads the value sign-extended.
    D_801C5B3C_Struct *target = func_8019123C((u16)D_801C5B40[1]);

    unk44->unk10.words.unk4.words[2] =
        func_801921F4(unk44->unk10.words.unk4.words[0], unk44->unk10.words.unk4.words[2], target->unk94.vx << 8,
                      target->unk94.vz << 8)
        << 4;
    D_801C5B40 += 2;
}

void func_801A0670(void) {
    s32 value;

    value = func_801916D4(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C5B40[1] < value) {
        D_801C5B40 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C5B40[2];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    }
}

void func_801A06CC(void) {
    s32 value = D_801C5B24->unk4A >> 8;
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    D_801C5B3C_Struct_UnkD0 *record;

    if (value & (D_801C5B24_STRUCT_UNK4A_FLAG_8000 >> 8)) {
        value = func_8019172C(value & (D_801C5B24_STRUCT_UNK4A_MASK_7F00 >> 8));
    }
    record = &unk44->unkC[value];
    unk44->unk8 = record;
    // The match needs the offset in the same local as the index.
    value = record->unk0;
    unk44->unk30 = GET_OFFSET(s32, unk44->unk4C, value);
    unk44->unk34 = record->unk4;
    D_801C5B40++;
}

void func_801A0760(void) {
    D_801C5B20->unk44.ptr->unk34 = 0x7F80;
    D_801C5B40++;
}

void func_801A0788(void) {
    s16 *src = &func_8019123C(D_801C5B40[1])->unk94.vx;
    s32 *dst = D_801C5B20->unk44.ptr->unk10.words.unk4.words;
    s16 flags = D_801C5B24->unk4A << 1;
    s32 i;

    // The match needs flags shifted in the loop header; at the end of the body it lands before the pointer steps.
    for (i = 0; i < FUNC_801A0788_COUNT; i++, flags <<= 1) {
        if (flags < 0 && src[i] != 0) {
            dst[i] += func_801916D4(src[i]) << 8;
        }
    }
    D_801C5B40 += 2;
}

void func_801A0858(void) {
    s32 value = D_801C5B24->unk4A >> 8;
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;

    func_80191B74(value);
    unk44->unk40 = D_801C5B20->unkF0.fields.unkC.word;
    unk44->unk48 = func_80191BEC(value);
    D_801C5B40++;
}

void func_801A08D8(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    D_801C5B3C_Struct *target = func_8019123C(D_801C5B40[1]);
    s16 flags = D_801C5B24->unk4A;
    s16 *src = &target->unk94.vx;
    D_801C5B20_Struct_Unk44_Words *dst;
    s32 i;

    if (flags & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        dst = &unk44->unk10.unk0;
        src = &target->unk8C.vx;
    } else {
        dst = &unk44->unk10.words.unk4;
        flags <<= 1;
    }
    // The match needs i to count bytes; indexing dst->words makes gcc walk two pointers.
    for (i = 0; i < FUNC_801A08D8_SIZE; i += sizeof(s32)) {
        if (flags < 0) {
            *(s32 *)&dst->bytes[i] = *src << 8;
        }
        src++;
        flags <<= 1;
    }
    D_801C5B40 += 2;
}

void func_801A0998(void) {
    D_801C5B20_Struct_Unk44 *unk44 = D_801C5B20->unk44.ptr;
    D_801C5B3C_Struct *target = func_8019123C(D_801C5B40[1]);
    s16 *dst = unk44->unk10.halves.unk12;
    s16 flags = D_801C5B24->unk4A << 1;
    s16 *src = &target->unk94.vx;
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the halfwords makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(unk44->unk10.halves.unk12); i += sizeof(s16)) {
        if (flags < 0) {
            // The match needs the copy through a local; otherwise gcc loads the value zero-extended.
            value = *(s16 *)((u8 *)src + i);
            *(s16 *)((u8 *)dst + i) = value;
        }
        flags <<= 1;
    }
    D_801C5B40 += 2;
}

void func_801A0A2C(void) {
}

void func_801A0A34(void) {
    u8 *list; // The match needs the local; indexing D_801C5BCC directly changes the registers.

    D_801C5B20->unk0 = 0;
    D_801C5B20->unk4 = D_801C5B28->unk7C;
    list = D_801C5BCC;
    while (list[D_801C5B20->unk0] != D_801C5BCC_VALUE_FF) {
        D_801C5B24->unk42 = list[D_801C5B20->unk0];
        // The match needs the byte offset added first, here and for unk38; indexing swaps the operands.
        D_801C5B3C = GET_OFFSET(D_801C5B3C_Struct, D_801C5B28->unk90,
                                D_801C5B24->unk42 * sizeof(D_801C5B3C_Struct));
        D_801C5B24->unk4C = GET_OFFSET(u32, D_801C5B24->unk38,
                                        (D_801C5B3C->unk48 & D_801C5B3C_STRUCT_UNK48_MASK_FFF) * sizeof(u32));
        if (D_801C5B3C->unk4C & D_801C5B3C_STRUCT_UNK4C_FLAG_1) {
            D_801C5B20->unk4 = D_801C5B28->unk7C;
            D_801C5B28->unk7C = D_801C5B28->unkD8.word | D_801C5B28_STRUCT_UNK7C_FLAG_80000000;
            D_801A8F80[D_801C5B3C->unk1C]();
            D_801C5B28->unkD8.word = D_801C5B28->unk7C;
            D_801C5B28->unk7C = D_801C5B20->unk4;
        } else {
            D_801C5B28->unk7C |= D_801C5B28_STRUCT_UNK7C_FLAG_80000000;
            D_801A8F80[D_801C5B3C->unk1C]();
        }
        D_801C5B20->unk0++;
    }
}

void func_801A0BEC(void) {
    D_801C5B40++;
}

void func_801A0C04(void) {

    D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
}

void func_801A0C24(void) {
    s32 index = D_801C5B3C->unk44[D_801C5B24->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801C5B40 + 2;
    s32 value = D_801C5B40[1];

    D_801C5B3C->unk24[D_801C5B24->unk43][index] = next;
    // The offset is in bytes.
    D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
}

void func_801A0C8C(void) {
    s32 index = --D_801C5B3C->unk44[D_801C5B24->unk43];

    D_801C5B40 = D_801C5B3C->unk24[D_801C5B24->unk43][index];
}

void func_801A0CE8(void) {
    s32 value = D_801C5B40[1];

    D_801C5B3C->unk20[D_801C5B24->unk4A >> 14] = value;
    D_801C5B40 += 2;
}

void func_801A0D28(void) {
    D_801C5B40 += 2;
}

void func_801A0D40(void) {
    D_801C5B40 += 2;
}

void func_801A0D58(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801C5B40[1];
    s32 value = D_801C5B40[2];

    D_801C5B30->unk14.bytes[index] = value;
    D_801C5B40 += 3;
}

void func_801A0D8C(void) {
    s32 value = --D_801C5B3C->unk20[D_801C5B24->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801C5B40[1];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    } else {
        D_801C5B40 += 2;
    }
}

void func_801A0DEC(void) {
    s32 index = D_801C5B40[1]; // the compiled code only matches the original with the index read first

    if (--D_801C5B30->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[2]);
    } else {
        D_801C5B40 += 3;
    }
}

void func_801A0E4C(void) {
    D_801C5B3C->unk12 = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A0E70(void) {
    D_801C5B3C->unk12 = D_801C5B40[1] + D_801C5B3C->unk18.bytes[3];
    D_801C5B40 += 2;
}

void func_801A0E9C(void) {
    s32 value;

    value = func_801916D4(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C5B40[1] < value) {
        D_801C5B40 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C5B40[2];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    }
}

void func_801A0EF8(void) {
}

void func_801A0F00(void) {
}

void func_801A0F08(void) {
    u16 value = D_801C5B24->unk4A;

    if (value & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        D_801C5B3C->unk18.bytes[3] = D_801C5B28->unkC0->slot;
    } else if (value & D_801C5B24_STRUCT_UNK4A_FLAG_1000) {
        D_801C5B3C->unk18.bytes[3] = D_801C5B40[1];
        D_801C5B40++;
    } else {
        D_801C5B3C->unk18.bytes[3] = D_801C5B30->unk48[0];
    }
    D_801C5B40++;
}

void func_801A0FB0(void) {
    D_801C5B40++;
}

void func_801A0FC8(void) {
    D_801C5B38->unk6 = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A0FF8(void) {
    D_801C5B3C->unk48 = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A101C(void) {
}

void func_801A1024(void) {
    s32 count;

    func_801911E8(D_801C5B40[1]);
    count = D_801C5B40[2]; // the compiled code only matches the original with the count read before the stores
    D_801C5B3C->unkB8[0].ptr = D_801C5B40 + 3;
    D_801C5B3C->unkB8[1].ptr = NULL;
    D_801C5B3C->unkB8[2].word = 0;
    D_801C5B3C->unkB8[3].word = 0;
    D_801C5B40 += count + 3;
}

void func_801A108C(void) {
    s32 count;

    func_801911E8(D_801C5B40[1]);
    count = D_801C5B40[2]; // the compiled code only matches the original with the count read before the stores
    D_801C5B3C->unkB8[0].ptr = D_801C5B40 + 3;
    D_801C5B3C->unkB8[1].ptr = NULL;
    D_801C5B40 += count + 3;
}

void func_801A10EC(void) {
}

void func_801A10F4(void) {
}

void func_801A10FC(void) {
    EffectAnim *anim = D_801C5B28->unkCC;
    SubEntry *part = anim->parts;
    s32 count = anim->unk010;
    // The match needs one local for the byte searched for, the part's unk3 and the offset, and one for the part's
    // unk0 and unk2; with more, gcc picks other registers.
    s32 value = D_801C5B3C->unk18.bytes[3];
    s32 partValue;

    // The match needs the loop to count down and step the pointer: counting up or indexing the array compiles to
    // different code.
    for (; count > 0; count--, part++) {
        partValue = part->half[0].unk0;
        if (partValue == value) {
            break;
        }
    }
    value = part->half[0].unk3;
    partValue = part->half[0].unk2;
    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801C5B24->unk4A >> 9) {
    case 4:
        if (D_800ED148.entities[D_801C5B3C->unk18.bytes[3]].flagsBackup & BATTLE_ENTITY_FLAG_BIT_13) {
            break;
        }
        goto skip;
    case 3:
        if (value & SUB_ENTRY_HALF_UNK3_FLAG_UNK02) {
            break;
        }
        goto skip;
    case 2:
        if (partValue & SUB_ENTRY_HALF_UNK2_FLAG_UNK08) {
            break;
        }
        goto skip;
    case 1:
        if (value & SUB_ENTRY_HALF_UNK3_FLAG_UNK04) {
            break;
        }
        goto skip;
    default:
        if (value & SUB_ENTRY_HALF_UNK3_FLAG_UNK04) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801C5B40[1];
    D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    return;

skip:
    D_801C5B40 += 2;
}

void func_801A123C(void) {
    EffectAnimSet *animSet = D_801C5B28->unkC0;
    s32 value;
    u8 flags;

    // The match needs the goto: a return or a second copy of either ending compiles to other branches.
    switch (D_801C5B24->unk4A >> 9) {
    case 3:
        flags = animSet->flags;
        if ((flags & (EFFECT_ANIMSET_FLAG_LOADED | EFFECT_ANIMSET_FLAG_UNK02)) && (flags & EFFECT_ANIMSET_FLAG_UNK02)) {
            break;
        }
        goto skip;
    case 2:
        flags = animSet->flags;
        if (!(flags & (EFFECT_ANIMSET_FLAG_LOADED | EFFECT_ANIMSET_FLAG_UNK02)) || (flags & EFFECT_ANIMSET_FLAG_UNK02)) {
            goto skip;
        }
        break;
    case 1:
        // The match needs this read into the local that holds the offset below.
        value = D_801C5B28->unkD0;
        if (value == D_801C5B28->unkD1) {
            goto skip;
        }
        break;
    default:
        if (D_801C5B28->unkD0 == 0) {
            goto skip;
        }
        break;
    }
    // The offset is in bytes.
    value = D_801C5B40[1];
    D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    return;

skip:
    D_801C5B40 += 2;
}

void func_801A1330(void) {
    s16 *p = D_801C5B40;
    s32 value = p[1];

    p += 2;
    D_801C5B40 = p;
    value <<= 16;
    D_801C5B28->unk74.ptr = D_801C5B28->unk70 + value;
}

void func_801A1360(void) {
    s32 unused[2]; // never used, but the match needs its stack space
    D_801C5B24_Struct *entry;
    s32 value = (u16)D_801C5B40[1]; // the low half must not be sign-extended
    s32 flags;
    u8 *base;

    // The match needs the cast; without it gcc loads the high half as signed.
    value |= (u16)D_801C5B40[2] << 16;
    // The match needs D_801C5B24 loaded into the same local here and below.
    entry = D_801C5B24;
    flags = entry->unk4A;
    if (flags & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        base = (u8 *)D_801C55BC[1];
        base += ((D_801C55BC_Struct *)base)->unk1C;
    } else {
        base = D_801A0000; // the offset counts from here, though this overlay is loaded at 0x80190000
    }
    // The match needs the shifted bits stored back before the switch.
    flags = (flags & D_801C5B24_STRUCT_UNK4A_MASK_7000) >> 12;
    switch (flags) {
    case 1:
        D_801C5B28->unkB8 = GET_OFFSET(u8, base, value);
        break;
    case 2:
        D_801C5B28->unkD4 = GET_OFFSET(u8, base, value);
        entry = D_801C5B24;
        value = D_801C5B40[3] << 7;
        D_801C5B28->unkDC = value;
        D_801C5B28->unkD8.ptr = D_801C5B28->unkD4 + entry->unk40.bytes[1] * value;
        break;
    default:
        D_801C5B28->unk70 = D_801C5B28->unk74.ptr = GET_OFFSET(u8, base, value);
        break;
    }
    D_801C5B40 += 4;
}

void func_801A1460(void) {
    EffectAnim *anim = D_801C5B28->unkCC;
    SubEntry *part = anim->parts;
    s32 count = (s8)anim->unk010; // The original reads this byte as signed, unlike the shared type.
    s32 value;
    s32 i;
    s32 j;
    u8 *list;

    // The match needs the gotos: with the calls inside the loops, gcc orders the branches differently. It also needs
    // the part loops to count down and step the pointer, as in the other effects' copies of this search.
    switch (D_801C5B24->unk4A >> 12) {
    case 8:
        func_800C00D8(part, count);
        break;
    case 1:
        i = D_801C5B30->unk17A;
        if (i != 0) {
            list = D_801C5B30->unk174;
            // The list is walked from its last entry to its first.
            for (; i > 0; i--) {
                value = *(list + i - 1); // the match needs this form; list[i - 1] swaps the operands of the addition
                part = anim->parts;
                for (j = count; j > 0; j--, part++) {
                    if (value == part->half[0].unk0) {
                        goto foundListed;
                    }
                }
                continue;
            foundListed:
                func_800BFE1C(part);
            }
            break;
        }
        // An empty list is handled like the other values.
    default:
        value = D_801C5B3C->unk18.bytes[3];
        for (; count > 0; count--, part++) {
            if (value == part->half[0].unk0) {
                goto found;
            }
        }
        break;
    found:
        func_800BFE1C(part);
        break;
    }
    D_801C5B40++;
}

void func_801A15A8(void) {
}

void func_801A15B0(s32 arg0, s32 arg1) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0];
    s16 *entry = &D_801C5B30->unk4E[arg0];
    s32 i;

    // The match needs both arrays walked by pointer in this order, and the entry read into an s32 first.
    for (i = 0; i < arg1; entry++, i++, slot++) {
        s32 value = *entry;

        if (!(value & D_801C5B30_STRUCT_UNK4E_FLAG_4)) {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A162C(void) {
    s32 side = 0;
    s32 first;
    s32 count;
    s32 mode;
    s32 value;
    BattleEffectSlot *slot;

    value = D_801C5B28->unk90->unk18.bytes[3];
    if (value < FUNC_801A162C_COUNT) {
        side = -1;
    }
    // The match needs the flag in the same local as the byte above.
    value = BATTLE_SLOT_FLAG_UNK04;
    mode = D_801C5B40[1];
    switch (mode) {
    case 5:
        // The match needs this loop and the two below to count down and step the pointer.
        for (slot = D_800EF2D0, count = D_800EF2D0_COUNT; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 4:
        func_801A15B0(0, D_800EF2D0_COUNT);
        break;
    case 3:
        if (side == 0) {
            first = 0;
            count = FUNC_801A162C_COUNT;
        } else {
            first = FUNC_801A162C_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A162C_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    case 2:
        if (side == 0) {
            first = 0;
            count = FUNC_801A162C_COUNT;
        } else {
            first = FUNC_801A162C_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A162C_COUNT;
        }
        func_801A15B0(first, count);
        break;
    case 1:
        if (side != 0) {
            first = 0;
            count = FUNC_801A162C_COUNT;
        } else {
            first = FUNC_801A162C_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A162C_COUNT;
        }
        for (slot = &D_800EF2D0[first]; count > 0; count--, slot++) {
            slot->flags |= value;
        }
        break;
    default:
        if (side != 0) {
            first = 0;
            count = FUNC_801A162C_COUNT;
        } else {
            first = FUNC_801A162C_COUNT;
            count = D_800EF2D0_COUNT - FUNC_801A162C_COUNT;
        }
        func_801A15B0(first, count);
        break;
    }
    D_801C5B40 += 2;
}

void func_801A17E0(void) {
}

void func_801A17E8(void) {
    func_801A17E8_value value;
    s32 xy;
    u16 z;
    s32 targetXy;
    u16 targetZ;
    s32 id;
    func_801A17E8_source source;
    D_801C5B3C_Struct *target;

    switch (D_801C5B24->unk4A >> 12) {
    case 8:
        func_800BD594();
        break;
    case 1:
        value.file = D_801C55BC[0];
        func_800C3BE0((u8 *)value.file + value.file->unk20);
        break;
    case 2:
        value.file = D_801C55BC[0];
        id = ((u8 *)D_801C5B40)[2];
        D_801C5B30->unk168[id] =
            startVibration((u8 *)value.file + value.file->unk24, ((u8 *)D_801C5B40)[3] + 1, 0x80);
        break;
    case 3:
        for (value.word = 0; value.word < D_801C5B30_STRUCT_UNK168_COUNT; value.word++) {
            id = D_801C5B30->unk168[value.word];
            if (id != 0) {
                stopVibration(id);
            }
        }
        break;
    case 4:
        D_800E3D80 = D_800E3D70;
        D_800E3D88 = D_800E3D78;
        D_800F02EA = D_800FA500;
        D_800F02B8 = D_800F02A0;
        break;
    case 5:
    case 6:
        func_800B7D20(1);
        break;
    case 7:
        func_800B7D20(0);
        break;
    default:
        if (!(D_801C5B38->unk8.half[0] & D_801C5B38_STRUCT_UNK8_FLAG_2000)) {
            source.entry = D_801C5B3C;
            value.vector = &D_800E3D70;
            // The match needs vx and vy copied as one word, here and below.
            xy = *(s32 *)&source.entry->unk94.vx;
            z = source.entry->unk94.vz;
            *(s32 *)&value.vector->vx = xy;
            value.vector->vz = z;
            D_800FA500 = source.entry->unk8C.vx;
            D_800F02A0 = source.entry->unk8C.vy;
            source.args = D_801C5B40 + 1;
            // The match needs the address set before the call.
            value.vector = &D_800E3D78;
            target = func_8019123C(*source.args);
            targetXy = *(s32 *)&target->unk94.vx;
            targetZ = target->unk94.vz;
            *(s32 *)&value.vector->vx = targetXy;
            value.vector->vz = targetZ;
        }
        break;
    }
    D_801C5B40 += 2;
}

void func_801A1A4C(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801C5B40 reload.
    s16 **dest = &D_801C5B3C->unkB8[0].ptr;

    dest += D_801C5B40[1];
    *dest = D_801C5B40 + 3;
    D_801C5B40 += D_801C5B40[2] + 3;
}

void func_801A1A94(void) {
    s32 value = D_801C5B40[1];

    if (value & FUNC_801A1A94_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_801A1A94_MASK_7FFF;
        value = ~value;
        D_801C5B38->unk8.half[0] &= value;
    } else {
        value &= FUNC_801A1A94_MASK_7FFF;
        D_801C5B38->unk8.half[0] |= value;
    }
    D_801C5B40 += 2;
}

void func_801A1AFC(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    s16 val96;
    s16 val98;

    D_801C5B40++;
    D_800F02C0.unk0 = temp->unk94.vx;
    // The match needs both values read before either is stored.
    val96 = temp->unk94.vy;
    val98 = temp->unk94.vz;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

void func_801A1B38(void) {
    // The match needs one local for the opcode word, the index and the offsets into the table.
    u32 word;
    // The match needs one local for the file number and the script word read again at the end.
    s32 file;
    s32 entry;
    // The match needs the table offset in a local for both its first and its last use.
    s32 offset;
    u8 *dst;
    u8 *base;

    if (D_801C6A08 != 0) {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
        return;
    }
    word = D_801C5B24->unk4A;
    D_801C6A08 = 0xFF;
    if (word & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        word &= FUNC_801A1B38_MASK_7FFF;
        file = word >> 9;
        dst = D_801C5B28->unkB8;
        if (file & FUNC_801A1B38_FLAG_20) {
            file &= FUNC_801A1B38_MASK_1F;
            file += FUNC_801A1B38_VALUE_363;
            // The match needs this goto; an else around the three lines at the end of the branches
            // makes gcc keep D_801C5B28 in a register.
            goto load;
        }
    } else {
        file = word >> 9;
        entry = (u16)D_801C5B40[1]; // the high byte must not be sign-extended
        word = entry & 0xFF;
        entry >>= 8;
        if (word == FUNC_801A1B38_VALUE_FF) {
            dst = D_801C5B28->unkB8;
        } else if (word & FUNC_801A1B38_FLAG_80) {
            dst = (u8 *)D_801C55BC[word & FUNC_801A1B38_MASK_7F];
            entry <<= 12; // the match needs this as its own step
            dst += entry;
        } else {
            dst = (u8 *)D_801C55BC[word];
            if ((entry & 0xFF) != FUNC_801A1B38_VALUE_FF) {
                // The match needs each step of the lookup on its own.
                base = (u8 *)&D_801A8404;
                offset = D_801A8404.unk1C;
                base += offset;
                word *= sizeof(s32);
                word = *(s32 *)(base + word);
                base += word;
                word = entry * sizeof(s32);
                base += word;
                offset = *(s32 *)base;
                dst += offset;
            }
        }
    }
    file += D_801C5B28->unkA2;
    D_801C55BC[file] = (D_801C55BC_Struct *)dst;
    file += D_801C5B28->unkA0;
load:
    D_801C5B28->unkB4 = (u16 *)dst;
    file &= 0xFFFF; // the match needs this as its own step
    func_8009B5C4(file, dst, 0, func_801A1D00);
    file = (s16)D_801C5B24->unk4A; // the sign bit is the flag tested above
    if (file > 0) {
        D_801C5B40 += 2;
    } else {
        D_801C5B40++;
    }
}

static void func_801A1D00(s32 arg0) {
    D_801C6A08 = 0;
}

void func_801A1D0C(void) {
    // The script holds a single byte at this position.
    D_801C5B28->unkA2 = ((u8 *)D_801C5B40)[2];
    D_801C5B40 += 2;
}

void func_801A1D3C(void) {
    if (D_801C6A09 == 0) {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    } else {
        func_800B2FF8(D_801C5B28->unkB8, &D_801C6A09);
        D_801C5B40++;
    }
}

void func_801A1DAC(void) {
    if (D_801C6A08 == 0 && D_801C6A09 != 0) {
        D_801C5B40++;
    } else {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    }
}

void func_801A1E0C(void) {
    // The match needs one local reused for the script word and then the index.
    s32 value = D_801C5B24->unk4A;

    if (value & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        D_801C5B24->unk45 = -1;
    }
    if (value & D_801C5B24_STRUCT_UNK4A_FLAG_4000) {
        D_801C5B24->unk45 = 0;
    }
    value = D_801C5B24->unk44;
    D_801C5B4C[value] |= D_801C5B4C_FLAG_80;
    D_801C5B40++;
}

void func_801A1E84(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C5B40++;
}

void func_801A1EA8(void) {
    // The match needs these four reads made up front, in this order.
    s32 index = D_801C5B3C->unk18.bytes[3];
    BattleEffectSlot *slot = D_801C5B30->unk60[index];
    s32 flags = D_801C5B40[1];
    s32 value = D_801C5B30->unk4E[index];

    switch (D_801C5B24->unk4A >> 12) {
        case 0:
            slot->flags |= flags;
            break;
        case 1:
            if (value & flags) {
                break;
            }
            // fall through
        case 8:
            slot->flags &= ~flags;
            break;
    }
    D_801C5B40 += 2;
}

void func_801A1F68(void) {
    BattleEffectSlot *slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
    s32 value = D_801C5B40[1];

    if (D_801C5B24->unk4A >> 9 ? slot->unk026 < value : slot->unk026 > value) {
        // The offset is in bytes.
        value = D_801C5B40[2];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    } else {
        D_801C5B40 += 3;
    }
}

void func_801A2004(void) {
    BattleTint *tint = D_800EF738;
    // The match needs the count set once before the branch, and loops that count down and walk a pointer.
    s32 count = 4;

    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        for (; count > 0; count--) {
            tint->unk001_1 = 0;
            tint++;
        }
    } else {
        for (; count > 0; count--) {
            tint->unk001_1 = 1;
            tint++;
        }
    }
    D_801C5B40++;
}

void func_801A207C(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801C5B3C;
    s32 value;

    dest += D_801C5B40[1];
    // The match needs the value in a local and the D_801C5B40 update in both branches.
    if (D_801C5B24->unk4A >> 9 == 1) {
        value = D_801C5B40[2];
        *(s16 *)dest = value;
        D_801C5B40 += 3;
    } else {
        value = D_801C5B40[2];
        *dest = value;
        D_801C5B40 += 3;
    }
}

void func_801A20DC(void) {
    D_801C5B40 += 2;
}

void func_801A20F4(void) {
    D_801C5B40 += 3;
}

void func_801A210C(void) {
    s32 flags = D_801C5B24->unk4A;
    s32 value;
    func_801A210C_limit limit;

    /**
     * Bits 12 to 14 are an index into unk50, whose entries are four bytes, so shifting by 10 gives a byte offset.
     * The match needs this single shift; shifting by 12 and then indexing or scaling makes it unsigned.
     */
    value = (flags & D_801C5B24_STRUCT_UNK4A_MASK_7000) >> 10;
    limit.entry = D_801C5B3C->unk50;
    limit.entry = GET_OFFSET(D_801C5B3C_Struct_Unk50, limit.entry, value);
    value = limit.entry->half.unk2;
    limit.ptr = D_801C5B40;
    limit.word = limit.ptr[1];
    if (flags & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        limit.word = limit.word < value;
    } else {
        limit.word = value < limit.word;
    }
    if (limit.word) {
        D_801C5B40 += 3;
    } else {
        // The offset is in bytes.
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[2]);
    }
}

void func_801A2198(void) {
    s32 end = D_801C5B40[1];
    s32 start = D_801C5B30->unk38;
    s32 count = end - start;
    D_801C5B3C_Struct *entry;

    if (count > 0) {
        entry = &D_801C5B28->unk90[start];
        // The match needs the loop to count down and walk a pointer.
        for (; count > 0; count--) {
            entry->unk0[0] = 0;
            entry++;
        }
        D_801C5B30->unk38 = end;
    }
    D_801C5B40 += 2;
}

void func_801A220C(void) {
    EffectAnimSet *animSet;

    switch (D_801C5B24->unk4A >> 12) {
    case 3:
        func_800D056C(0);
        D_801C5B40++;
        break;
    case 2:
        func_800B8FE4(D_801C5B40[1]);
        D_801C5B40 += 2;
        break;
    case 1:
        func_800B9048(D_801C5B40[1]);
        D_801C5B40 += 2;
        break;
    default:
        animSet = D_801C5B28->unkC0;
        animSet->unk00B = D_801C5B40[1] + 1;
        animSet->unk009 = D_801C5B40[2];
        D_801C5B40 += 3;
        break;
    }
}

void func_801A231C(void) {
    BattleEffectSlot *slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
    s32 parts = D_801C5B40[1];

    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        // The match needs the inverted mask stored back into the local.
        parts = ~parts;
        slot->unk07C &= parts;
    } else {
        slot->unk07C |= parts;
    }
    D_801C5B40 += 2;
}

void func_801A2398(void) {
}

void func_801A23A0(void) {
}

void func_801A23A8(void) {
}

#ifdef NON_MATCHING
void func_801A23B0(void) {
    s16 *script = D_801C5B40;
    D_801C5B30_Struct *value = D_801C5B24->unk0.unk10;
    s32 mask = script[1];

    switch (D_801C5B24->unk4A >> 12) {
    case 0:
        value->unk2 |= mask;
        script += 2;
        break;
    case 1:
        value->unk2 &= ~mask;
        script += 2;
        break;
    case 2:
        if (value->unk2 & mask) {
            script = GET_OFFSET(s16, script, script[2]);
        } else {
            script += 3;
        }
        break;
    case 3:
        if (value->unk2 & mask) {
            script += 3;
        } else {
            script = GET_OFFSET(s16, script, script[2]);
        }
        break;
    case 4:
        if (value->unk2 & mask) {
            D_801C5B24->unk3E = D_801C5B3C->unkC8;
        } else {
            script += 2;
        }
        break;
    case 5:
        if (value->unk2 & mask) {
            script += 2;
        } else {
            D_801C5B24->unk3E = D_801C5B3C->unkC8;
        }
        break;
    }
    D_801C5B40 = script;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A23B0);
#endif

static void func_801A24C0(void) {
    s32 value = D_801C5B3C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C5B40[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C5B24->unk4A >> 12) {
    case 5:
        if (value & mask) {
            break;
        }
        goto set_unk3E;
    case 4:
        if (value & mask) {
            goto set_unk3E;
        }
        break;
    case 3:
        if (value & mask) {
            goto skip;
        }
        goto jump;
    case 2:
        if (value & mask) {
            goto jump;
        }
        goto skip;
    case 1:
        mask = ~mask;
        value &= mask;
        D_801C5B3C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C5B3C->unk4A = value;
        break;
    jump:
        value = D_801C5B40[2];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
        return;
    skip:
        D_801C5B40 += 3;
        return;
    set_unk3E:
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
        return;
    }
    D_801C5B40 += 2;
}

void func_801A25DC(void) {
    D_801C5B3C_Struct *target = func_8019123C(D_801C5B40[1]);
    s32 bits = D_801C5B40[2] & FUNC_801A25DC_MASK_3FFF;

    bits &= target->unk4A;
    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_1000 ? bits != 0 : bits == 0) {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    } else {
        D_801C5B40 += 3;
    }
}

void func_801A2688(void) {
    D_801C5B40 += 2;
}

void func_801A26A0(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801C5B40[1];
    intrptr_t limit = (intrptr_t)&D_801C5B3C->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801C5B40[2];
    if (limit >= value) {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    } else {
        D_801C5B40 += 3;
    }
}

void func_801A26F4(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801C5B40[1];
    intrptr_t limit = (intrptr_t)&D_801C5B3C->unk8C.vx;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801C5B40[2];
    if (value >= limit) {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    } else {
        D_801C5B40 += 3;
    }
}

void func_801A2748(void) {
    s32 offset = D_801C5B40[1]; // the script holds a byte offset from unk8C
    u8 *other = (u8 *)func_8019123C(D_801C5B40[2]);
    D_801C5B3C_Struct *entry = D_801C5B3C;
    // The match needs this variable reused for an address and then a number, so it is an integer.
    intrptr_t value = (intrptr_t)entry;

    other += offset;
    value += offset;
    value = ((D_801C5B3C_Struct *)value)->unk8C.vx;
    if (value >= ((D_801C5B3C_Struct *)other)->unk8C.vx) {
        D_801C5B24->unk3E = entry->unkC8;
    } else {
        D_801C5B40 += 3;
    }
}

void func_801A27D0(void) {
    u8 *base = (u8 *)D_801C5B3C;
    s16 *script = D_801C5B40;
    s32 value = script[1]; // the match needs this local reused for both offsets and the value
    s32 max;

    base += value; // the script holds a byte offset from unk8C
    value = ((D_801C5B3C_Struct *)base)->unk8C.vx;
    max = script[3]; // the match needs this read before the first comparison
    if (value >= script[2] && value <= max) {
        // The offset is in bytes.
        value = script[4];
        D_801C5B40 = (s16 *)((u8 *)script + value);
    } else {
        D_801C5B40 += 5;
    }
}

void func_801A283C(void) {
    s32 mask = D_801C5B40[1];

    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801C5B3C->unk4C &= mask;
    }
    D_801C5B40 += 2;
    D_801C5B3C->unk4C |= mask;
}

void func_801A289C(void) {
}

void func_801A28A4(void) {
    D_801C5B40++;
}

void func_801A28BC(void) {
    D_801C5B3C->unk18.bytes[0] = D_801C5B40[1];
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    D_801C5B40 += 2;
}

void func_801A2930(void) {
    D_801C5B3C_Struct_Unk50 *ptr = D_801C5B3C->unk50;
    s32 value = 0; // the match needs this local reused for the cleared value and the table index
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801C5B3C_STRUCT_UNK50_COUNT; i++) {
        ptr->word = value;
        ptr++;
    }
    value = D_801C5B3C->unk18.bytes[0];
    D_801A8D5C[value]();
    func_80193470();
    D_801C5B40++;
}

void func_801A29B0(void) {
    s16 flags = D_801C5B24->unk4A;
    // The match needs the first table entry's index subtracted from the pointer, not from the index.
    u8 *ptr = &D_801A90F4[flags & D_801C5B24_STRUCT_UNK4A_MASK_1FF];
    // The match needs one local for the table byte, the byte offsets, the mode and the script values.
    s32 value = ptr[-FUNC_801A29B0_OFFSET];
    func_801A29B0_src src;
    u8 *dst;
    s32 shift;
    s32 size;
    s32 limit;
    s32 next;
    s32 i;

    D_801C5B20->unkD0.words[5] = value;
    value = (value & FUNC_801A29B0_MASK_F) * sizeof(D_801A9104_Struct);
    src.entry = GET_OFFSET(D_801A9104_Struct, D_801A9104, value);
    value = src.entry->unk0;
    shift = src.entry->unk1;
    size = src.entry->unk2;
    D_801C5B20->unkD0.words[4] = src.entry->unk3;
    dst = (u8 *)D_801C5B3C + value;
    src.ptr = &D_801C5B40[1];
    limit = size * FUNC_801A29B0_COUNT;
    value = D_801C5B20->unkD0.words[5] >> 4;
    // The match needs the gotos: a switch compiles to a jump table, and an if/else chain to another block order.
    if (value == 0) {
        goto type_0;
    }
    if (value == 1) {
        goto type_1;
    }
    if (value == 2) {
        goto type_2;
    }
    if (value == 3) {
        goto type_3;
    }
    if (value == 4) {
        goto type_4;
    }
    if (value == 5) {
        goto type_5;
    }

type_0:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src.ptr;
            if (value != D_801C5B40_VALUE_7654) {
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] = value << shift;
                } else {
                    *(s16 *)&dst[i] = value >> shift;
                }
            }
            src.ptr++;
        }
        flags <<= 1;
    }
    goto done;

type_1:
    if (size == sizeof(s16)) {
        value = *src.ptr >> shift;
    } else {
        value = *src.ptr << shift;
    }
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            if (size != sizeof(s16)) {
                *(s32 *)&dst[i] = value;
            } else {
                *(s16 *)&dst[i] = value;
            }
        }
        flags <<= 1;
    }
    src.ptr++;
    goto done;

type_2:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src.ptr;
            if (value != D_801C5B40_VALUE_7654) {
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] += value << shift;
                } else {
                    *(s16 *)&dst[i] += value << shift;
                }
            }
            src.ptr++;
        }
        flags <<= 1;
    }
    goto done;

type_3:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = *src.ptr;
            if (value != 0) {
                value = func_801916D4(value);
                // The match needs the shift written out in both branches.
                if (size != sizeof(s16)) {
                    *(s32 *)&dst[i] += value << shift;
                } else {
                    *(s16 *)&dst[i] += value << shift;
                }
            }
            src.ptr++;
        }
        flags <<= 1;
    }
    goto done;

type_4:
    value = func_801916D4(*src.ptr);
    if (size == sizeof(s16)) {
        value >>= shift;
    } else {
        value <<= shift;
    }
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            if (size != sizeof(s16)) {
                *(s32 *)&dst[i] += value;
            } else {
                *(s16 *)&dst[i] += value;
            }
        }
        flags <<= 1;
    }
    src.ptr++;
    goto done;

type_5:
    for (i = 0; i < limit; i += size) {
        if (flags < 0) {
            value = src.ptr[0];
            func_801916D4(value);
            next = src.ptr[1];
            if (next < 0) {
                value = ~value + 1; // -value compiles to negu, not the original's nor and addiu
            }
            value += func_801916D4(next);
            // The match needs the shift written out in both branches.
            if (size != sizeof(s16)) {
                *(s32 *)&dst[i] += value << shift;
            } else {
                *(s16 *)&dst[i] += value << shift;
            }
            src.ptr += 2;
        }
        flags <<= 1;
    }

done:
    D_801C5B40 = src.ptr;
    value = D_801C5B20->unkD0.words[4];
    if (value == 1) {
        D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
        func_80193470();
    }
    if (value == 2) {
        func_801A42EC();
    }
}

void func_801A2E04(void) {
    SVECTOR *pos = &D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]]->pos;
    s32 value = D_801C5B40[1];

    if (value != D_801C5B40_VALUE_7654) {
        value += pos->vx;
        D_801C5B3C->unk50[3].word = value << 16;
    }
    value = D_801C5B40[2];
    if (value != D_801C5B40_VALUE_7654) {
        value += pos->vy;
        D_801C5B3C->unk50[4].word = value << 16;
    }
    value = D_801C5B40[3];
    if (value != D_801C5B40_VALUE_7654) {
        value += pos->vz;
        D_801C5B3C->unk50[5].word = value << 16;
    }
    D_801C5B3C->unk18.bytes[0] = 1;
    D_801A8D5C[1]();
    D_801C5B40 += 4;
}

void func_801A2EFC(void) {
    D_801C5B3C_Struct *entry = D_801C5B3C;
    // The match needs a pointer to unkC; reading unkC, facing and unk10 from the slot changes the code.
    SVECTOR *angles = (SVECTOR *)&D_801C5B30->unk60[entry->unk18.bytes[3]]->unkC;

    entry->unk50[0].word = angles->vx << 16;
    entry->unk50[1].word = angles->vy << 16;
    entry->unk50[2].word = angles->vz << 16;
    func_80193470();
    D_801C5B40++;
}

void func_801A2F7C(void) {
    // The match needs the array in its own local; indexing it through D_801C5B30 adds the offset of unk84 last.
    D_801C5B30_Struct_Unk84 *base = D_801C5B30->unk84;
    D_801C5B3C_Struct *entry = D_801C5B3C;
    SVECTOR *pos = &base[entry->unk18.bytes[3]].sv;

    entry->unk50[3].word = pos->vx << 16;
    entry->unk50[4].word = pos->vy << 16;
    entry->unk50[5].word = pos->vz << 16;
    D_801A8D5C[entry->unk18.bytes[0]]();
    func_80193470();
    D_801C5B40++;
}

void func_801A301C(void) {
    s32 *ptr = D_801C5B3C->unk68.words;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801C5B3C_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_801A42EC();
    D_801C5B40++;
}

void func_801A306C(void) {
    D_801C5B3C_Struct *target = func_8019123C(D_801C5B40[1]);
    s32 count = D_801C5B40[2];
    D_801C5B3C_Struct *entry = D_801C5B3C;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801C5B40 += 3;
}

void func_801A317C(void) {
    D_801C5B3C_Struct *target = func_8019123C(D_801C5B3C->unk14);
    s32 count = D_801C5B40[1];
    D_801C5B3C_Struct *entry = D_801C5B3C;
    s32 delta; // the match needs one local reused for all three differences

    delta = target->unk50[3].word - entry->unk50[3].word;
    entry->unk68.words[3] = delta / count;
    delta = target->unk50[4].word - entry->unk50[4].word;
    entry->unk68.words[4] = delta / count;
    delta = target->unk50[5].word - entry->unk50[5].word;
    entry->unk68.words[5] = delta / count;
    D_801C5B40 += 2;
}

void func_801A328C(void) {
    D_801C5B3C_Struct *entry = D_801C5B3C;
    BattleEffectSlot *slot = D_801C5B30->unk60[entry->unk18.bytes[3]];
    s32 selector;

    slot->flags |= BATTLE_SLOT_FLAG_UNK1000;
    selector = (D_801C5B24->unk4A >> 9) & 0xF;
    if (selector != 0) {
        if (selector == 1) {
            // unkC and facing are copied as one packed word.
            *(s32 *)&slot->unkC = *(s32 *)&entry->unk8C.vx;
            slot->unk10 = entry->unk8C.vz;
        }
    } else {
        SVECTOR *pos = &entry->unk94;

        // vx and vy are copied as one packed word.
        *(s32 *)&slot->pos.vx = *(s32 *)&pos->vx;
        slot->pos.vz = pos->vz;
        if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
            slot->unk024 = pos->vy;
        }
    }
    D_801C5B40++;
}

void func_801A3348(void) {
    s32 *ptr = &D_801C5B3C->unk50[0].word;
    s32 index = D_801C5B40[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index > 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801C5B3C_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
            } else {
                func_80193470();
            }
        }
    }
    D_801C5B40 += 2;
}

void func_801A33F0(void) {
    s32 *ptr = &D_801C5B3C->unk50[0].word;
    s32 index = D_801C5B40[1];
    s32 value;

    // The match needs the index added in its own statement, and the value read before the test.
    ptr += index;
    value = *ptr;
    if (index < 0) {
        *ptr = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
        if (index < D_801C5B3C_STRUCT_UNK50_COUNT) {
            if (index >= 3) {
                D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
            } else {
                func_80193470();
            }
        }
    }
    D_801C5B40 += 2;
}

void func_801A3498(void) {
    // The match needs a plain s32 pointer; a pointer to the union makes gcc load D_801C5B3C only once.
    s32 *ptr = &D_801C5B3C->unk50[0].word;

    // The match needs the index added in its own statement, not inside the initializer.
    ptr += D_801C5B40[1];
    *ptr = ~*ptr + 1; // written as a ones' complement plus one because -*ptr compiles to negu, not the original's nor and addiu
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    func_80193470();
    D_801C5B40 += 2;
}

void func_801A352C(void) {
}

void func_801A3534(void) {
    D_801C5B3C->unkB0.parts.unk0 = D_801C5B40[1];
    D_801C5B3C->unk18.bytes[0] = 7;
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    D_801C5B40 += 2;
}

void func_801A35AC(void) {
}

void func_801A35B4(void) {
}

void func_801A35BC(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;

    temp->unk18.bytes[0] = 0;
    temp->unk50[3].word = temp->unk94.vx << 16;
    temp->unk50[4].word = temp->unk94.vy << 16;
    temp->unk50[5].word = temp->unk94.vz << 16;
    D_801C5B40++;
}

void func_801A3604(void) {
    D_801C5B3C_Struct *from = func_8019123C(D_801C5B40[1]);
    D_801C5B3C_Struct *to = func_8019123C(D_801C5B40[2]);
    D_801C5B3C_Struct *entry;
    s32 value; // the match needs this local reused for the first coordinate and the table index
    s32 y;
    s32 z;

    D_801C5B3C->unk18.bytes[0] = from->unk18.bytes[0];
    value = from->unk50[3].word;
    y = from->unk50[4].word;
    z = from->unk50[5].word;
    entry = D_801C5B3C;
    entry->unk50[3].word = (to->unk50[3].word - value) / 2 + value;
    entry->unk50[4].word = (to->unk50[4].word - y) / 2 + y;
    entry->unk50[5].word = (to->unk50[5].word - z) / 2 + z;
    D_801C5B40 += 3;
    value = entry->unk18.bytes[0];
    D_801A8D5C[value]();
}

void func_801A36FC(void) {
    s32 value = D_801C5B40[2]; // the match needs this local reused for the script values and the table index
    D_801C5B3C_Struct *entry = func_8019123C(value);
    s32 *src;
    s32 *dst;
    s32 bit;
    s32 i;

    // The match needs the difference stored before the test; comparing directly loads the constant instead.
    value = D_801C5B24->unk4A - FUNC_801A36FC_VALUE_61;
    if (value == 0) {
        src = &entry->unk50[0].word;
        dst = &D_801C5B3C->unk50[0].word;
    } else {
        src = entry->unk68.words;
        dst = D_801C5B3C->unk68.words;
    }
    bit = 1;
    value = D_801C5B40[1];
    for (i = 0; i < D_801C5B3C_STRUCT_UNK50_COUNT; i++) {
        if (value & bit) {
            *dst = *src;
        }
        bit <<= 1;
        dst++;
        src++;
    }
    func_80193470();
    value = D_801C5B3C->unk18.bytes[0];
    D_801A8D5C[value]();
    D_801C5B40 += 3;
}

void func_801A37F8(void) {
    s32 value = D_801C5B40[2]; // the match needs this local reused for both script values and the table index
    s16 *src = &func_8019123C(value)->unk8C.vx;
    D_801C5B3C_Struct_Unk50 *dst = D_801C5B3C->unk50;
    s32 bit = 1;
    s32 i;
    s32 j;

    value = D_801C5B40[1];
    for (i = 0; i < FUNC_801A37F8_OUTER_COUNT; i++) {
        for (j = 0; j < FUNC_801A37F8_INNER_COUNT; j++) {
            if (value & bit) {
                dst->word = *src << 16;
            }
            bit <<= 1;
            dst++;
            src++;
        }
        src++; // skips the pad of the SVECTOR
    }
    func_80193470();
    value = D_801C5B3C->unk18.bytes[0];
    D_801A8D5C[value]();
    D_801C5B40 += 3;
}

void func_801A38DC(void) {
}

void func_801A38E4(void) {
}

void func_801A38EC(void) {
    s32 value = D_801C5B3C->unk18.bytes[3]; // the match needs this local reused for the slot index and the script value
    BattleEffectSlot *slot = D_801C5B30->unk60[value];
    s32 size;
    s32 angle;
    s32 pos;

    func_80192258(&slot->unk060, D_801C5B40[1], 4096, &slot->mtx);
    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        size = slot->unk026;
        value = D_801C5B40[2];
        angle = D_801C5B40[3] << 4;
        pos = (rcos(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801C5B20->unkF0.vec.vz;
        D_801C5B3C->unk50[5].word = pos << 16;
        pos = (rsin(angle) * size) >> 4;
        pos = pos * value / 65536;
        pos += D_801C5B20->unkF0.vec.vx;
        D_801C5B3C->unk50[3].word = pos << 16;
        pos = D_801C5B20->unkF0.vec.vy;
        D_801C5B3C->unk50[4].word = pos << 16;
        D_801C5B40 += 4;
    } else {
        D_801C5B3C->unk50[3].word = D_801C5B20->unkF0.vec.vx << 16;
        D_801C5B3C->unk50[4].word = D_801C5B20->unkF0.vec.vy << 16;
        D_801C5B3C->unk50[5].word = D_801C5B20->unkF0.vec.vz << 16;
        D_801C5B40 += 2;
    }
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
}

void func_801A3AC0(void) {
    s32 angle = D_801C5B40[1];
    s32 x;
    s32 y;
    s32 z;
    s32 i;
    s32 value; // the match needs this local reused for the slot index and the flags
    s32 temp; // the match needs this local reused for the running x sum and the divisor

    y = 0;
    x = 0;
    for (i = 0, z = 0; i < D_801C5B30->unk40.parts.unk1; i++) {
        BattleEffectSlot *slot;

        value = D_801C5B30->unk48[i];
        slot = D_801C5B30->unk60[value];
        func_80192258(&slot->unk060, angle, 4096, &slot->mtx);
        temp = x;
        x = temp + D_801C5B20->unkF0.vec.vx;
        y += D_801C5B20->unkF0.vec.vy;
        z += D_801C5B20->unkF0.vec.vz;
    }
    value = D_801C5B24->unk4A >> 9;
    temp = D_801C5B30->unk40.parts.unk1;
    if (value & (D_801C5B24_STRUCT_UNK4A_FLAG_1000 >> 9)) {
        x /= temp;
        D_801C5B3C->unk50[3].word = x << 16;
    }
    if (value & (D_801C5B24_STRUCT_UNK4A_FLAG_2000 >> 9)) {
        y /= temp;
        D_801C5B3C->unk50[4].word = y << 16;
    }
    if (value & (D_801C5B24_STRUCT_UNK4A_FLAG_4000 >> 9)) {
        z /= temp;
        D_801C5B3C->unk50[5].word = z << 16;
    }
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    D_801C5B40 += 2;
}

void func_801A3CDC(void) {
    s32 value = D_801C5B40[1];

    D_801C5B3C->unk18.bytes[0] = value >> 8;
    D_801C5B3C->unkA0 = D_801C5B40 + 2;
    D_801C5B40 += (value & 0xF) + 2;
}

void func_801A3D24(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801C5B24->unk4A;
    BattleEffectSlot *slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
    s32 size = slot->unk026;
    s32 above;
    s32 below;
    s32 value; // the match needs this local reused for the script value and the product
    u8 *dst;
    s32 i;

    if (flags & D_801C5B24_STRUCT_UNK4A_FLAG_200) {
        func_80192258(&slot->unk060, 0, 4096, &slot->mtx);
        // unk036 is unsigned in the shared struct, but the original loads it sign-extended here.
        above = D_801C5B20->unkF0.fields.unk4 - (s16)slot->unk036;
        below = slot->unk03C - D_801C5B20->unkF0.fields.unk4;
        if (above < below) {
            above = below;
        }
        if (size < above) {
            size = above;
        }
    }
    value = D_801C5B40[1];
    value = (value * size) << 8;
    dst = (u8 *)D_801C5B3C->unk50;
    /**
     * The match needs i to count bytes, with a signed limit; indexing the array makes gcc walk a pointer.
     * The address of each element is a byte address because of that, so the store casts it back to the
     * element's type.
     */
    for (i = 0; i < (s32)sizeof(D_801C5B3C->unk50); i += sizeof(D_801C5B3C_Struct_Unk50)) {
        if (flags & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
            ((D_801C5B3C_Struct_Unk50 *)&dst[i])->word = value;
        }
        flags <<= 1;
    }
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    func_80193470();
    D_801C5B40 += 2;
}

void func_801A3E74(void) {
    // The match needs the flags sign-extended when loaded but not on every pass, so an s32 and a cast.
    s32 flags = (s16)D_801C5B24->unk4A;
    // The tables hold byte offsets, and GET_OFFSET adds in the wrong order for the match.
    u8 *src = (u8 *)&func_8019123C(D_801C5B40[1])->unk8C;
    u8 *dst = (u8 *)D_801C5B3C->unk50;
    s32 offset; // the match needs one local for both byte offsets
    s32 value;
    s32 i;

    for (i = 0; i < D_801C5B3C_STRUCT_UNK50_COUNT; i++) {
        if (flags & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
            offset = D_801A911C[i];
            value = func_801916D4(*(s16 *)&src[offset]) << 16;
            offset = D_801A9114[i];
            *(s32 *)&dst[offset] += value;
        }
        flags <<= 1;
    }
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    func_80193470();
    D_801C5B40 += 2;
}

void func_801A3F98(void) {
    s32 angle = func_801916D4(4096);
    s32 radius = func_801916D4(D_801C5B40[2]) + D_801C5B40[1];

    D_801C5B3C->unk50[5].word += (rcos(angle) * radius) << 4;
    radius = func_801916D4(D_801C5B40[4]) + D_801C5B40[3];
    D_801C5B3C->unk50[3].word += (rsin(angle) * radius) << 4;
    D_801C5B40 += 5;
}

void func_801A4078(void) {
    D_801C5B3C_Struct_Unk50 *src = D_801C5B3C->unk50;
    s32 *dst = D_801C5B3C->unk68.parts.unk0;
    // The match needs an s32 with the flags in its high half; an s16 is sign-extended again on every pass.
    s32 flags = D_801C5B24->unk4A << 16;
    s32 scale = D_801C5B40[1];
    s32 divisor = D_801C5B40[2];
    s32 value;
    s32 i;

    // The match needs i to count bytes, with a signed limit; indexing the arrays makes gcc walk two pointers.
    for (i = 0; i < (s32)sizeof(D_801C5B3C->unk50); i += sizeof(*src)) {
        if (flags < 0) {
            value = ((D_801C5B3C_Struct_Unk50 *)((u8 *)src + i))->half.unk2;
            *(s32 *)((u8 *)dst + i) = ((value * scale - (value << 8)) << 8) / divisor;
        }
        flags <<= 1;
    }
    D_801C5B40 += 3;
}

void func_801A412C(void) {
}

void func_801A4134(void) {
    u16 bits = D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_200; // the match needs the bit in a u16 first
    s32 fromScript = bits;
    s32 frames = D_801C5B40[1];
    s32 divisor = frames * (frames + 1);
    D_801C5B3C_Struct *target;
    D_801C5B3C_Struct *src;
    s16 *dst;
    u16 flags;
    s32 value;
    s32 i;

    if (fromScript) { // the original leaves target unset here; the loop steps it but never reads through it
        D_801C5B40 += 2;
    } else {
        target = func_8019123C(D_801C5B40[2]);
        D_801C5B40 += 3;
    }
    src = D_801C5B3C;
    dst = D_801C5B3C->unk68.parts.unk18;
    flags = D_801C5B24->unk4A;
    for (i = 0; i < D_801C5B3C_STRUCT_UNK50_COUNT; i++, flags <<= 1) {
        if (flags & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
            if (fromScript) {
                value = src->unk68.words[0] * frames;
                value = (*D_801C5B40 << 16) - value;
                value /= divisor;
                D_801C5B40++;
                value >>= 7;
            } else {
                value = (src->unk68.words[0] >> 4) * frames;
                value += src->unk50[0].word >> 4;
                value = (target->unk50[0].word >> 4) - value;
                value /= divisor;
                value >>= 3;
            }
            dst[i] = value >> 4;
        }
        // The match needs both struct pointers stepped by one word; indexing unk50 and unk68 with i doesn't match.
        target = (D_801C5B3C_Struct *)((u8 *)target + sizeof(D_801C5B3C_Struct_Unk50));
        src = (D_801C5B3C_Struct *)((u8 *)src + sizeof(D_801C5B3C_Struct_Unk50));
    }
    func_801A42EC();
}

static void func_801A42EC(void) {
    s32 flags = 0;

    if (D_801C5B3C->unk68.parts.unk18[0] != 0) {
        flags |= D_801C5B3C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801C5B3C->unk68.parts.unk18[1] != 0) {
        flags |= D_801C5B3C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801C5B3C->unk68.parts.unk18[2] != 0) {
        flags |= D_801C5B3C_STRUCT_UNK1A_FLAG_1;
    }
    if (D_801C5B3C->unk68.parts.unk18[3] != 0) {
        flags |= D_801C5B3C_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801C5B3C->unk68.parts.unk18[4] != 0) {
        flags |= D_801C5B3C_STRUCT_UNK1A_FLAG_8;
    }
    if (D_801C5B3C->unk68.parts.unk18[5] != 0) {
        flags |= D_801C5B3C_STRUCT_UNK1A_FLAG_8;
    }
    D_801C5B3C->unk18.bytes[2] = flags;
}

void func_801A4368(void) {
    s32 index = D_801C5B40[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_801A4368_COUNT; index++) {
            if (D_801C5B3C->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = D_801C5B40[2] + (s32)D_801C5B40;
        D_801C5B3C->unk0[index] = PSX_KUSEG_AS(value, D_801C5B3C->unk0[D_801C5B24->unk43]);
        D_801C5B20->unkF0.fields.unk0.word = index;
        func_801A4A50();
    }
    D_801C5B40 += 3;
}

void func_801A4410(void) {
    s32 index = D_801C5B40[1];
    s32 value;

    if (index == 0) {
        // The original also tests index 3, one past the end of unk0, so the last test reads unkC.
        for (index = 1; index < FUNC_801A4368_COUNT; index++) {
            if (D_801C5B3C->unk0[index] == 0) {
                // The match needs the goto; a break and a second test of index adds instructions.
                goto store;
            }
        }
    } else {
    store:
        // unk0 holds addresses as s32. The match needs the sum in a local, with the offset first.
        value = PSX_KUSEG(D_801C5B40[2] + (s32)D_801C5B40);
        D_801C5B3C->unk0[index] = value;
        D_801C5B20->unkF0.fields.unk0.word = index;
        func_801A4A50();
    }
    D_801C5B40 += 3;
}

void func_801A44C4(void) {
    s32 index = D_801C5B24->unk4A >> 14;

    if (index == 0) {
        D_801C5B3C->unk0[2] = 0;
        D_801C5B3C->unk0[1] = 0;
    } else {
        D_801C5B3C->unk0[index] = 0;
    }
    D_801C5B40++;
}

void func_801A4520(void) {
    s32 value = D_801C5B40[1];

    D_801C5B40++;
    D_801C5B3C->unk12 = value;
}

void func_801A4544(void) {
    D_801C5B3C_Struct *entry;
    D_801C5B3C_Struct *current;
    func_801A4544_saved saved;
    func_801A4544_dst dst;
    s32 *src;
    u8 *list;
    s32 value;
    s32 i;
    s32 index;

    list = D_801C5B4C;
    saved.word = D_801C5B30->unk38 - 1;
    value = list[saved.word];
    if (value == D_801C5B4C_VALUE_FF) { // when this fails, the original still stores entry at the end, unset
        i = 0;
        // Both loops use goto because gcc loads 0xFF only once, before the loop, in a while (1) loop, and copies
        // the test of a while loop to its end.
    find:
        value = list[i];
        if (value != D_801C5B4C_VALUE_FF) {
            i++;
            goto find;
        }
        index = 0;
        entry = D_801C5B28->unk90;
    search:
        if (entry->unk0[0] != 0) {
            entry++;
            index++;
            goto search;
        }
        list[i] = index;
        // unk0 holds addresses as s32. The match needs the offset read into the local before the address is added.
        value = D_801C5B40[1];
        value += (s32)D_801C5B40;
        entry->unk0[0] = PSX_KUSEG_AS(value, D_801C5B3C->unk0[D_801C5B24->unk43]);
        D_801C5B30->unk18++;
        func_80191014(index);
        entry->unk50[3].word = D_801C5B3C->unk50[3].word;
        entry->unk50[4].word = D_801C5B3C->unk50[4].word;
        entry->unk50[5].word = D_801C5B3C->unk50[5].word;
        entry->unk50[0].word = D_801C5B3C->unk50[0].word;
        entry->unk50[1].word = D_801C5B3C->unk50[1].word;
        entry->unk50[2].word = D_801C5B3C->unk50[2].word;
        entry->unk18.bytes[0] = D_801C5B3C->unk18.bytes[0];
        entry->unk48 = D_801C5B3C->unk48;
        entry->unk18.bytes[3] = D_801C5B3C->unk18.bytes[3];
        // The match needs i cleared before the pointers are set, and the pointer walks.
        i = 0;
        src = D_801C5B3C->unkB0.words;
        dst.words = entry->unkB0.words;
        for (; i < D_801C5B3C_STRUCT_UNKB0_COUNT; i++) {
            *dst.words++ = *src++;
        }
        current = D_801C5B3C;
        entry->unk14 = current->unk12;
        entry->unk16 = current->unk14;
        // The match needs the cast for an unsigned load; func_801A7694 needs the field to be signed.
        dst.word = (u16)D_801C5B30->unk0;
        D_801C5B30->unk0 = dst.word + 1;
        entry->unk12 = dst.word;
        D_801C5B3C = entry;
        saved.ptr = current;
        value = entry->unk18.bytes[0];
        D_801A8D5C[value]();
        func_80193470();
        D_801C5B3C = saved.ptr;
    }
    D_801C5B20->unkF0.fields.unkC.structPtr = entry;
    D_801C5B40 += 2;
}

void func_801A4754(void) {
    func_801A4544();
    D_801C5B20->unkF0.fields.unkC.structPtr->unk12 = *D_801C5B40++;
}

void func_801A4794(void) {
    s32 remaining = D_801C5B30->unk40.parts.unk1;
    s32 i;

    // The match needs the separate countdown; comparing i with the count adds instructions.
    for (i = 0; remaining > 0; i++) {
        remaining--;
        func_801A4544();
        D_801C5B20->unkF0.fields.unkC.structPtr->unk18.bytes[3] = D_801C5B30->unk48[i];
        D_801C5B40 -= 2;
    }
    D_801C5B40 += 2;
}

void func_801A4844(void) {
    D_801C5B3C_Struct *current;
    D_801C5B3C_Struct *previous;

    func_801A4544();
    current = D_801C5B20->unkF0.fields.unkC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

void func_801A488C(void) {
    BattleEffectSlot *slot;
    func_801A488C_value value;
    s32 index;

    switch (D_801C5B24->unk4A >> 12) {
    case 0:
        index = D_801C5B3C->unk18.bytes[3];
        slot = D_801C5B30->unk60[index];
        value.ptr = slot->unk08C;
        if (value.ptr != NULL) {
            D_801C5B30->unk174[0] = index;
            D_801C5B30->unk17A = 1;
            // The match needs the byte offset divided as unsigned in its own statement; subtracting the slot pointers
            // divides as signed.
            slot = func_800B36E8(slot);
            value.ptr = D_800EF2D0;
            value.word = (u8 *)slot - (u8 *)value.ptr;
            value.word /= sizeof(BattleEffectSlot);
            D_801C5B3C->unk18.bytes[3] = value.word;
            D_801C5B30->unk48[0] = value.word;
            D_801C5B30->unk40.parts.unk1 = 1;
        } else {
            D_801C5B30->unk17A = 0;
        }
        D_801C5B40++;
        break;
    case 1:
        slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
        value.ptr = slot->unk08C;
        if (value.ptr != NULL) {
            // The match needs the loop to count down.
            for (value.word = D_801C5B30->unk17A = D_801C5B30->unk40.parts.unk1; value.word > 0; value.word--) {
                D_801C5B30->unk174[value.word - 1] = D_801C5B30->unk48[value.word - 1];
            }
            slot = func_800B36E8(slot);
            value.ptr = D_800EF2D0;
            value.word = (u8 *)slot - (u8 *)value.ptr;
            value.word /= sizeof(BattleEffectSlot);
            D_801C5B3C->unk18.bytes[3] = value.word;
            D_801C5B30->unk48[0] = value.word;
            D_801C5B30->unk40.parts.unk1 = 1;
        } else {
            D_801C5B30->unk17A = 0;
        }
        D_801C5B40++;
        break;
    }
}

static void func_801A4A50(void) {
    s32 index = D_801C5B20->unkF0.fields.unk0.word;

    D_801C5B3C->unkC[index] = 0;
    D_801C5B3C->unk44[index] = 0;
}

void func_801A4A7C(void) {
    D_801C5B3C->unk18.bytes[0] = D_801C5B40[1];
    D_801C5B3C->unkB0.parts.unk0 = D_801C5B40[2];
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    D_801C5B40 += 3;
}

void func_801A4AFC(void) {
    s32 value = D_801C5B40[1]; // the match needs this local reused for the script value and the height difference
    s32 index;
    D_801C5B3C_Struct *target;

    D_801C5B3C->unk18.bytes[0] = value;
    index = D_801C5B40[2];
    D_801C5B3C->unkB0.parts.unk0 = index;
    target = func_8019123C(index);
    if (value == FUNC_801A4AFC_VALUE_3) {
        D_801C5B3C->unk50[5].word =
            func_801921F4(target->unk94.vx, target->unk94.vz, D_801C5B3C->unk94.vx, D_801C5B3C->unk94.vz) << 16;
        D_801C5B3C->unk50[3].word = D_801C5B20->unkF0.fields.unkC.word << 16;
        value = D_801C5B3C->unk94.vy - target->unk94.vy;
        D_801C5B3C->unk50[4].word = value << 16;
    }
    D_801A8D5C[D_801C5B3C->unk18.bytes[0]]();
    D_801C5B40 += 3;
}

void func_801A4C04(void) {
}

void func_801A4C0C(void) {
    func_80191818(D_801C5B40[1]);
    D_801C5B3C->unk1E = 1;
    D_801C5B40 += 2;
}

void func_801A4C60(void) {
    func_801A4C0C();
    D_801C5B3C->unk1C = 0x16;
}

void func_801A4C8C(void) {
    func_801A4C0C();
    D_801C5B3C->unk1E = 2;
    D_801C5B3C->unkB8[0].word = *D_801C5B40++;
}

void func_801A4CD4(void) {
    func_801A4C0C();
    D_801C5B3C->unk1E = D_801C5B24->unk4A >> 12;
}

void func_801A4D0C(void) {
    func_801A4C0C();
    D_801C5B3C->unk1E = 9;
}

void func_801A4D38(void) {
    func_801A4C0C();
    D_801C5B3C->unk1C = 5;
}

void func_801A4D64(void) {
    func_801A4C0C();
    D_801C5B3C->unk1C = 6;
}

void func_801A4D90(void) {
    s32 mask = D_801C5B24->unk4A >> 9;
    s32 value = D_801C5B3C->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801C5B3C->unkDE = value;
    D_801C5B40++;
}

void func_801A4DD0(void) {
    s32 value = D_801C5B24->unk4A >> 9;

    if (value & D_801C5B3C_STRUCT_UNKDE_MASK_3) {
        D_801C5B3C->unkDE = value;
    } else {
        D_801C5B3C->unkDE |= value;
    }
    D_801C5B40++;
}

void func_801A4E30(void) {
    s32 mask = D_801C5B24->unk4A >> 9;
    s32 value = D_801C5B3C->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_801A4D90.
    value |= mask;
    D_801C5B3C->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801C5B40 update.
    dest = &D_801C5B3C->unkB8[2].half[0];
    *dest = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A4E74(void) {
    D_801C5B3C->unkCA |= D_801C5B3C_STRUCT_UNKCA_FLAG_8000;
    D_801C5B40++;
}

void func_801A4E9C(void) {
    D_801C5B3C->unkCA &= ~D_801C5B3C_STRUCT_UNKCA_FLAG_8000;
    D_801C5B40++;
}

void func_801A4EC4(void) {
    func_8019114C(D_801C5B24->unk42);
    D_801C5B40++;
}

void func_801A4F00(void) {
    func_8019114C(D_801C5B24->unk42);
    D_801C5B40++;
}

void func_801A4F3C(void) {
    func_801911AC(D_801C5B24->unk42);
    D_801C5B40++;
}

void func_801A4F78(void) {
    D_801C5B3C->unkCA = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A4F9C(void) {
}

void func_801A4FA4(void) {
}

void func_801A4FAC(void) {
}

void func_801A4FB4(void) {
    BattleEffectSlot *slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];

    if (!(D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000)) {
        slot->flags |= BATTLE_SLOT_FLAG_UNK20;
        D_801C5B28->unk7C = func_800BC060(slot, D_801C5B24->unk4C, 4, D_801C5B28->unk7C);
    } else {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK20;
    }
    D_801C5B40++;
}

void func_801A5060(void) {
    D_801C5B3C_Struct *source = func_8019123C(D_801C5B40[1]);
    s32 color;
    s32 green;
    s32 blue;
    s32 *dest;

    color = source->unk94.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = source->unk94.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = source->unk94.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs a pointer to the field; a direct load is moved before the D_801C5B40 update.
    dest = &D_801C5B3C->unkCC;
    D_801C5B40 += 2;
    // The match needs the kept top byte in blue, as in func_801A5140.
    blue = *dest & D_801C5B3C_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_801A5140(void) {
    s32 color;
    s32 green;
    s32 blue;

    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        color = D_801C5B40[1];
        D_801C5B40 += 2;
        green = color << 8;
        blue = color << 16;
    } else {
        color = D_801C5B40[1];
        green = D_801C5B40[2];
        blue = D_801C5B40[3];
        D_801C5B40 += 4;
        green <<= 8;
        blue <<= 16;
    }
    color = color | green | blue;
    // The match needs the kept top byte in blue; a single expression gives other registers.
    blue = D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_MASK_FF000000;
    D_801C5B3C->unkCC = color | blue;
}

void func_801A51CC(void) {
    D_801C5B3C_Struct *source = func_8019123C(D_801C5B40[1]);
    s32 scale = source->unk8C.vx;
    s32 color = source->unk94.vx * scale / 256;
    s32 green = source->unk94.vy * scale / 256;
    s32 blue = source->unk94.vz * scale / 256;
    s32 *dest;

    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs a pointer to the field; a direct load is moved before the D_801C5B40 update.
    dest = &D_801C5B3C->unkCC;
    D_801C5B40 += 2;
    // The match needs the kept top byte in blue, as in func_801A5140.
    blue = *dest & D_801C5B3C_STRUCT_UNKCC_MASK_FF000000;
    *dest = color | blue;
}

void func_801A52F0(void) {
    s32 color;
    s32 green;
    s32 blue;

    color = D_801C5B3C->unk8C.vx;
    if (color > 0xFF) {
        color = 0xFF;
    } else if (color < 0) {
        color = 0;
    }
    green = D_801C5B3C->unk8C.vy;
    if (green > 0xFF) {
        green = 0xFF;
    } else if (green < 0) {
        green = 0;
    }
    blue = D_801C5B3C->unk8C.vz;
    if (blue > 0xFF) {
        blue = 0xFF;
    } else if (blue < 0) {
        blue = 0;
    }
    green <<= 8;
    blue <<= 16;
    color = color | green | blue;
    // The match needs the kept top byte in blue, as in func_801A5140.
    blue = D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_MASK_FF000000;
    D_801C5B3C->unkCC = color | blue;
    D_801C5B40++;
}

void func_801A53CC(void) {
    s32 value = D_801C5B24->unk4A >> 9;

    if (value < 4) {
        value <<= 5;
        value |= D_801C5B3C->unk8C.pad & D_801C5B3C_STRUCT_UNK92_MASK_19F;
        D_801C5B3C->unk8C.pad = value;
        D_801C5B3C->unkCC |= D_801C5B3C_STRUCT_UNKCC_FLAG_2000000;
    } else {
        value = D_801C5B3C->unk8C.pad;
        // The match needs the 16-bit mask; ~0x60 is loaded into a register instead.
        value &= D_801C5B3C_STRUCT_UNK92_MASK_FF9F;
        value |= D_801C5B3C_STRUCT_UNK92_FLAG_20;
        D_801C5B3C->unkCC &= ~D_801C5B3C_STRUCT_UNKCC_FLAG_2000000;
        D_801C5B3C->unk8C.pad = value;
    }
    D_801C5B40++;
}

void func_801A5460(void) {
    s32 value = D_801C5B40[1];
    s32 high;

    D_801C5B40 += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801C5B3C->unk94.pad = D_801C5B30->unk1C + value + high;
}

void func_801A54A8(void) {
    s16 value = D_801C5B40[1];
    // The match needs this second local; shifting value itself fills the delay slot of the first call differently.
    s32 bank = value;
    s32 position;
    s32 offset; // The match needs this reused for the top four bits of unk4A.
    s32 *copy;
    D_801C5B3C_Struct *source;

    func_80191B08(value & 0xFF);
    D_801C5B20->unkF0.fields.unk0.word = D_801C5B20->unkF0.fields.unkC.word;
    // The match needs copy; indexing D_801C6A8C directly loads its address too late.
    copy = D_801C6A8C;
    D_801C5B20->unkF0.pointers.unk8 = (u16 *)&copy[(bank >> 8) * FUNC_801A5874_COUNT];
    position = D_801C5B40[2];
    offset = position & 0xFF;
    // The match needs this line before the store to unkC; after it, position gets another register.
    D_801C5B20->unkF0.pointers.unk0 += offset;
    D_801C5B20->unkF0.pointers.unkC = position;
    D_801C5B20->unkF0.pointers.unk8 += offset;
    offset = D_801C5B24->unk4A >> 12;
    switch (offset) {
    case 1:
        D_801C5B20->unkF0.pointers.unk4 = D_801C5B40[3];
        source = func_8019123C(D_801C5B40[4]);
        func_80191CC4(source->unk8C.vx, source->unk8C.vy, source->unk8C.vz);
        D_801C5B40 += 5;
        break;
    case 2:
        D_801C5B20->unkF0.pointers.unk4 = D_801C5B40[3];
        func_80191CC4(D_801C5B3C->unk8C.vx, D_801C5B3C->unk8C.vy, D_801C5B3C->unk8C.vz);
        D_801C5B40 += 4;
        break;
    default:
        D_801C5B20->unkF0.pointers.unk4 = 256;
        func_80191CC4(D_801C5B3C->unk8C.vx, D_801C5B3C->unk8C.vy, D_801C5B3C->unk8C.vz);
        D_801C5B40 += 3;
        break;
    }
}

void func_801A5620(void) {
}

void func_801A5628(void) {
}

void func_801A5630(void) {
    // The four bytes of the colour are read as one word.
    u32 color = *(u32 *)&D_800E3D10;
    SVECTOR *offset;
    s32 channel;
    s32 red;
    s32 green;
    s32 blue;
    u32 *dest;

    if (D_801C5B24->unk4A >> 9) {
        offset = &D_801C5B3C->unk8C;
    } else {
        offset = &D_801C5B3C->unk94;
    }
    // The match needs channel shared by all three colours; separate expressions give other registers.
    channel = color & 0xFF;
    red = channel - 0x80;
    // The match needs the cast; without it this is a logical shift.
    channel = (s32)(color & 0xFF00) >> 8;
    green = channel - 0x80;
    channel = (color >> 16) & 0xFF;
    blue = channel - 0x80;
    D_801C5B20->unkF0.fields.unk0.word = offset->vx + red;
    D_801C5B20->unkF0.fields.unk4 = offset->vy + green;
    D_801C5B20->unkF0.fields.unk8 = offset->vz + blue;
    func_80192124();
    // The match needs a pointer to the field; a direct store is moved after the D_801C5B40 update.
    dest = &D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]]->unk028.word;
    *dest = D_801C5B20->unkF0.fields.unkC.word;
    D_801C5B40++;
}

void func_801A5718(void) {
    BattleTint *tint;
    s32 level;
    s32 color;
    s32 count;

    D_801C5B20->unkF0.fields.unk0.word = D_801C5B3C->unk94.vx;
    D_801C5B20->unkF0.fields.unk4 = D_801C5B3C->unk94.vy;
    D_801C5B20->unkF0.fields.unk8 = D_801C5B3C->unk94.vz;
    func_80192124();
    color = D_801C5B20->unkF0.fields.unkC.word;
    level = D_801C5B3C->unk8C.vx << 4;
    if (level < 0) {
        level = 0;
    } else if (level > 0x1000) {
        level = 0x1000;
    }
    tint = D_800EF738;
    // The match needs a loop that counts down and walks a pointer.
    for (count = 4; count > 0; count--) {
        tint->level = level;
        // The three colour bytes and the padding after them are written as one word.
        *(s32 *)&tint->r = color;
        tint++;
    }
    D_801C5B40++;
}

void func_801A57E0(s32 arg0, s32 *arg1, s16 *arg2) {
    // The match needs these two sums done on integers; indexing arg2 swaps the operands of the add.
    D_801C5B3C->unkB8[0].ptr = (s16 *)(D_801C5B40[1] * sizeof(s16) + (intrptr_t)arg2);
    D_801C5B3C->unkB8[1].ptr = (s16 *)(D_801C5B40[2] * sizeof(s16) + (intrptr_t)arg2);
    // The match needs arg2 reused here; indexing D_801C6A8C directly gives other registers.
    arg2 = (s16 *)D_801C6A8C;
    D_801C5B3C->unkB8[2].ptr = &arg2[D_801C5B40[3]];
    D_801C5B3C->unkB8[3].word = D_801C5B40[4];
    func_801911E8(29);
    D_801C5B40 += 5;
}

void func_801A586C(void) {
}

void func_801A5874(s32 arg0, s32 *arg1, s32 *arg2) {
    s16 *operands = D_801C5B40;
    s32 *copy = D_801C6A8C;
    s32 i;

    arg1 += operands[1] * FUNC_801A5874_COUNT;
    arg2 += operands[2] * FUNC_801A5874_COUNT;
    copy += operands[1] * FUNC_801A5874_COUNT;
    // The match needs all three pointers walked; indexing them changes the registers.
    for (i = 0; i < FUNC_801A5874_COUNT; i++) {
        s32 value = *arg2++;

        *copy = value;
        *arg1++ = value;
        copy++;
    }
    D_801C5B40 += 3;
}

void func_801A58E0(void) {
    if (D_801C6A08 == 0) {
        s32 value = D_801C5B24->unk4A; // The match needs this reused for the rectangle's index.

        if (value & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
            value = D_801C5B40[1];
            // The match needs the byte offset added first; indexing unk98 swaps the operands.
            func_800BB024(GET_OFFSET(RECT, D_801C5B28->unk98, value * sizeof(RECT)), D_801C5B28->unkB4);
            D_801C5B40 += 2;
        } else if (value & D_801C5B24_STRUCT_UNK4A_FLAG_4000) {
            value = D_801C5B40[1];
            func_800BB024(GET_OFFSET(RECT, D_801C5B28->unk98, value * sizeof(RECT)),
                          // The match needs the pointer added first; GET_OFFSET swaps the operands.
                          (u16 *)((u8 *)D_801C55BC[D_801C5B40[2] & 0x7F] + (D_801C5B40[3] << 12)));
            D_801C5B40 += 4;
        } else if (value & D_801C5B24_STRUCT_UNK4A_FLAG_2000) {
            // The rectangle is stored in the script itself.
            func_800BB024((RECT *)&D_801C5B40[1], D_801C5B28->unkB4);
            D_801C5B40 += 5;
        } else {
            func_801A5CA8();
        }
    } else {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    }
}

static void func_801A5A2C(s32 arg0) {
    func_801A5D34(arg0);
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5A4C);

void func_801A5ABC(void) {
    D_801C5B40 += 4;
}

void func_801A5AD4(void) {
    D_801C5B40 += 3;
}

void func_801A5AEC(void) {
    D_801C5B40 += 5;
}

void func_801A5B04(void) {
}

void func_801A5B0C(void) {
    s32 value = D_801C5B40[1];

    if (value != -1) {
        func_80191B74(value);
        D_801C5B3C->unk8C.pad = D_801C5B20->unkF0.fields.unkC.word;
        D_801C5B3C->unk9E = D_801C5B20->unkF0.fields.unk8;
        D_801C5B3C->unk94.pad = func_80191BEC(value);
    } else {
        D_801C5B3C->unk8C.pad = 0;
        D_801C5B3C->unk94.pad = 0;
        D_801C5B3C->unk9E = 0;
    }
    D_801C5B40 += 2;
}

void func_801A5BB4(void) {
    D_801C5B3C->unk8C.pad = D_801C5B40[1];
    D_801C5B3C->unk94.pad = D_801C5B40[2];
    D_801C5B40 += 3;
}

void func_801A5BE4(void) {
    D_801C5B20->unkF0.fields.unk0.word = D_801C5B40[1];
    D_801C5B20->unkF0.fields.unk4 = D_801C5B40[2];
    func_8019BCE8();
    D_801C5B40 += 3;
}

void func_801A5C3C(void) {
}

void func_801A5C44(void) {
}

void func_801A5C4C(void) {
    // The script holds the byte offset of a rectangle and the position that follows it.
    s16 *data = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);

    func_800BB140((RECT *)data, data[4], data[5]);
    D_801C5B40 += 2;
}

void func_801A5CA0(void) {
}

static s32 func_801A5CA8(void) {
    s32 result;

    func_80191A44(D_801C5B40[1]);
    result = func_80191950(D_801C5B20->unkF0.fields.unk0.rectPtr, D_801C5B20->unkF0.fields.unkC.halfPtr);
    if (result == 0) {
        D_801C5B40 += 2;
    } else {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    }
    return result;
}

static s32 func_801A5D34(s32 arg0) {
    if (D_801C6A08 == 0) {
        func_80191B08(D_801C5B40[1]);
        arg0 = func_80191950(D_801C5B20->unkF0.fields.unk0.rectPtr, D_801C5B20->unkF0.fields.unkC.halfPtr);
        if (arg0 == 0) {
            D_801C5B40 += 2;
        } else {
            D_801C5B24->unk3E = D_801C5B3C->unkC8;
        }
    } else {
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
    }
    return arg0;
}

void func_801A5DD4(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    s32 *src;
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801C5B3C->unk94, &matrix->mtx);
    // The match needs both translations copied through pointers.
    src = D_801C5CCC[0].mtx.t;
    dst = matrix->mtx.t;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    MulMatrix2(&D_801C5CCC[0].mtx, &matrix->mtx);
    // matrix is one of the slots 1 to 63 of D_801C5CCC, so matrix[2] is another slot of that array.
    // For slots 62 and 63 the original writes past its end. The match needs the store made through
    // a pointer; assigning the element directly lets gcc load D_801C5B40 before the store.
    cell = &matrix[2].mtx.m[1][1];
    *cell = 0;
    D_801C5B40 += 2;
}

void func_801A5E58(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    s32 *last;
    s16 *cell;

    SetRotMatrix(&D_801C5CCC[0].mtx);
    SetTransMatrix(&D_801C5CCC[0].mtx);
    RotTrans(&D_801C5B3C->unk94, (VECTOR *)matrix->mtx.t, &D_801C5B20->unkF0.fields.unk0.word);
    matrix->words[0] = D_801C5CCC[0].words[0];
    matrix->words[1] = D_801C5CCC[0].words[1];
    matrix->words[2] = D_801C5CCC[0].words[2];
    matrix->words[3] = D_801C5CCC[0].words[3];
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801C5B28 and D_801C5B40 before the stores.
    last = &matrix->words[4];
    *last = D_801C5CCC[0].words[4];
    cell = &matrix->parts.unk12;
    *cell = D_801C5B28->unk2;
    D_801C5B40 += 2;
}

void func_801A5F2C(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    // The match needs this read in its own statement, before D_801C5B3C is loaded.
    s32 mode = D_801C5B24->unk4A >> 12;
    s32 *z;
    s16 *cell;

    MulMatrix0(&D_801C5CCC[0].mtx, func_801914A0(&D_801C5B3C->unk8C, mode), &matrix->mtx);
    matrix->mtx.t[0] = D_801C5B3C->unk94.vx;
    matrix->mtx.t[1] = D_801C5B3C->unk94.vy;
    // The match needs these two stores made through pointers; assigning the fields directly lets gcc
    // load D_801C5B28 and D_801C5B40 before the stores.
    z = &matrix->mtx.t[2];
    *z = D_801C5B3C->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801C5B28->unk2;
    D_801C5B40 += 2;
}

void func_801A5FE4(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    s16 *cell;

    SetRotMatrix(&D_801C5CCC[0].mtx);
    SetTransMatrix(&D_801C5CCC[0].mtx);
    RotTrans(&D_801C5B3C->unk94, (VECTOR *)matrix->mtx.t, &D_801C5B20->unkF0.fields.unk0.word);
    MulMatrix0(&D_801C5CCC[0].mtx, func_801914A0(&D_801C5B3C->unk8C, D_801C5B24->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801C5B40 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801C5B40 += 2;
}

void func_801A6098(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    D_801C5CCC_Struct *entry = func_80191414(D_801C5B40[2]);
    D_801C5CCC_Struct *base = D_801C5CCC; // the match needs the address in a local
    s32 *dst;
    s16 *cell;

    RotMatrix(&D_801C5B3C->unk8C, &matrix->mtx);
    MulMatrix(&matrix->mtx, &base->mtx);
    MulMatrix(&matrix->mtx, &entry->mtx);
    // The match needs the translation written through a pointer.
    dst = matrix->mtx.t;
    dst[0] = D_801C5B3C->unk94.vx;
    dst[1] = D_801C5B3C->unk94.vy;
    dst[2] = D_801C5B3C->unk94.vz;
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801C5B40 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801C5B40 += 3;
}

void func_801A616C(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    // The match needs this read in its own statement, before D_801C5B3C is loaded.
    s32 mode = D_801C5B24->unk4A >> 12;
    // The rotation is copied a word at a time, which a plain MATRIX has no fields for.
    D_801C5CCC_Struct *rotation = (D_801C5CCC_Struct *)func_801914A0(&D_801C5B3C->unk8C, mode);
    s32 *dst;
    s16 *cell;

    matrix->words[0] = rotation->words[0];
    matrix->words[1] = rotation->words[1];
    matrix->words[2] = rotation->words[2];
    matrix->words[3] = rotation->words[3];
    // The match needs these three stores made through pointers; assigning the fields directly lets gcc
    // load D_801C5B3C, D_801C5B28 and D_801C5B40 before the stores.
    dst = &matrix->words[4];
    *dst = rotation->words[4];
    matrix->mtx.t[0] = D_801C5B3C->unk94.vx;
    matrix->mtx.t[1] = D_801C5B3C->unk94.vy;
    dst = &matrix->mtx.t[2];
    *dst = D_801C5B3C->unk94.vz;
    cell = &matrix->parts.unk12;
    *cell = D_801C5B28->unk2;
    D_801C5B40 += 2;
}

void func_801A624C(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    s16 *cell;

    SetRotMatrix(&D_801C5CCC[0].mtx);
    SetTransMatrix(&D_801C5CCC[0].mtx);
    RotTrans(&D_801C5B3C->unk94, (VECTOR *)matrix->mtx.t, &D_801C5B20->unkF0.fields.unk0.word);
    RotMatrix(&D_801C5B3C->unk8C, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801C5B40 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801C5B40 += 2;
}

void func_801A62DC(void) {
    D_801C5B40 += 2;
}

void func_801A62F4(void) {
    s32 index = D_801C5B40[1];
    D_801C5B3C_Struct *target = func_8019123C(index);
    D_801C5CCC_Struct *matrix = func_80191384();
    func_801A62F4_saved saved;
    MATRIX *parent;
    MATRIX *local;

    // func_80191384 works on the entry D_801C5B3C points at, so it is switched to target and back.
    saved.ptr = D_801C5B3C;
    D_801C5B3C = target;
    if (index == 0) {
        parent = &D_801C5CCC[0].mtx;
    } else {
        parent = &func_80191384()->mtx;
    }
    D_801C5B3C = saved.ptr;
    saved.word = D_801C5B40[2];
    local = &matrix->mtx;
    if (saved.word != 0) {
        // The script holds a byte offset into the entry. GET_OFFSET adds the operands in the wrong order for the match.
        local = (MATRIX *)((u8 *)D_801C5B3C + saved.word);
    }
    CompMatrix(parent, local, &matrix->mtx);
    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000) {
        matrix->parts.unk12 = D_801C5B28->unk2;
    } else {
        matrix->parts.unk12 = 0;
    }
    D_801C5B40 += 3;
}

void func_801A63EC(void) {
    D_801C5B3C_Struct *target = func_8019123C(D_801C5B40[1]);
    D_801C5B3C_Struct *entry = D_801C5B3C;
    s16 *cell;
    s32 offset;
    MATRIX *src;
    MATRIX *dst;

    // func_80191384 works on the entry D_801C5B3C points at, so it is switched to target and back.
    D_801C5B3C = target;
    // The match needs both offsets read through a pointer; indexing D_801C5B40 directly lets gcc read
    // them before the stores to D_801C5B3C.
    cell = &D_801C5B40[2];
    offset = *cell;
    if (offset == 0) {
        src = &func_80191384()->mtx;
    } else {
        src = (MATRIX *)((u8 *)target + offset); // the script holds a byte offset into the entry
    }
    D_801C5B3C = entry;
    cell = &D_801C5B40[3];
    offset = *cell;
    if (offset == 0) {
        dst = &func_80191384()->mtx;
    } else {
        dst = (MATRIX *)((u8 *)entry + offset);
    }
    func_80191620(dst, src);
    D_801C5B40 += 4;
}

void func_801A64A8(void) {
    s32 value = D_801C5B40[1];

    D_801C5B40 += 2;
    D_801C5B3C->unk9C = value;
}

void func_801A64CC(void) {
    D_801C5B3C_Struct *from;
    D_801C5B3C_Struct *to;
    D_801C5CCC_Struct *matrix;
    s16 *cell;

    if (D_801C5B40[1] == 0) {
        from = D_801C5B3C;
    } else {
        from = func_8019123C(D_801C5B40[1]);
    }
    if (D_801C5B40[2] == 0) {
        to = D_801C5B3C;
    } else {
        to = func_8019123C(D_801C5B40[2]);
    }
    matrix = func_80191384();
    func_80192748(&from->unk94, &to->unk94, &matrix->mtx);
    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_1000) {
        matrix->mtx.t[0] = to->unk94.vx;
        matrix->mtx.t[1] = to->unk94.vy;
        matrix->mtx.t[2] = to->unk94.vz;
    } else {
        matrix->mtx.t[0] = from->unk94.vx;
        matrix->mtx.t[1] = from->unk94.vy;
        matrix->mtx.t[2] = from->unk94.vz;
    }
    CompMatrix(&D_801C5CCC[0].mtx, &matrix->mtx, &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801C5B40 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801C5B40 += 3;
}

void func_801A6610(void) {
    MATRIX *base = &D_801C5C8C.mtx;
    MATRIX *local = &D_801C5B20->unk20.mtx;
    D_801C5CCC_Struct *result = D_801C670C;
    VECTOR *vec;

    result += D_801C5B40[1];
    RotMatrix(&D_801C5B3C->unk8C, local);
    // The match needs these three calls wrapped in a do { } while (0).
    do {
        MulMatrix0(base, local, &result->mtx);
        SetRotMatrix(base);
        SetTransMatrix(base);
    } while (0);
    vec = (VECTOR *)result->mtx.t;
    RotTrans(&D_801C5B3C->unk94, vec, &D_801C5B20->unkF0.vec.vx);
    // The match needs unk12 reached through vec, so the distance between the two is taken from the struct.
    *(s16 *)((u8 *)vec + (u32)&((D_801C5CCC_Struct *)0)->parts.unk12 - (u32)((D_801C5CCC_Struct *)0)->mtx.t) = 0;
    D_801C5B40 += 2;
}

void func_801A66EC(void) {
    D_801C5CCC_Struct *matrix = func_80191384();
    D_801C5CCC_Struct *base = D_801C670C;
    s16 *cell;

    // The match needs the index added in its own statement; indexing the array
    // directly makes gcc load the index before the address.
    base += D_801C5B40[1];
    SetRotMatrix(&base->mtx);
    SetTransMatrix(&base->mtx);
    RotTrans(&D_801C5B3C->unk94, (VECTOR *)matrix->mtx.t, &D_801C5B20->unkF0.fields.unk0.word);
    MulMatrix0(&base->mtx, func_801914A0(&D_801C5B3C->unk8C, D_801C5B24->unk4A >> 12), &matrix->mtx);
    // The match needs the store made through a pointer; assigning the field directly lets gcc load
    // D_801C5B40 before the store.
    cell = &matrix->parts.unk12;
    *cell = 0;
    D_801C5B40 += 3;
}

void func_801A67B8(void) {
}

void func_801A67C0(void) {
}

void func_801A67C8(void) {
}

void func_801A67D0(void) {
    s32 x = D_801C5B40[1];
    s32 y = D_801C5B40[2];
    s32 z = D_801C5B40[3];
    s32 baseX = D_801C5C7C.vx;
    s32 baseY = D_801C5C7C.vy;
    s32 baseZ;
    D_801C5B3C_Struct *entry = D_801C5B3C;

    // The match needs the first two D_801C5C7C fields read before the first store and vz after it.
    entry->unk50[0].word = (x - baseX) << 16;
    baseZ = D_801C5C7C.vz;
    entry->unk50[1].word = (y - baseY) << 16;
    entry->unk50[2].word = (z - baseZ) << 16;
    func_80193470();
    D_801C5B40 += 4;
}

#ifdef NON_MATCHING
void func_801A6858(void) {
    D_801C5B3C_Struct *entry = D_801C5B3C;
    D_801C5B3C_Struct *parent;
    // gte_ldtr copies whole registers, so the halfwords are widened here first.
    s32 x;
    s32 y;
    s32 z;

    D_801C5B3C = func_8019123C(D_801C5B40[1]);
    parent = func_8019123C(D_801C5B3C->unk9C);
    SetRotMatrix(func_801914A0(&parent->unk8C, D_801C5B40[2]));
    x = parent->unk94.vx;
    y = parent->unk94.vy;
    z = parent->unk94.vz;
    gte_ldtr(x, y, z);
    RotTrans(&D_801C5B3C->unk94, &D_801C5B20->unkF0.vec, &D_801C5B20->unkF0.vec.pad);
    entry->unk50[3].word = D_801C5B20->unkF0.vec.vx << 16;
    D_801C5B3C = entry;
    entry->unk50[4].word = D_801C5B20->unkF0.vec.vy << 16;
    entry->unk50[5].word = D_801C5B20->unkF0.vec.vz << 16;
    D_801A8D5C[entry->unk18.bytes[0]]();
    D_801C5B40 += 3;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6858);
#endif

void func_801A6974(void) {
    D_801C5B3C_Struct *target;
    BattleEffectSlot *slot;
    struct EffectAttachment *attach;
    func_801A6974_parent parent;
    D_801C5CCC_Struct *matrix;
    s16 *cell;
    s32 offset;
    s32 joint;
    s32 length;
    s32 scale;
    s32 value; // the match needs this local reused for the top bits of unk4A and the table index

    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_400) {
        slot = D_801C5B30->unk60[D_801C5B3C->unk18.bytes[3]];
        attach = &slot->unk060;
        parent.mtx = &slot->mtx;
    } else {
        target = func_8019123C(D_801C5B40[1]);
        parent.block = target->unkB8[1].unkBCPtr;
        if (parent.block == NULL) {
            goto skip; // Putting the code at skip here and returning breaks the match.
        }
        attach = (struct EffectAttachment *)&parent.block->unk10; // the block ends before unk00C, which isn't read here
        parent.mtx = NULL;
    }
    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_800) {
        offset = D_801C5B40[2];
        // The match needs this read through a pointer; indexing D_801C5B40 lets gcc move it after the update.
        cell = &D_801C5B40[3];
        length = *cell;
        D_801C5B40 += 4;
        joint = offset & 0xFF;
        offset = (u16)offset >> 8;
        scale = length << 4;
    } else {
        offset = 0;
        scale = 4096;
        joint = D_801C5B3C->unk8C.vx;
        D_801C5B40 += 2;
    }
    if (parent.mtx == NULL) {
        parent.view = &((func_801A6974_view *)D_801C5B20)->unk60;
        // The match needs the same local for this source and the matrix written below, which is why it is cast.
        matrix = (D_801C5CCC_Struct *)D_801C668C;
        parent.view->unk0.words[0] = matrix->words[0];
        parent.view->unk0.words[1] = matrix->words[1];
        parent.view->unk0.words[2] = matrix->words[2];
        parent.view->unk0.words[3] = matrix->words[3];
        // The match needs the last word stored through a cast; storing to words[4] lets gcc load D_801C5B3C first.
        *(s32 *)&parent.view->unk0.mtx.m[2][2] = matrix->words[4];
        parent.view->unk0.mtx.t[0] = D_801C5B3C->unk94.vx;
        parent.view->unk0.mtx.t[1] = D_801C5B3C->unk94.vy;
        parent.view->unk0.mtx.t[2] = D_801C5B3C->unk94.vz;
        parent.view->unk20.vx = target->unk8C.vx << 4;
        parent.view->unk20.vy = target->unk8C.vy << 4;
        parent.view->unk20.vz = target->unk8C.vz << 4;
        ScaleMatrix(parent.mtx, &parent.view->unk20);
    }
    func_800BC420(attach);
    parent.mtx = func_80192258(attach, joint, scale, parent.mtx);
    value = D_801C5B24->unk4A >> 12;
    switch (value) {
    case 2:
        if (offset == 0) {
            matrix = func_80191384();
        } else {
            // The match needs the pointer added first; GET_OFFSET swaps the operands.
            matrix = (D_801C5CCC_Struct *)((u8 *)D_801C5B3C + offset);
        }
        func_80191620(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801C5B20->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801C5B20->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801C5B20->unkF0.vec.vz;
        break;
    case 1:
        matrix = func_80191384();
        func_80191620(&matrix->mtx, parent.mtx);
        matrix->mtx.t[0] = D_801C5B20->unkF0.vec.vx;
        matrix->mtx.t[1] = D_801C5B20->unkF0.vec.vy;
        matrix->mtx.t[2] = D_801C5B20->unkF0.vec.vz;
        CompMatrix(&D_801C5CCC[0].mtx, &matrix->mtx, &matrix->mtx);
        matrix->parts.unk12 = 0;
        break;
    default:
        D_801C5B3C->unk50[3].word = D_801C5B20->unkF0.vec.vx << 16;
        D_801C5B3C->unk50[4].word = D_801C5B20->unkF0.vec.vy << 16;
        D_801C5B3C->unk50[5].word = D_801C5B20->unkF0.vec.vz << 16;
        value = D_801C5B3C->unk18.bytes[0];
        D_801A8D5C[value]();
        break;
    }
    return;

skip:
    if (D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_800) {
        D_801C5B40 += 4;
    } else {
        D_801C5B40 += 2;
    }
}

void func_801A6CE4(void) {
}

void func_801A6CEC(void) {
}

void func_801A6CF4(void) {
    D_801C5B3C->unkB8[1].ptr = NULL;
    D_801C5B3C->unkCC &= 0x2FFFFFF;
    D_801C5B3C->unkD8 = func_8019175C(D_801C5B40[1]);
    func_801911E8(1);
    D_801C5B40 += 2;
}

void func_801A6D70(void) {
    func_801A6CF4();
    D_801C5B3C->unk1C = 2;
}

void func_801A6D9C(void) {
    s16 *dest;

    func_801A6CF4();
    D_801C5B3C->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801C5B40 update.
    dest = &D_801C5B3C->unkB8[2].half[1];
    *dest = *D_801C5B40++;
}

void func_801A6DE4(void) {
    D_801C5B3C->unkCC = (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | 0x808080;
    D_801C5B3C->unkD8 = func_8019175C(D_801C5B40[2]);
    D_801C5B3C->unkB8[0].word = D_801C5B40[3] << 4;
    D_801C5B3C->unkB8[1].ptr = NULL;
    func_801911E8(D_801C5B40[1]);
    D_801C5B40 += 4;
}

void func_801A6E7C(void) {
    D_801C5B3C->unkB8[1].ptr = NULL;
    D_801C5B3C->unkCC &= 0x2FFFFFF;
    D_801C5B3C->unkD8 = func_8019175C(D_801C5B40[1]);
    func_801911E8(D_801C5B24->unk4A >> 9);
    D_801C5B40 += 2;
}

void func_801A6F04(void) {
    D_801C5B3C->unkB8[1].ptr = D_801C5B40 + 1;
    D_801C5B40 += 4;
}

void func_801A6F28(void) {
    D_801C5B3C_Struct *entry;
    D_801C5B3C_Struct *saved;
    s16 *args;
    s32 *file;
    func_801A6F28_from from;
    SVECTOR *to;
    s32 x;
    s32 y;
    s32 z;

    D_801C5B20->unk60.ptr = D_801C5B3C;
    D_801C5B3C = func_8019123C(D_801C5B40[1]);
    if (!(D_801C5B24->unk4A & D_801C5B24_STRUCT_UNK4A_FLAG_8000)) {
        args = D_801C5B3C->unkB8[1].ptr;
        entry = func_8019123C(args[0]);
        from.words = func_8019175C(args[1]);
        file = func_8019175C(args[2]);
        from.sv = GET_OFFSET(SVECTOR, from.words, from.words[5]);
        to = GET_OFFSET(SVECTOR, file, file[5]);
        // The match needs the index scaled to bytes in x and the pointer added first; indexing from or using
        // GET_OFFSET changes the code.
        x = D_801C5B40[2] * sizeof(SVECTOR);
        from.sv = (SVECTOR *)((u8 *)from.sv + x);
        to = (SVECTOR *)((u8 *)to + x);
        x = to->vx - from.sv->vx;
        D_801C5B20->unkD0.words[4] = x * entry->unk94.vx / 256 + from.sv->vx;
        x = to->vy - from.sv->vy;
        D_801C5B20->unkD0.words[5] = x * entry->unk94.vy / 256 + from.sv->vy;
        x = to->vz - from.sv->vz;
        D_801C5B20->unkD0.words[6] = x * entry->unk94.vz / 256 + from.sv->vz;
        x = D_801C5B3C->unk8C.vx << 4;
        D_801C5B20->unkD0.words[4] = D_801C5B20->unkD0.words[4] * x / 4096;
        x = D_801C5B3C->unk8C.vy << 4;
        D_801C5B20->unkD0.words[5] = D_801C5B20->unkD0.words[5] * x / 4096;
        x = D_801C5B3C->unk8C.vz << 4;
        D_801C5B20->unkD0.words[6] = D_801C5B20->unkD0.words[6] * x / 4096;
        entry = func_8019123C(D_801C5B3C->unk9C);
        x = (D_801C5B20->unkD0.words[4] + entry->unk94.vx) << 16;
        // The match needs this update between the first two sums.
        D_801C5B40 += 3;
        y = (D_801C5B20->unkD0.words[5] + entry->unk94.vy) << 16;
        z = (D_801C5B20->unkD0.words[6] + entry->unk94.vz) << 16;
    } else {
        entry = func_8019123C(D_801C5B3C->unk9C);
        from.mtx = func_801914A0(&entry->unk8C, D_801C5B40[3]);
        D_801C5B20->unk80.vec.vx = D_801C5B3C->unk8C.vx << 4;
        D_801C5B20->unk80.vec.vy = D_801C5B3C->unk8C.vy << 4;
        D_801C5B20->unk80.vec.vz = D_801C5B3C->unk8C.vz << 4;
        ScaleMatrix(from.mtx, &D_801C5B20->unk80.vec);
        from.mtx->t[0] = entry->unk94.vx;
        from.mtx->t[1] = entry->unk94.vy;
        from.mtx->t[2] = entry->unk94.vz;
        SetRotMatrix(from.mtx);
        SetTransMatrix(from.mtx);
        RotTrans(&D_801C5B3C->unk94, (VECTOR *)from.mtx->t, &D_801C5B20->unk80.vec.vx);
        SetTransMatrix(from.mtx);
        file = D_801C5B3C->unkD8;
        from.sv = GET_OFFSET(SVECTOR, file, file[5]);
        // The byte offset is needed here for the same reason as above.
        x = D_801C5B40[2] * sizeof(SVECTOR);
        RotTrans((SVECTOR *)((u8 *)from.sv + x), &D_801C5B20->unkF0.vec, &D_801C5B20->unkF0.vec.pad);
        D_801C5B40 += 4;
        x = D_801C5B20->unkF0.vec.vx << 16;
        y = D_801C5B20->unkF0.vec.vy << 16;
        z = D_801C5B20->unkF0.vec.vz << 16;
    }
    saved = D_801C5B20->unk60.ptr;
    D_801C5B3C = saved;
    saved->unk50[3].word = x;
    saved->unk50[4].word = y;
    saved->unk50[5].word = z;
    // The match needs x reused for the table index.
    x = saved->unk18.bytes[0];
    D_801A8D5C[x]();
}

void func_801A72B4(void) {
}

void func_801A72BC(void) {
}

void func_801A72C4(void) {
    D_801C5B3C_Struct *temp;

    D_801C5B3C->unkB8[0].word = D_801C5B40[1];
    func_801911E8(2);
    temp = D_801C5B3C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C5B40 += 2;
}

void func_801A732C(void) {
    func_801A72C4();
    D_801C5B3C->unk1C = 3;
}

void func_801A7358(void) {
    D_801C5B3C_Struct *temp;

    D_801C5B3C->unkB8[0].word = D_801C5B40[1];
    func_801911AC(D_801C5B24->unk42);
    temp = D_801C5B3C;
    temp->unk1C = 11;
    temp->unkCC = 0x40000000;
    D_801C5B40 += 2;
}

void func_801A73D0(void) {
    s32 index = D_801C5B40[1];
    D_801C5B3C_Struct *source;
    D_801C5B3C_Struct *entry;
    s32 value;

    D_801C5B3C->unkB8[0].word = index;
    source = func_8019123C(index);
    func_801911AC(D_801C5B24->unk42);
    entry = D_801C5B3C;
    entry->unk1C = 4;
    entry->unkCC = (entry->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) | D_801C5B3C_STRUCT_UNKCC_FLAG_20000000;
    value = source->unk8C.vy;
    D_801C5B3C->unkB8[1].word = func_801916D4(value);
    D_801C5B3C->unkB8[2].word = func_801916D4(value);
    D_801C5B3C->unkB8[3].word = func_801916D4(value);
    D_801C5B40 += 2;
}

void func_801A7498(void) {
    s32 red;
    s32 green;
    s32 blue;

    D_801C5B3C->unkB8[0].word = D_801C5B40[1];
    red = D_801C5B40[2];
    green = D_801C5B40[3] << 8;
    blue = D_801C5B40[4] << 16;
    D_801C5B3C->unkB8[1].word = red | green | blue;
    red = D_801C5B40[5];
    green = D_801C5B40[6] << 8;
    blue = D_801C5B40[7] << 16;
    D_801C5B3C->unkB8[2].word = red | green | blue;
    D_801C5B3C->unkCC = (D_801C5B3C->unkCC & D_801C5B3C_STRUCT_UNKCC_FLAG_2000000) |
                        D_801C5B3C_STRUCT_UNKCC_FLAG_8000000 | D_801C5B3C_STRUCT_UNKCC_FLAG_10000000 |
                        D_801C5B3C_STRUCT_UNKCC_FLAG_20000000;
    D_801C5B3C->unk1C = 26;
    D_801C5B3C->unk18.bytes[0] = 0;
    func_801911AC(D_801C5B24->unk42);
    D_801C5B40 += 8;
}

void func_801A7564(void) {
}

void func_801A756C(void) {
    s32 value = D_801C5B40[1];

    if (value == -1) {
        value = 0;
    }
    D_801C5B3C->unkE1 = value;
    D_801C5B40 += 2;
}

void func_801A75AC(void) {
    SetFarColor(D_801C5B3C->unk8C.vx, D_801C5B3C->unk8C.vy, D_801C5B3C->unk8C.vz);
    SetFogNear(D_801C5B3C->unk94.vx, D_801C5B3C->unk94.vy);
    D_801C5B40++;
}

void func_801A7614(void) {
    SetFarColor(D_801C5B3C->unk8C.vx, D_801C5B3C->unk8C.vy, D_801C5B3C->unk8C.vz);
    SetFogFar(D_801C5B3C->unk94.vx, D_801C5B3C->unk94.vy);
    D_801C5B40++;
}

#ifdef NON_MATCHING
void func_801A767C(void) {
    D_801C5B40 += 2;
}
#else
INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A767C);
#endif

void func_801A7694(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801C5B38->unk8.word;
    *word = 0x80000000;
    D_801C5B28->unk74.ptr = D_801C5B28->unk70;
    word = (s32 *)D_801C55BC[1];
    value = word[7];
    D_801C5B3C = D_801C5B28->unk90 = (D_801C5B3C_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801C5BCC;
    word = (s32 *)D_801C5B4C;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801C5BCC_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801C5B4C[0] = 0;
    D_801C5B30->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801C5B30->unk40.word;
    *word = 0;
    D_801C5B30->unk0 = -0x8000;
    D_801C5B30->unk2 = 0;
    D_801C5B30->unk1A = 0;
    D_801C5B38->unkC.word = 0x04000080;
    D_801C5B30->unk38 = 8;
    word = &D_801C5B30->unk14.word;
    *word = 0;
    D_801C5B30->unk3A = 0;
    D_801C6A08 = 0;
    D_801C6A09 = 0xFF;
    D_801C5B24->unk45 = 0;
    D_801C5B28->unkA2 = 0;
    D_801C5B30->unk168[2] = 0;
    D_801C5B30->unk168[1] = 0;
    D_801C5B30->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801C64CC;
    for (i = 0; i < D_801C64CC_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801C5B3C or walking it with a struct pointer doesn't match.
    word = D_801C5B3C->unk0;
    for (i = 0; i < D_801C5B30->unk38; i++) {
        *word = 0;
        word += sizeof(D_801C5B3C_Struct) / sizeof(s32);
    }
    func_80191014(0);
    D_801C5B3C->unk12 = 0;
    func_801A7AF4();
    // The match needs word for unk84 here, so its entries are indexed by hand.
    word = D_801C5B30->unk84[0].words;
    unkD8 = D_801C5B30->unkD8;
    unk120 = D_801C5B30->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801C5B30->unk60[i] = slot;
        // Each pair of halfwords is copied as one word.
        dst = &word[i * 2];
        dst[0] = *(s32 *)&slot->pos.vx;
        dst[1] = *(s32 *)&slot->pos.vz;
        dst = unk120[i];
        dst[0] = *(s32 *)&slot->unk094;
        dst[1] = *(s32 *)&slot->unk098;
        dst = unkD8[i];
        dst[0] = *(s32 *)&slot->unkC;
        dst[1] = *(s32 *)&slot->unk10;
    }
    // unk0 holds addresses as s32.
    D_801C5B3C->unk0[0] = (s32)D_801C5B28->unk94;
}

static void func_801A78C0(void) {
    D_801C5B38->unk0 = 1;
    func_801A7694();
}

void func_801A78EC(void) {
    func_801A78EC_value value;
    D_801C5B3C_Struct *entry;
    s32 *word;
    s32 i;

    if (D_801C5B28->unkD0 < D_801C5B28->unkD1) {
        value.ptr = D_801C5B40;
        entry = D_801C5B3C;
        D_801C5B28->unkD0++;
        func_801A7694();
        D_801C5B40 = value.ptr;
        D_801C5B3C = entry;
        // The match needs the pointer stepped here; indexing it moves the load.
        value.word = *++value.ptr;
        // The offset is in bytes.
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value.word);
        D_801C5B24->unk44 = 0;
        D_801C5B24->unk3E = 0;
    } else {
        // The byte list is filled a word at a time. Indexing word here makes the compiler fill it backwards.
        word = (s32 *)D_801C5B4C;
        value.word = -1;
        for (i = 0; i < D_801C5B4C_COUNT / 4; i++) {
            *word++ = value.word;
        }
        // unk8 is cleared through word because a direct store doesn't match.
        word = &D_801C5B38->unk8.word;
        *word = 0;
        D_801C5B40 = NULL;
        D_801C5B3C->unk0[0] = D_801C5B3C->unk0[1] = D_801C5B3C->unk0[2] = 0;
        D_801C5B24->unk3E = -1;
        D_801C5B30->unk18 = 0;
        D_801C5B30->unk1A = 4;
    }
}

void func_801A79FC(void) {
    s32 count = D_801C5B30->unk1A;

    if (count > 0) {
        D_801C5B30->unk1A = count - 1;
        return;
    }
    func_801A7AD4();
    if (D_801C5B28->unk70 != NULL) {
        D_801C5B28->unk74.ptr = NULL;
        D_801C5B28->unk70 = NULL;
    }
}

void func_801A7A60(void) {
    if (D_801C5B28->unkD0 >= D_801C5B28->unkD1) {
        // The offset is in bytes.
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
    } else {
        D_801C5B28->unkD0++;
        func_801A7AF4();
        D_801C5B40 += 2;
    }
}

static void func_801A7AD4(void) {
    s32 *unk8 = &D_801C5B38->unk8.word; // a D_801C5B38_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C5B38->unk0 = 0;
    D_801C5B30->unk1A = 0;
}

static void func_801A7AF4(void) {
    EffectAnimSet *animSet;
    EffectAnim *anim;
    func_801A7AF4_result result;
    BattleEffectSlot *entry;
    SubEntry *part;
    s16 *dest;
    s32 i;
    s32 count;
    s32 seen;
    s32 value; // The match needs this reused for the byte offset and the bit.

    value = D_801C5B28->unkD0;
    animSet = D_801C5B28->unkC0;
    value *= sizeof(EffectAnim);
    anim = animSet->anims;
    anim = GET_OFFSET(EffectAnim, anim, value);
    D_801C5B28->unkCC = anim;
    result.anim = anim;
    D_801C5B30->unk44 = animSet->slot;
    D_801C5B30->unk48[0] = animSet->anims->parts->half[0].unk0;
    for (i = 0, entry = D_800EF2D0, dest = D_801C5B30->unk4E; i < D_800EF2D0_COUNT; entry++, dest++, i++) {
        *dest = entry->flags;
    }
    seen = 0;
    count = 0;
    // The match needs this loop to count down.
    for (i = result.anim->unk010, part = result.anim->parts; i > 0; i--, part++) {
        result.word = part->half[0].unk0;
        value = 1;
        value <<= result.word;
        if (!(seen & value)) {
            D_801C5B30->unk48[count] = result.word;
            seen |= value;
            D_801C5B30->unkCC[result.word] = count;
            count++;
        }
    }
    D_801C5B3C->unk18.bytes[3] = D_801C5B30->unk48[0];
    D_801C5B30->unk40.parts.unk1 = count;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A7C00(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801C5B24->unk3E = 0;
    D_801C5B24->unk4C = D_801C5B24->unk38;
    D_801C5B24->unk44 = 0;
next_entry:
    value = D_801C5B4C[D_801C5B24->unk44];
    if (value == D_801C5B4C_VALUE_FF) {
        return;
    }
    if (D_801C5B24->unk45 == 0 || value & D_801C5B4C_FLAG_80) {
        D_801C5B24->unk42 = value & ~D_801C5B4C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801C5B3C = GET_OFFSET(D_801C5B3C_Struct, D_801C5B28->unk90,
                                D_801C5B24->unk42 * sizeof(D_801C5B3C_Struct));
        D_801C5B24->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801C5B3C->unk0[D_801C5B24->unk43];
            D_801C5B40 = (s16 *)script;
            if (PSX_IS_PTR(script)) {
                goto run_script;
            }
        script_done:
            D_801C5B24->unk43++;
        } while (D_801C5B24->unk43 < D_801C5B3C_STRUCT_UNK0_COUNT);
    }
    D_801C5B24->unk44++;
    goto next_entry;

run_script:
    value = D_801C5B3C->unkC[D_801C5B24->unk43];
    if (value > 0) {
        value -= D_801C5B3C->unkC8;
        D_801C5B3C->unkC[D_801C5B24->unk43] = value;
    } else {
    loop:
        value = *D_801C5B40;
        D_801C5B24->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801C5B24_STRUCT_UNK4A_MASK_1FF;
        D_801A9124[value]();
        if (D_801C5B24->unk3E == 0) {
            goto loop;
        }
        value = D_801C5B24->unk3E - D_801C5B3C->unkC8;
        D_801C5B3C->unkC[D_801C5B24->unk43] += value;
        D_801C5B24->unk3E = 0;
        D_801C5B3C->unk0[D_801C5B24->unk43] = (s32)D_801C5B40;
    }
    goto script_done;
}

void func_801A7DF8(void) {
    D_801C5B24->unk3E = (D_801C5B24->unk4A >> 9) << 7;
    D_801C5B40++;
}

static void func_801A7E24(void) {
    s32 i;
    s32 value; // The match needs this reused for unk42 and unk12.
    u16 *entry;

    if (D_801C5B24->unk43 == 0) {
        D_801C5B3C->unk0[0] = 0;
        D_801C5B3C->unk0[1] = 0;
        D_801C5B3C->unk0[2] = 0;
        // The first two halfwords of unkC are cleared as one packed word.
        *(s32 *)D_801C5B3C->unkC = 0;
        value = D_801C5B24->unk42;
        func_80191090(value);
        func_8019114C(value);
        D_801C5B40 = NULL;
        D_801C5B30->unk18--;
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
        D_801C5B24->unk44--;
        value = D_801C5B3C->unk12;
        // The match needs the entries read as unsigned through a pointer walk; indexing the array doesn't match.
        entry = (u16 *)D_801C64CC;
        for (i = 0; i < D_801C64CC_COUNT; i++, entry++) {
            if (value == *entry) {
                *entry = 0;
                return;
            }
        }
    } else {
        D_801C5B40 = NULL;
        D_801C5B24->unk3E = -0x8000;
    }
}

void func_801A7F20(void) {
    if (func_8019123C(D_801C5B40[1]) == D_801C5B28->unk90) {
        func_801A7E24();
    } else {
        D_801C5B24->unk3E = 0x80;
    }
}

void func_801A7F84(void) {
}

void func_801A7F8C(void) {
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_8000) {
        D_801C5B40 += 2;
    } else {
        // The offset is in bytes.
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
    }
}

void func_801A7FE4(void) {
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
    } else {
        D_801C5B40 += 2;
    }
}

void func_801A803C(void) {
    D_801C5B40 += 2;
}

void func_801A8054(void) {
    if (D_801C5B28->unk0 & D_801C5B28_STRUCT_UNK0_FLAG_2000) {
        D_801C5B40 += 2;
    } else {
        // The offset is in bytes.
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
    }
}

void func_801A80AC(void) {
    s32 value = func_8019172C(D_801C5B40[1]) * D_801C5B3C->unkC8;

    D_801C5B40 += 2;
    if (value != 0) {
        D_801C5B24->unk3E = value;
    }
}

void func_801A8120(void) {
    s32 value = D_801C5B40[1];

    value *= D_801C5B30->unkCC[D_801C5B3C->unk18.bytes[3]];
    D_801C5B40 += 2;
    D_801C5B24->unk3E = value << 7;
}

void func_801A8170(void) {
    D_801C5B20->unkF0.fields.unk0.word = D_801C5B3C->unkB8[3].word;
    func_80191698();
    D_801C5B40++;
}

// The match needs the gotos here. With loops, gcc loads the globals' addresses before the loop, and with the code
// after run_script nested in its if, that code isn't placed at the end.
static void func_801A81B4(void) {
    s32 value; // The match needs this reused for the list entry, the wait and the script halfword.
    s32 script;

    D_801C5B24->unk3E = 0;
    D_801C5B24->unk44 = 0;
next_entry:
    value = D_801C5B4C[D_801C5B24->unk44];
    if (value == D_801C5B4C_VALUE_FF) {
        return;
    }
    if (D_801C5B24->unk45 == 0 || value & D_801C5B4C_FLAG_80) {
        D_801C5B24->unk42 = value & ~D_801C5B4C_FLAG_80;
        // The match needs the byte offset added first; indexing swaps the operands.
        D_801C5B3C = GET_OFFSET(D_801C5B3C_Struct, D_801C5B28->unk90,
                                D_801C5B24->unk42 * sizeof(D_801C5B3C_Struct));
        D_801C5B24->unk43 = 0;
        do {
            // unk0 holds addresses as s32.
            script = D_801C5B3C->unk0[D_801C5B24->unk43];
            D_801C5B40 = (s16 *)PSX_KUSEG_ADDR(script);
            if (PSX_IS_KUSEG(script)) {
                goto run_script;
            }
        script_done:
            D_801C5B24->unk43++;
        } while (D_801C5B24->unk43 < D_801C5B3C_STRUCT_UNK0_COUNT);
    }
    D_801C5B24->unk44++;
    goto next_entry;

run_script:
    value = D_801C5B3C->unkC[D_801C5B24->unk43];
    if (value > 0) {
        value -= D_801C5B3C->unkC8;
        D_801C5B3C->unkC[D_801C5B24->unk43] = value;
    } else {
    loop:
        value = *D_801C5B40;
        D_801C5B24->unk4A = value;
        // The match needs the mask in its own statement.
        value &= D_801C5B24_STRUCT_UNK4A_MASK_1FF;
        D_801A9124[value]();
        if (D_801C5B24->unk3E == 0) {
            goto loop;
        }
        value = D_801C5B24->unk3E - D_801C5B3C->unkC8;
        D_801C5B3C->unkC[D_801C5B24->unk43] += value;
        D_801C5B24->unk3E = 0;
        D_801C5B3C->unk0[D_801C5B24->unk43] = PSX_KUSEG_AS((s32)D_801C5B40, D_801C5B3C->unk0[D_801C5B24->unk43]);
    }
    goto script_done;
}

void func_801A83A4(void) {
    D_801C5B28->unkA0 = 0x287;
}
