#ifndef LIBAPI_H
#define LIBAPI_H

#include "common.h"

/* --- libapi function declarations (signatures match PsyQ 4.6 LIBAPI.H) --- */

s32 OpenEvent(u32 desc, s32 spec, s32 mode, s32 (*func)());
s32 EnableEvent(s32 event);
s32 CloseEvent(s32 event);
s32 DisableEvent(s32 event);
s32 GetRCnt(u32 spec);
void SystemError(u8 type, s32 errorCode);

extern void SetMem(u8 a);

/** @brief Turn interrupts off (BIOS call). */
s32 EnterCriticalSection(void);
/** @brief Turn interrupts back on (BIOS call). */
void ExitCriticalSection(void);
/** @brief Read the CPU's status register. */
u32 GetSr(void);

long TestEvent(long);
int CloseTh(long);
int ChangeTh(long);
long open(char *, unsigned long);
long close(long);
long lseek(long, long, long);
void _bu_init(void);
long _card_info(long chan);
long _card_clear(long chan);
long _card_load(long chan);
long _card_auto(long val);
long _card_wait(long drv);

#endif /* LIBAPI_H */
