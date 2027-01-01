#ifndef PSXSDK_SYS_FILE_H
#define PSXSDK_SYS_FILE_H

#include "psxsdk/sys/fcntl.h"

// The second argument of open().
#define O_RDONLY FREAD
#define O_WRONLY FWRITE
#define O_RDWR (O_RDONLY | O_WRONLY)
#define O_NBLOCK FNBLOCK
#define O_CREAT FCREAT
#define O_NOBUF FNBUF
#define O_NOWAIT FASYNC

// The third argument of lseek().
#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif

#endif
