#ifndef CDREAD_H
#define CDREAD_H

#include "common.h"

// CD read/seek state-machine handlers (cdread.c), invoked directly and through
// the g_cdReadStateHandlers dispatch table before their definitions appear.

void cdPollReadState(void);
void cdReadSectors(void);
void cdHandleReadSync(void);
void cdPollSeekState(void);
void func_80039140(void);
void func_80039218(void);

void cdBreakRead(void);

void cdClearStatusAndCallback(void);
void cdStubNoop(void);
void cdStartSyncRead(void);
void cdStartAsyncRead(void);
void cdStartAsyncSeek(void);
void cdCheckDriveStatus(void);
// Run one step of the CD read state machine and return its status.
CdReadStatus UpdateCdRead(void);

#endif /* CDREAD_H */
