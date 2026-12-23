#ifndef WORLD_WE_OBJECT9_H
#define WORLD_WE_OBJECT9_H

#include "common.h"
#include "game.h"
#include "world.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"

typedef struct {
    s32 a;
    s32 b;
} U64;

/**
 * @brief Second relocatable offset-table pointing at template strings.
 *
 * Same layout as @c StringTable but used by @c func_800BCA74 for template
 * format strings containing @c 0x0A marker bytes.
 */
typedef struct {
    s32 offsets[0];
} TemplateTable;

typedef struct { s32 x, y, z; } Vec3;

#define FUNC_800BA870_RECORD_COUNT 8
#define FUNC_800BA870_UNK0_COUNT 7
#define FUNC_800BA870_UNK38_COUNT 5
#define FUNC_800BA870_LINE_COUNT 4

typedef struct {
    /** 0x00 */ SVECTOR unk0[FUNC_800BA870_UNK0_COUNT];
    /** 0x38 */ s32 unk38[FUNC_800BA870_UNK38_COUNT];
} func_800BA870_arg0; // size 0x4C

/** Lookup table entry: matches an (id, param) pair. */
typedef struct {
    s16 id;
    u8 param;
    u8 pad3;
} LookupEntry;

/** Range into the lookup-entry pool (offsets from blob base). */
typedef struct {
    s32 start_off;
    s32 end_off;
} SubRange;

/** Scatter table: 5-bit scatter key -> up to 4 sub-range indices. */
typedef struct {
    s8 ranges[4];
} ScatterEntry;

/** Lookup blob at @c D_800C96F8: range directory, entry-pool offset, then pool. */
typedef struct {
    SubRange ranges[5];       /* 0x00: table ranges, indexed by scatter entry */
    s32      entry_base_off;  /* 0x28: offset from blob base to first pool entry */
} LookupBlob;

/* File-private byte-array view of the game-state block (unsized to force
 * self-expanded global addressing for matching codegen). */

extern u8 *D_800C96CC;
extern TemplateTable  *D_800C9FE8;
extern ScatterEntry    D_800C5D70[];     /* scatter table, 32 entries */
extern LookupBlob     *D_800C96F8;       /* pointer to lookup blob */
extern VECTOR          D_800DD680;
extern u8              D_800DD690[8];
extern s32             D_800DD698;
extern s32             D_800DD69C;
extern s32             D_800C971C;
extern s32 D_800C5D84;
extern u8 D_800C5D88[2];
extern u8 D_800C5D8A[2];
extern u8 D_800C5D8C[2];
extern s32 D_800C5D90;
extern s32 D_800C5D94;
extern s32 D_800C5D98;
extern s32 D_800DBFA4;
extern s32 D_800DBFA8;
extern u8 D_800DCB78[];
extern u8 D_800DCC78[];
extern u8 D_800DCCF8[];
extern u8 D_800DCD78[];
extern u8 D_800DCDF8[];
extern func_800BA870_arg0 D_800DCE78[FUNC_800BA870_RECORD_COUNT];
extern LINE_G2 D_800DD0D8[2 * FUNC_800BA870_RECORD_COUNT * FUNC_800BA870_LINE_COUNT];
extern DR_TPAGE D_800DD5D8[2 * FUNC_800BA870_RECORD_COUNT];

extern s32 func_800BC218(s32, VECTOR *, SVECTOR *);

/* Per-scene angle bias applied to a placed sprite fan. */
extern s32 func_800BC5E0(s32 ctx);
extern u8 *func_800BC6E8(u8 *dst, s32 idx);
extern u8 *func_800BC744(u8 *dst, s32 idx);
extern u8 *func_800BC7D0(u8 *dst, s32 idx);
extern void func_800BC8B8(u8 *buf, s32 magicId);
extern void func_800BCA54(u8 *buf, s32 id);
extern u8 *func_800BCA74(u8 *dst, s32 idx, u8 *p1, u8 *p2, u8 *p3, u8 *p4);
extern u8 *func_800BCC70(u8 *dst, s32 idx, u8 *p1, u8 *p2, u8 *p3, u8 *p4);
extern s32 func_800BCF84(s32 id, s32 param);
extern s32 func_800BD040(s32 unused);
extern void func_800BFFEC(void);
extern u8 *func_800BC8D8(u8 *buf, s32 magicId);
extern u8 *func_800BC974(u8 *buf, s32 id);
extern u8 *func_800BCE74(u8 *buf, s32 statId);
#define FUNC_800B00D8_RET_128 0x80

extern s32 func_800BA870(func_800BA870_arg0 *arg0);
extern void func_800BAC84(func_800BA870_arg0 *p);
extern s32 func_800BB150(Slot *slot);
extern void func_800BB4E8(void);
extern void func_800BBD74(SlotEntry *src, s32 visRange);
extern void func_800BBF0C(SlotEntry *src);
extern void func_800BC09C(SlotEntry *src);
extern s32 func_800BC218(s32 arg0, VECTOR *arg1, SVECTOR *arg2);
extern void func_800BD180(void);

extern void func_800BC51C(VECTOR *src, VECTOR *dst);

extern void func_800BC544(VECTOR *src, VECTOR *dst);
extern s32 func_800BD640(u8 kind, ActorRecord *t);
extern s32 func_800BC688(s32 key, s32 start);
extern void func_800BC570(D_800D2290_Struct *arg1, D_800D2130_Struct *arg2, s8 *arg3);
extern void func_800BC44C(void);
extern s32 func_800BC46C(u16 *out);
extern void func_800BCF30(s32 angle, Vec3 *out);
extern s32 func_800BD040(s32 arg0);
extern s32 func_800BD058(s32 amount);
extern void func_800BD22C(VECTOR *src, SVECTOR *rot, s32 cmd, s32 cmd2);
extern s32 func_800BD09C(SlotEntry *slot, s32 arg1, WorldBlockPolygon *poly, s32 worldAngle);

s32 func_800BD2A0(s16 *outLow, s16 *outHigh);
s32 func_800BD380(s16 *outLow, s16 *outHigh);
s32 func_800BD460(s16 *outLow, s16 *outHigh);

#endif /* WORLD_WE_OBJECT9_H */
