#ifndef WORLD_WE_OBJECT7_H
#define WORLD_WE_OBJECT7_H

#include "common.h"
#include "world.h"
#include "world/we_object10.h"

/** @brief Header for a TrackEntry array — count plus pointer-to-entries. */
typedef struct {
    u8 pad00[0x02];
    s8 count;            /**< 0x02: number of entries pointed to by @c entries. */
    u8 pad03[0x15];
    TrackEntry *entries; /**< 0x18: pointer to the entry array. */
} TrackObj;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ u8 unkA;
    /** 0x0B */ u8 unkB;
} D_800C96FC_Struct;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
} D_800DCB54_Struct;

/* File-private world data. */
extern u8 *D_800C96C8;
extern D_800C96FC_Struct *D_800C96FC;
extern D_800DC9B8_Struct D_800DCAC8;
extern s32 D_800DCAD8;
extern VECTOR D_800DCAE8;
extern s32 D_800DCAF8;
extern s16 D_800DCB4E;
extern s16 D_800DCB50;
extern s16 D_800DCB52;
extern D_800DCB54_Struct D_800DCB54;
extern s16 D_800DCB58[5];
extern s16 D_800DCB68[4];

/* func_8009D8A8 is defined in we_object2; func_800A5DC8 is main-binary.
 * Caller-local prototypes. */

extern s32 func_800B454C(s32 arg0, s32 arg1);
extern s32  func_800B4AA0(void);
extern s32  func_800B7080(s32 idx, s32 count);
extern void func_800B56A0(void);
extern void func_800B7240(s32 v);
extern void func_800B881C(void);
extern void func_800B893C(void);

extern void func_800B3FD4(Slot *slot, u8 mode);
extern void func_800B438C(Slot *, u8);

extern void func_800B3868(TrackObj *obj);
extern s32 func_800B3AB8(ActorRecord *arg0, s32 arg1);
extern s32 func_800B310C(SVECTOR *arg0, s16 arg1, SlotEntry *arg2, SVECTOR *arg3);
extern s32 func_800B33D8(SVECTOR *arg0, s16 arg1, TrackEntry *arg2, SVECTOR *arg3);
extern s32 func_800B368C(SVECTOR *arg0, SlotEntry *arg1, s16 arg2);
extern s32 func_800B3ED0(SVECTOR *arg0, SVECTOR *arg1);
extern s32 func_800B5974(s32 arg0, s16 *arg1, s16 *arg2, s32 arg3);
extern s32 func_800B5ADC(s32 arg0, SVECTOR *arg1, s16 *arg2, s32 arg3);
extern void func_800B6968(s32 arg0, SlotEntry *arg1);
extern void func_800B73A4(ActorRecord *arg0);
extern void func_800B7530(ActorRecord *arg0);
extern void func_800B7178(void);
extern void func_800B76F8(void);
extern s32 func_800B7C70(void);
extern s32 func_800B816C(void);
extern s32 func_800B8230(void);
extern s32 func_800B85DC(s16 *out);
extern void func_800B83B4(WorldObjList *worldObjList);

extern KeyframeNode *func_800B674C(KeyframeNode *arg0, s16 arg1, s16 *arg2,
                                   ActorRecord *arg3);
extern void func_800B6034(VECTOR *arg0, KeyframeNode *arg1, ActorRecord *arg2);
extern void func_800B63C0(VECTOR *arg0, KeyframeNode *arg1, ActorRecord *arg2);
extern void func_800B5C60(KeyframeNode *arg0, s16 arg1, MATRIX *arg2, SVECTOR *arg3,
                          SVECTOR *arg4, SVECTOR *arg5, ActorRecord *arg6);

#endif /* WORLD_WE_OBJECT7_H */
