#ifndef PSXSDK_LIBMCX_H
#define PSXSDK_LIBMCX_H

#include "common.h"

// What McxSync returns.
enum {
    McxSyncNone = -1,
    McxSyncRun = 0,
    McxSyncFin = 1
};

// The result that McxSync stores.
enum {
    McxErrSuccess = 0,
    McxErrNoCard = 1,
    McxErrInvalid = 2,
    McxErrNewCard = 3
};

// The function that McxSync stores, each named after the one that starts it.
enum {
    McxFuncGetApl = 1,
    McxFuncExecApl = 2,
    McxFuncGetTime = 3,
    McxFuncGetMem = 4,
    McxFuncSetMem = 5,
    McxFuncShowTrans = 6,
    McxFuncHideTrans = 7,
    McxFuncCurrCtrl = 8,
    McxFuncSetLED = 9,
    McxFuncGetSerial = 10,
    McxFuncExecFlag = 11,
    McxFuncAllInfo = 12,
    McxFuncFlashAcs = 13,
    McxFuncReadDev = 14,
    McxFuncWriteDev = 15,
    McxFuncGetUIFS = 16,
    McxFuncSetUIFS = 17,
    McxFuncSetTime = 18,
    McxFuncCardType = 19
};

void McxStartCom(void);
void McxStopCom(void);
int McxSync(int, long *, long *);

int McxAllInfo(int, u8 *);
int McxCardType(int);
int McxCurrCtrl(int, int, int, int);
int McxExecApl(int, int, long);
int McxExecFlag(int, int, int);
int McxFlashAcs(int, int);
int McxGetApl(int, long *);
int McxGetMem(int, u8 *, unsigned, unsigned);
int McxGetSerial(int, unsigned long *);
int McxGetTime(int, u8 *);
int McxGetUIFS(int, u8 *);
int McxHideTrans(int);
int McxReadDev(int, int, u8 *, u8 *);
int McxSetLED(int, int);
int McxSetMem(int, u8 *, unsigned, unsigned);
int McxSetTime(int, u8 *);
int McxSetUIFS(int, u8 *);
int McxShowTrans(int, int, int);
int McxWriteDev(int, int, u8 *, u8 *);

#endif
