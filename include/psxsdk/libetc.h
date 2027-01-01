#ifndef LIBETC_H
#define LIBETC_H

#include "common.h"

// The bits of a pad's buttons.
#define PADL2 0x0001
#define PADR2 0x0002
#define PADL1 0x0004
#define PADR1 0x0008
#define PADRup 0x0010
#define PADRright 0x0020
#define PADRdown 0x0040
#define PADRleft 0x0080
#define PADselect 0x0100
#define PADi 0x0200
#define PADj 0x0400
#define PADstart 0x0800
#define PADLup 0x1000
#define PADLright 0x2000
#define PADLdown 0x4000
#define PADLleft 0x8000

// The same for a mouse's.
#define MOUSEright 0x0004
#define MOUSEleft 0x0008

/* --- Scratch pad (0x1F800000 - 0x1F800400) --- */
#define getScratchAddr(offset)  ((u32 *)(0x1F800000 + (offset) * 4))

/* --- Video mode --- */
#define MODE_NTSC 0
#define MODE_PAL  1

/* --- Pad / callback / vsync --- */
extern s32 VSync(s32 mode);
extern s32 VSyncCallback(void (*f)(void));
extern s32 ResetCallback(void);
extern s32 StopCallback(void);
extern s32 RestartCallback(void);
extern s32 CheckCallback(void);
extern void PadInit(s32 mode);
extern void PadStop(void);
extern u32 PadRead(s32 id);
extern s32 GetVideoMode(void);
extern s32 SetVideoMode(s32 mode);

#endif /* LIBETC_H */
