#ifndef BTL_ANIM_H
#define BTL_ANIM_H

#include "common.h"
#include "psxsdk/libgpu.h"

/* Battle display-list render helpers (btl_anim.c). */

/* Public prototypes */
extern void initBattleDisplay(void);
extern void InitUserInterface(u8 *vramBase, s32 vramSize);
extern void renderAndUpdateDisplay(s32 frameCount); /**< Advance and render the battle display list. */
extern void renderDisplay(s32 frameCount);
extern s32  renderBattleDisplayList(s32 *colorTag); /**< Walk the ordering table and emit its primitives. */
extern u8  *emitDrawEnvPackets(P_TAG *ot, u8 *pkt); /**< Emit SetDrawArea/SetDrawOffset packets, link into OT. */
extern s32  getDisplayListHead(void);              /**< Next free packet in the active display-list buffer. */
extern void copyDisplayRect(RECT *dst); /**< Copy the active draw environment's clip rect to @p dst. */
extern void copyString(u8 *dst, u8 *src);
extern void btlStrcat2(u8 *dst, u8 *src);
extern void btlMemcpyForward(u8 *src, u8 *dst, s32 n);
extern s32 btlStrlen(u8 *str);
u8 *getCharNameWrapper(s32 charId);
u8 *getCharNameWrapper2(s32 charId);
u8 *getBattleCharNameWrapper(s32 entityIdx);
extern void copyDisplayCoords(u16 *ofs); /**< Copy the active draw environment's draw offset to @p ofs. */
extern void swapDisplayList(void);
s32 readCardStatusDiscard(s32 cardId);

/* Public data */
extern u8 g_animCurveFadeOut[]; /**< Easing curve: 65 entries that rise exponentially to 64. */
extern u8 g_animCurveFadeIn[]; /**< g_animCurveFadeOut reversed: falls exponentially from 64. */

extern void markCardBusy(s32 cardId);

extern s32 packCardId(s32 port, s32 slot);

extern s32 pollCardReady(s32 id);

extern void setCardFlag(s8 val);

extern void setCardStatusSecondary(s32 cardId, u8 val);

#endif /* BTL_ANIM_H */
