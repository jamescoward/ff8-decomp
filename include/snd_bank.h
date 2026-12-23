#ifndef SND_BANK_H
#define SND_BANK_H

#include "sound.h"

extern void func_80017410(SoundMusicConfig *config, SoundSeqTrack *tracks, s32 id);
extern void func_80017AAC(s32 *cmd, s32 sfx1, s32 sfx2, s32 noStop);
extern void func_80017D14(SoundMusicConfig *seq, SoundSeqTrack *tracks);
extern void func_80017D5C(void);

extern void func_800174E4(s32 id, u32 mode);

extern void func_80018158(SndVoice *voice);
extern void sndConfigureTrackPlayback(s32 *a0);
extern void func_80018234(void);
extern void func_80018358(s32 *args);
extern void func_80018438(SndVoice *voice);
extern void sndPlayVoiceWithCount(SndVoice *voice);
extern void sndPlayWithDefaults(s32 *a0);
extern void sndPlaySoundEffect(s32 *a0);
extern void sndPlaySoundByIndex(s32 *a0);
extern void func_80018784(s32 *args);
extern void sndStopTrack(s32 *a0);
extern void sndClearVoicePool(void);
extern void func_80018908(void);
extern void func_80018A74(s32 *args);
extern void func_80018B28(s32 *args);
extern void func_80018C48(s32 *args);
extern void sndSetFadeAndTransfer(u16 *a0);
extern void func_80018D74(s32 *args);
extern void func_80018DDC(s32 *args);
extern void func_80018E4C(s32 *args);
extern void func_80018F34(s32 *args);
extern void func_800190B4(s32 *args);
extern void func_80019130(s32 *args);
extern void func_800191F8(s32 *args);
extern void func_800192D8(s32 *args);
extern void func_80019450(s32 *args);
extern void func_800194C8(s32 *args);
extern void func_8001958C(s32 *args);
extern void func_8001966C(s32 *args);
extern void func_800197F4(u8 *param);
extern void func_8001984C(s32 *args);

#endif /* SND_BANK_H */
