#ifndef PSXSDK_LIBPAD_H
#define PSXSDK_LIBPAD_H

#include "common.h"

// What PadGetState returns.
enum {
    PadStateDiscon = 0,
    PadStateFindPad = 1,
    PadStateFindCTP1 = 2,
    PadStateFindCTP2 = 3,
    PadStateReqInfo = 4,
    PadStateExecCmd = 5,
    PadStateStable = 6
};

// What to ask PadInfoAct about an actuator.
enum {
    InfoActFunc = 1,
    InfoActSub = 2,
    InfoActSize = 3,
    InfoActCurr = 4,
    InfoActSign = 5
};

void PadInitDirect(u8 *, u8 *);
void PadStartCom(void);
void PadStopCom(void);
unsigned PadEnableCom(unsigned);
int PadChkVsync(void);

int PadGetState(int);
int PadInfoMode(int, int, int);
int PadInfoAct(int, int, int);
int PadInfoComb(int, int, int);

int PadSetMainMode(int, int, int);
int PadSetActAlign(int, u8 *);
void PadSetAct(int, u8 *, int);

#endif
