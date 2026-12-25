/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Having Luma3DS start a .3dsx when this one ends (agent.c, port/boot/boot.c). Its loader, through its hb:ldr port, is
 * told which .3dsx the homebrew title loads next, and libctru leaves by starting that title again, which is also how
 * every homebrew returns to the launcher.
 *
 * Adapted from ff9-3ds port/3ds/agent.c (https://github.com/maurizi/ff9-3ds, commit c38de6b), GPL-3.0-or-later.
 */
#include <3ds.h>
#include <stdio.h>

#include "ctr.h"

static Result call(Handle h, u32 header, u32 id, const void *data, u32 size) {
    u32 *command = getThreadCommandBuffer();
    Result result;
    command[0] = header;
    command[1] = IPC_Desc_StaticBuffer(size, id);
    command[2] = (u32)data;
    result = svcSendSyncRequest(h);
    return R_SUCCEEDED(result) ? (Result)command[1] : result;
}

int ctr_loader_there(void) {
    Handle h;
    if (R_FAILED(svcConnectToPort(&h, "hb:ldr"))) {
        return 0;
    }
    svcCloseHandle(h);
    return 1;
}

int ctr_start_next(const char *path) {
    static u32 args[0x400 / 4]; /* the number of arguments, then the strings */
    static char target[256];
    int size = snprintf(target, sizeof target, "%s", path) + 1, set = 0;
    Handle h;
    if (R_FAILED(svcConnectToPort(&h, "hb:ldr"))) {
        return 0;
    }
    args[0] = 1;
    snprintf((char *)&args[1], sizeof args - sizeof args[0], "sdmc:%s", path);
    if (R_SUCCEEDED(call(h, IPC_MakeHeader(2, 0, 2), 0, target, (u32)size)) &&     /* SetTarget */
        R_SUCCEEDED(call(h, IPC_MakeHeader(3, 0, 2), 1, args, sizeof args))) { /* SetArgv */
        aptSetChainloaderToSelf();
        set = 1;
    }
    svcCloseHandle(h);
    return set;
}
