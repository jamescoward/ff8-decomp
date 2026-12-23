#ifndef BC_OBJECT9_H
#define BC_OBJECT9_H


void* func_800B02AC(u8*);

u8* func_800B0328(u8*);

u8* func_800B0360(s32);

void* func_800B0398(u8*);

u8 func_800B0414(u32, u8*);

u8* func_800B04A0(u32, u8*);

static s32 func_800B054C(u32);

void func_800B0574(s32, u32);

void func_800B0600(s32, s32);

s32 func_800B0668(s32, s32);

void func_800B06DC(u16);

void func_800B0754(s32, s32, s32, u16);

s32 func_800B0794(s32, s32);

void func_800B0808(s32, u8*);

void func_800B08AC(s32, s32);

void func_800B095C(s32);

void func_800B0980(s32, s16, s32, s16);

void func_800B09F0(s32);

void func_800B0C08(void);

s8 func_800B0C68(s32, s32);

s32 func_800B0CC4(s32, s32);

s32 func_800B0D8C(s32, s32);

s32 func_800B0DDC(s32);

s32 func_800B0E30(s32);

s32 func_800B0F3C(s32);

u16 func_800B0F7C(u8);

u16 func_800B0F9C(s32);

u16 func_800B1050(s32);

u16 func_800B1104(s32);

s32 func_800B115C(s32, s32, s32*, u16*);

void func_800B13A0(s32, s32*, s32*, u16*);

s32 func_800B1438(s32);

void func_800B1564(s32, s32*, s32*, s16*);

void func_800B26B8(void);

typedef struct func_800B2A84_Node {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ struct func_800B2A84_Node *unk4;
    /** 0x08 */ s32 (*unk8)(struct func_800B2A84_Node *);
} func_800B2A84_Node;

#define FUNC_800B2A38_FLAG_1 0x1

typedef struct {
    /** 0x00 */ func_800B2A84_Node *unk0;
    /** 0x04 */ func_800B2A84_Node *unk4;
} func_800B2A84_List;

typedef struct {
    /** 0x00 */ u8 unk0[8];
    /** 0x08 */ func_800B2A84_Node *unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_800B2A38_arg0;

typedef struct {
    /** 0x00 */ u8 unk0[0xC];
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ u8 *unk14;
} func_800B2E04_arg0;

extern func_800B2A84_List *D_800EEC58;
extern u8 D_800EEC60;

#define D_800EEED4_FLAG_2 0x2
#define D_800EEED4_FLAG_4 0x4
#define D_800EEED4_FLAG_8 0x8

extern u8 D_800EEED4;
extern s8 D_800F05D8;

/** @brief Build a task pool of @p count entries of @p stride bytes. */
void func_800B2A00(void *header, void *data, s32 stride, s32 count);

func_800B2A84_Node *func_800B2A38(func_800B2A38_arg0 *pool);

/**
 * @brief Take one task off @p pool and install @p task as its per-frame step.
 * @return The task's storage, or NULL if the pool is full.
 */
void *func_800B2A84(void *pool, void *task);

void *func_800B2B00(void *list, s32 (*callback)(func_800B2A84_Node *));

/**
 * @brief Run one frame of every task in @p list.
 * @return The number of tasks still live afterwards.
 */
s32 func_800B2B68(func_800B2A84_List *list);

/** @brief Take @p size bytes off the scratchpad stack. */
void *func_800B3698(s32 size);
/** @brief Give the last @p size bytes taken back to the scratchpad stack. */
void func_800B36B8(s32 size);

struct BattleEffectSlot *func_800B36E8(struct BattleEffectSlot *arg0);

void func_800B37B4(BattleEffectSlot *arg0);

void func_800B37E0(u16 arg0, SVECTOR *arg1);

/**
 * @brief Take one task off the shared pool and install @p task on it.
 * @return The task's storage, or NULL if the pool is full.
 */
void *func_800B2C58(void *task);

void func_800B3574(void *dst, void *src, s32 size);

s32 func_800B2C80(func_800B2E04_arg0 *arg0);

s32 func_800B2E04(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/** @brief Submit @p m to the GTE as the pose for the next model. */
void func_800B3650(MATRIX *m);

void func_800B34B0(void);

void func_800B3330(void);

/**
 * @brief Read the point @p id out of @p slot's model into @p out.
 *
 * @param slot One 0x9C-byte battle entity record; the effect overlays hold a
 *             struct view of it, battle indexes @c D_800EF2D0 by stride.
 */
s32 func_800B3960(BattleEffectSlot *slot, s32 id, s32 arg2, SVECTOR *out);

#define FUNC_800B3960_UNK_F0 0xF0
#define FUNC_800B3960_UNK_F1 0xF1
#define FUNC_800B3960_ARG2_UNK800 0x800
#define FUNC_800B3960_ARG2_UNK1000 0x1000

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_800B3B54_arg2;

struct EffectMesh *func_800B3B54(struct BattleEffectSlot *arg0, struct EffectMesh *arg1, func_800B3B54_arg2 *arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_800B3270_arg0;

void func_800B3270(func_800B3270_arg0 *arg0, u8 *arg1);
void func_800B32E0(s32 arg0, s32 arg1);
void func_800B330C(s32 arg0);

typedef struct func_800B42B4_arg0 {
    /** 0x00 */ u8 pad0[0xD];
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 padE[2];
    /** 0x10 */ struct func_800B42B4_arg1 *unk10;
} func_800B42B4_arg0;

s32 func_800B42B4(func_800B42B4_arg0 *arg0);

s32 func_800B4920(func_800B42B4_arg0 *arg0);

struct func_800B4E54_arg0;

s32 func_800B44D8(struct func_800B4E54_arg0 *arg0);

struct func_800B8754_entry;

s32 func_800B28C8(struct func_800B8754_entry *arg0);

s32 func_800B1930(s32 arg0);

void func_800B1ACC(void);

void func_800B16C0(s32 arg0);

s32 func_800B1D4C(s32 arg0, s32 arg1);

void func_800B2024(void);

void func_800B2038(void);

void func_800B2084(void);

void func_800B243C(s32 arg0);

s32 func_800B25E4(void);

void func_800B2EDC(void);

void func_800B2FF8(void *a0, u8 *a1);

void func_800B3470(void);

void func_800B36D8(void);

void func_800B17B8(s32 arg0);
void func_800B1828(s32 arg0);
void func_800B18A0(s32 arg0);
void func_800B1C3C(s32 a0, s32 a1, u16 a2);
void func_800B1C68(s32 arg0);
s32 func_800B2128(void);

#endif /* BC_OBJECT9_H */
