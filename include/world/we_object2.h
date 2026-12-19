#ifndef WORLD_WE_OBJECT2_H
#define WORLD_WE_OBJECT2_H

#include "common.h"
#include "world.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libetc.h"

typedef struct {
    s16 a;
    s16 b;
} HalfwordPair;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
} func_8009D214_arg3;

/**
 * @brief 16-byte world-map view/projection buffer (setupWorldMapView fills two).
 *
 * @note Field roles are partly inferred. @c worldPosToCell projects a VECTOR
 *       into @c [0x0..0x4] of one buffer; @c func_8009FF70 writes a per-map
 *       halfword triple into @c [0x0..0x4] of the other. @c setupWorldMapView
 *       reads @c [0x2] as the scroll input, stores a per-map scroll offset at
 *       @c [0x8], and clears the flag at @c [0xC]. Exact semantics uncertain.
 */
typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;   /**< Read from arg1 as func_800A0000's scroll input. */
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 scroll;  /**< Per-map scroll offset (func_800A0000) / 0. */
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ s16 flag;    /**< Cleared to 0. */
    /* 0x0E */ s16 unk0E;
} WorldView;               /* 0x10 */

/** Each of these four holds a pointer, but lookupScrollBounds hands them out through
 * s32 out parameters and func_8009D7D8 compares them with an s32 argument. */
extern s32             D_800C9E68;
extern s32             D_800C9E70;
extern s32             D_800C97EC;
extern s32             D_800C97F0;
extern s16             D_800C8CEA;
extern BattleSceneCtx *D_800D244C;
extern KeyBuffer      *D_800C9880;
extern u32            *D_800C9728;        /* script offset-table blob (u32 offsets + byte records) */
extern DISPENV         D_80082C18;        /* active display environment */
extern u16             D_800C5354[3];
extern u16             D_800C535C[3];
extern u16             D_800C5364[3];
extern s16             D_800C534C;
extern s16             D_800C5344;
extern u16             D_800C5346;        /* per-map yaw target (func_8009F6EC bit 0x8). */
extern s32             D_800C9730;        /* GTE projection-plane distance (SetGeomScreen arg). */
extern s32             D_800D2448;        /* world-ready gate flag (func_8009F6EC bit 0x10). */
extern TILE            D_800C8E68[64];
extern TILE            D_800C9268[64];
extern TILE D_800C9668[3];
extern TILE D_800C9698[3];

extern void func_80099EDC(s32 idx);
extern s32 func_8009D16C(s32 arg0);
extern s32 func_8009D1B8(s32 arg0);
extern void func_8009D214(s32 arg0, s32 arg1, s16 arg2, func_8009D214_arg3 *arg3);
extern void func_8009D630(void);
extern void func_8009D688(s32 arg0, s32 arg1, HalfwordPair *arg2);
extern s32  func_800BD380(s16 *outLow, s16 *outHigh);
extern s32  func_800BD2A0(s16 *outLow, s16 *outHigh);
extern s32  func_800BD460(s16 *outLow, s16 *outHigh);
extern s32  func_800A017C(SVECTOR *v);
extern s32 func_8009FF0C(s32 mapId, s32 mode);
extern s32 func_800A009C(s32 mapId, s32 mode);
extern void func_8009FF70(s32 mapId, s32 mode, s16 *out);
extern s32 func_800A0000(s32 mapId, s32 mode, s32 scroll);

/* Shared world helper: copies @p pos's low-16-bit angle triple into @p out and
 * returns a 128x96 grid-cell index derived from its X/Z world coords. */
/* Reports whether a script is active and writes its current key to @p output. */
extern s32  func_800BEDF0(u8 *output);

/* Helpers used by setupWorldRender (world-map sound/display setup). */
extern void sndEnableReverb(u32 a);
extern void sndDisableReverb(u32 a);

/* Defined in we_object2.c — shortest signed angular difference (0x1000 == 360°). */
extern s32  getAngleDelta(s32 a, s32 b);

extern void func_8009DB88(D_800C9758_Struct *arg0);
extern void func_8009FEDC(D_800C9758_Struct *arg0, u8 arg1);
extern void func_8009E5C8(VECTOR *pos, D_800C9758_Struct *p, SVECTOR *ang, void *x);

extern s32 func_8009D864(s32 idx);
extern void func_8009D8A8(s32 a0);
extern s32 func_8009D9C8(s32 idx);
extern void func_8009D840(s32 a0);

extern void func_8009CDFC(s32 a0, s8 val);
extern void func_8009D0F0(void);
extern void func_8009D3F4(void);
extern void func_8009D44C(s32 marker);
extern void func_8009D954(void);
extern void func_8009FE80(SVECTOR *a0, MATRIX *a1);
extern void loadImageScript(s32 *script);
extern s32 pickAudioTransition(s32 mapId, s32 cmd);
extern void func_8009F6EC(void);

#endif /* WORLD_WE_OBJECT2_H */
