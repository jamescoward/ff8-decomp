#ifndef WORLD_WE_OBJECT1_H
#define WORLD_WE_OBJECT1_H

#include "common.h"
#include "world.h"
#include "gamestate.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/libgte.h"
#include "main.h"

typedef struct {
    /** 0x00 */ u32 unk00;
    /** 0x04 */ CmdDesc unk04[1];
} D_800C97A0_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
} D_800CA034_Struct;

/* Projection scratch: worldPosToCell writes @c proj and returns @c angle. The
   trailing @c pad keeps the buffer 0x20 bytes (gcc reserves the full slot).

   @c proj is an SVECTOR in a VECTOR-sized slot: worldPosToCell declares its
   out parameter SVECTOR*, and func_800A3EE4 -- which inlines that projection
   -- writes the three components as halfwords. */
typedef struct {
    SVECTOR proj;
    u8      pad08[8];
    s16 angle;
    s16 pad[7];
} ProjBuf;

/* Argument to glyphAt: a world position followed by its
   projection. @c buf.proj is the query point and @c buf.angle the cell key;
   the caller stages these as adjacent locals (a @c VECTOR and a @c ProjBuf). */
typedef struct {
    VECTOR  pos;   /* 0x00 */
    ProjBuf buf;   /* 0x10 */
} GlyphQuery;      /* 0x30 */

/**
 * @brief 16-byte CD load list entry — NULL-terminated by @c marker = 0.
 *
 * @c marker holds an arbitrary non-zero value while the entry is live; the
 * walker stops on the first entry whose @c marker is 0.
 */
typedef struct {
    /* 0x00 */ s32 marker;
    /* 0x04 */ u8 *dest;
    /* 0x08 */ s32 lba;
    /* 0x0C */ u32 size;
} CdLoadEntry;

/** Section descriptor: provides the base sector that object ids index from. */
typedef struct {
    u8  pad0[8];
    s32 baseLba; /* sector number of id 0; LoadDataFromDisc reads baseLba + id */
} CdSection;

extern u8        D_800C4DCC[];
extern u8        D_800C4FD3;
extern u8        D_800C4FD4;
extern u8        D_800C4FD5;
extern u8        D_800C4FD6;
extern u8        D_800C4FD7;
extern s32       D_800C4FBC;       /* current sequence handle (set from getScrollState out) */
extern s32       D_800C4FC0;       /* current sequence id */
extern s32      *D_800C97A8;       /* sample-bank header (offset table + data) */
extern s32       D_800C97AC;       /* first sample-bank data pointer, kept s32 because func_80099C84 copies it into the s32 bankHandle of a sound slot */
extern SndBankDesc *D_800C9EDC; /* default sample-bank handle */
extern SndBankDesc *D_800C9EE0; /* alt sample-bank handle (scene cmd 0x40..0x42) */
extern u8        D_800D2442;       /* audio scatter key (vs FieldVars.audioChannel0State) */
extern FieldVars *g_fieldVars;     /* field-engine variables (in gamestate.h) */
extern POLY_F4   D_800C89A8[];    /* dim-overlay quad buffer (sentinel ctx)  */
extern POLY_F4   D_800C86A8[];    /* dim-overlay quad buffer (normal ctx)    */
extern DR_TPAGE  D_800C8CA8[2];   /* draw-mode tpage paired with each buffer  */
extern s16       D_800C4D04;
extern s32       D_800C4D18;
extern s32       D_800C4D1C;
extern s32       D_800C4D24;
extern s32       D_800C4D34;
extern s16       D_800C4D48;
extern s32       D_800C4D50;          /* external trigger flag */
#define D_800C4D54_STATE_1 1
#define D_800C4D54_STATE_2 2
#define D_800C4D54_STATE_3 3
#define D_800C4D54_STATE_4 4
#define D_800C4D54_STATE_5 5
#define D_800C4D54_STATE_6 6
#define D_800C4D54_STATE_7 7
#define D_800C4D54_STATE_128 0x80
extern s32       D_800C4D54;
extern s32       D_800C5258;
extern s32       D_800C525C;
extern s32       D_800C5260;
extern s32       D_800C5264;
extern CmdDesc  *D_800C4D68;
extern s32       D_800C4D78;
extern s32       D_800C4D7C;
extern s32       D_800C4D90;
extern s32       D_800C4D94;
extern s32       D_800C9714;
extern D_800C9758_Struct D_800C9758;
extern D_800C97A0_Struct *D_800C97A0;
extern s32       D_800D212C;
extern s16       D_800D2394;
extern s32       D_800D2458;
extern s32       D_800C4CA4[];   /* source config table */
extern s32       D_800C4F2C[];   /* destination slot table A */
extern s32       D_800C4F4C[];   /* destination slot table B (0x10-byte stride records) */
extern s32       D_800C97E0, D_800C97E4, D_800C9E58, D_800C9E80, D_800C4F14;
extern s32       D_800C9FE0, D_800C97DC;
extern s32       D_800C9FC8, D_800C9FB0, D_800C9FCC, D_800C9FB4, D_800C9FD0, D_800C9FB8;
extern s32       D_800C9FD8, D_800C9FBC, D_800C9FDC, D_800C9FC0, D_800C9FE4, D_800C9FC4;
extern DRAWENV   D_80082C30;      /* active draw environment */
extern DISPENV   D_80082C18;      /* active display environment */
extern u32       D_800D2278[];
extern VECTOR    D_800980DC;   /* constant view offset {0, 0, -0x1800, 0} */
extern VECTOR    D_800C9748;   /* mirrored copy of the transformed position */
extern CmdDesc  *D_800C4D6C;
extern SVECTOR   D_800C9778[];     /* base angles passed to the fan-placement probe */
extern RECT      D_800C8698;
extern u8        D_800980CC[]; /* "x:\USPC\WORLD" — dev-filesystem prefix (13 chars + NUL) */
extern POLY_FT4  D_800C8648[2]; /* double-buffered worldmap quad primitive */

