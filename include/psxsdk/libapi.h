#ifndef LIBAPI_H
#define LIBAPI_H

#include "common.h"
#include "psxsdk/kernel.h"

s32 OpenEvent(u32 desc, s32 spec, s32 mode, s32 (*func)());
s32 EnableEvent(s32 event);
s32 CloseEvent(s32 event);
s32 DisableEvent(s32 event);
long TestEvent(long);
s32 GetRCnt(u32 spec);

long open(char *, unsigned long);
long close(long);
long lseek(long, long, long);
long read(long, void *, long);
long write(long, void *, long);
struct DIRENTRY *firstfile(char *, struct DIRENTRY *);
struct DIRENTRY *nextfile(struct DIRENTRY *);
long erase(char *);

long StopCARD(void);
long _card_info(long chan);
long _card_clear(long chan);
long _card_load(long chan);
long _card_wait(long drv);
long _card_write(long chan, long block, unsigned char *buf);
long _card_format(long chan);

void SystemError(u8 type, s32 errorCode);

extern void SetMem(u8 a);

/** @brief Turn interrupts off (BIOS call). */
s32 EnterCriticalSection(void);
/** @brief Turn interrupts back on (BIOS call). */
void ExitCriticalSection(void);
/** @brief Read the CPU's status register. */
u32 GetSr(void);

int CloseTh(long);
int ChangeTh(long);
void _bu_init(void);
long _card_auto(long val);

#endif /* LIBAPI_H */
