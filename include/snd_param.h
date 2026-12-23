#ifndef SND_PARAM_H
#define SND_PARAM_H

#include "sound.h"

extern s32 func_8001A1E8(u32 cmd);
extern void sndSetReverbMode(s32 mode);

extern void sndSetVolumeFade(s8 *a0);
extern void func_80019934(s32 *args);
extern void func_8001999C(s32 *args);
extern void sndSetPanFade(s8 *a0);
extern void func_80019A2C(s32 *args);
extern void func_80019A94(s32 *args);
extern void sndTransferData(void);
extern void sndTransferDataWithMode(s32 *a0);
extern void func_80019BC0(void);
extern void sndStartPlaybackMode1(void);
extern void sndStartPlaybackMode2(void);
extern void sndSetTempoAllTracks(s32 *a0);
extern void sndSetSequenceOffset(u16 *a0);
extern void func_80019DB0(void);
extern void func_80019EA0(void);
extern void func_80019F3C(void);
extern void func_8001A058(void);
extern void sndMuteVoicePair(void);
extern void sndRestoreVoicePair(void);
extern void sndStub(void);

#endif /* SND_PARAM_H */