extern u8 *D_800C9734;
extern u8 *D_800C973C;
extern u8 *D_800C9768;
extern u8 *D_800C97B0;
extern u8 *D_800C97B4;
extern u8 *D_800C97B8;
extern u8 *D_800C97BC;
extern u8 *D_800C97C0;
extern u8 *D_800C97C4;
extern u8 *D_800C97C8;
extern u8 *D_800C97CC;
extern u8 *D_800C97D0;
extern u8 *D_800C9E78;
extern u8 *D_800C9E7C;
extern u8 *D_800C9ED8;
extern u16 (*D_800C9EE4)[8];
extern u8 (*D_800C9FEC)[0x800]; // three back-to-back blocks of 0x800 bytes
extern D_800CA034_Struct *D_800CA034;
extern u16 (*D_800D2124)[8];
extern s32 *D_800D2230;
extern u8 *D_800D2234;
extern s32 *D_800D2268;
extern s32 *D_800D245C;

extern void func_8009C528(s32 rc);
extern void func_800A5D10(void);
extern s32 getFieldTextSpeed(void); /* defined u16 in 283B0.c; read full-width here */
extern s32  sndProcessAudio(s32 a, s32 b);
extern s32  sndGetStatus(void);
extern s32  getScrollState(s8 key, s32 *p18, s32 *p1C, s32 *p20, s32 *p24, s32 *p28);
extern void func_8009CDC4(s32 a, s8 b);
extern void func_8009CE40(void);
extern s32  func_8009D7D8(s32 a);
extern void func_8009C478(s32 *src, s32 x, s32 y);
extern CmdDesc *glyphAt(GlyphQuery *v, AngleSlot *out);
extern s32 func_800BEC1C(s32 kind);
extern void sndSeqSetTempoAlt(s32 tempo);
extern void sndSetMasterVolume(s32 vol);
extern void sndCmdF1(void);
extern void sndSetChannelVolume(s32 channel, s32 vol);
extern void sndSeqStartPan(s32 a0, s32 a1, s32 a2, s32 a3);
extern void sndSeqPlayPan7bit(s32 a0, s32 a1, s32 a2, s32 a3);

extern s32  func_800997E8(u16 *out);
extern void func_80099F78(void);
extern void func_8009A954(void);
extern void func_8009AEE4(s32 id);
extern void func_8009B954(s32 a, s32 b, s32 c);

extern s32 func_8009B358(s32 slotIdx, s32 strIdx, u8 *text);
extern void func_8009B550(s32 slotIdx, s32 strIdx, u8 *text, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

extern s32 func_8009CC3C(void);

extern void func_80099C84(void);
extern void func_8009A4DC(s32 count);
extern void func_8009A7C0(void);
extern void func_8009AD3C(void);
extern void func_8009B748(void);
extern void func_8009C070(void);
extern void func_8009C1A4(void);
extern void func_8009C294(s32 cmd);
extern void func_8009C8CC(s32 val);
extern void func_8009CC34(void);
extern s32 func_8009CC98(void);
extern void func_8009CCC8(s32 val);
extern void func_8009CCDC(s32 val);
extern void func_8009C6CC(s32 channel, s8 vol);

#endif /* WORLD_WE_OBJECT1_H */
