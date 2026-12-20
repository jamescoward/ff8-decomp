#ifndef WORLD_WE_OBJECT6_H
#define WORLD_WE_OBJECT6_H

#include "world.h"
#include "world/we_object3.h"
#include "world/we_object2.h"
#include "world/we_object10.h"

extern s32 D_800C5C34;
extern DVECTOR D_800DD6A0;
extern s32 D_800C9FD4;

extern void func_800ACC68(MATRIX *outMat, SVECTOR *angles, SVECTOR *rotBuf,
                          SVECTOR *offset);

extern void func_800AD698(SceneState *st, WorldObjList *worldObjList);
extern void func_800AE31C(WorldFlags *flags);
extern s32  func_800AE518(WorldFlags *flags);
extern s32 func_800AEB58(TrackEntry *entry, ActorRecord *group);
extern void func_800AEEB0(WorldFlags *flags, D_800D2290_Struct *a, D_800D2130_Struct *b, s8 *c);
extern void func_800B04CC(SVECTOR *ang, MATRIX *m, u8 *flags, u8 *v);
extern void func_800B164C(SceneState *arg0, Slot *arg1, u8 *arg2, VECTOR *arg3);
extern void func_800B18B8(u8 *arg0, VECTOR *arg1, SVECTOR *arg2);
extern s32  func_800B1BCC(WorldFlags *flags);
extern void func_800B1FD0(WorldFlags *flags, s32 arg1);
extern void func_800B20E4(WorldFlags *flags, s32 arg1, s32 arg2, s32 arg3);

extern s32 func_800B0010(u32 kind);

extern void func_800ACD38(MATRIX *outMat);

/* Projects @p pos to screen space in @p screenOut and returns a status of
   -1, 0 or 1. @p byteOut and @p halfOut are optional outputs; both are
   NULL-checked. */
extern s32 func_800B01A0(s16 viewY, s16 viewX, VECTOR *pos, SVECTOR *screenOut,
                         s8 *byteOut, s16 *halfOut);

extern void func_800ACDC4(GlyphHeader *p, BattleSceneCtx *ctx, WorldPrimBank *pools);

extern ScriptOp *func_800AF004(u8 *arg0, s32 arg1);

extern s32 func_800B21EC(WorldSpriteRec *rec, s32 mode, s32 c, s32 d);
extern s32 func_800B28C8(s32 arg0, SVECTOR *arg1, s16 arg2, s16 arg3, SlotEntry *arg4, s32 arg5, s32 arg6, s32 arg7);
extern s32 func_800B2B6C(SlotEntry *arg0, SlotEntry *arg1, s32 arg2);
extern s32 func_800B2D94(SVECTOR *arg0, SlotEntry *arg1, SVECTOR *arg2);
extern s32 func_800B2F5C(SVECTOR *arg0, TrackEntry *arg1, SVECTOR *arg2);

extern void func_800AE0C8(WorldObjList *worldObjList, SlotEntry *slot, Slot *ctx, SceneState *st);

extern void func_800AD688(void);
extern void func_800AD690(void);

#endif /* WORLD_WE_OBJECT6_H */
