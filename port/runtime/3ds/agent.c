/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The hardware harness's console side (docs/port-plan.md task D5): when the data folder has an
 * agent.txt, naming a PC (its address, or address:port), the program takes its scripted run from
 * port/tools/hwrun.py there, sends back the log and the frames, and starts itself again for the next.
 *
 * The console connects, and is the one that speaks first. Lines end in \n, and file data follows its line:
 *
 *   at the start  console: READY model=new|old relaunch=0|1 self=NAME
 *                 PC:      PUT NAME SIZE, and the file: for the data folder, or the agent folder in it
 *                          RUN: play agent/scenario.txt and agent/run.txt, those that were sent
 *                          RESTART: start the program again (a new build was sent)
 *                          QUIT: back to the launcher
 *   at the end    console: DONE status=N, or status=crashed when the run before never came to its end,
 *                          FILE NAME SIZE, and the file: ff8.log and what the run wrote to agent/out/
 *                          END
 *
 * Between the two the network is off and its memory given back, so a run has what it has without an agent.
 *
 * Starting again is adapted from ff9-3ds port/3ds/agent.c (https://github.com/maurizi/ff9-3ds, commit
 * c38de6b), GPL-3.0-or-later. The rest does what that agent does in a smaller way.
 */
#include <3ds.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <malloc.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/stat.h>

#include "../runtime.h"
#include "ctr.h"

#define DEFAULT_PORT 5008
#define SOC_SIZE 0x100000
#define RUNNING "agent/running"

extern int __system_argc;
extern char **__system_argv;

static struct sockaddr_in pc;
static int active, sock = -1;
static u32 *soc;
static char buffer[0x4000];
static size_t buffer_at, buffer_size;

/* --- starting again ------------------------------------------------------------------------------- */

/* Luma's loader (its hb:ldr port) is told which .3dsx the homebrew title loads next, and libctru leaves
 * by starting that title again, which is also how every homebrew returns to the launcher. */
static Result hbldr(Handle h, u32 header, u32 id, const void *data, u32 size) {
    u32 *command = getThreadCommandBuffer();
    Result result;
    command[0] = header;
    command[1] = IPC_Desc_StaticBuffer(size, id);
    command[2] = (u32)data;
    result = svcSendSyncRequest(h);
    return R_SUCCEEDED(result) ? (Result)command[1] : result;
}

static const char *self_path(void) {
    const char *self = __system_argc > 0 && __system_argv ? __system_argv[0] : NULL;
    return self && port_strncmp(self, "sdmc:/", 6) == 0 ? self + 5 : NULL;
}

static int can_relaunch(void) {
    Handle h;
    if (!self_path() || R_FAILED(svcConnectToPort(&h, "hb:ldr"))) {
        return 0;
    }
    svcCloseHandle(h);
    return 1;
}

static void relaunch(void) {
    static u32 args[0x400 / 4]; /* the number of arguments, then the strings */
    const char *self = self_path();
    Handle h;
    if (!self || R_FAILED(svcConnectToPort(&h, "hb:ldr"))) {
        return;
    }
    args[0] = 1;
    snprintf((char *)&args[1], sizeof args - sizeof args[0], "sdmc:%s", self);
    if (R_SUCCEEDED(hbldr(h, IPC_MakeHeader(2, 0, 2), 0, self, port_strlen(self) + 1)) && /* SetTarget */
        R_SUCCEEDED(hbldr(h, IPC_MakeHeader(3, 0, 2), 1, args, sizeof args))) {          /* SetArgv */
        aptSetChainloaderToSelf();
    }
    svcCloseHandle(h);
}

/* --- the connection ------------------------------------------------------------------------------- */

static void hang_up(void) {
    if (sock >= 0) {
        closesocket(sock);
        sock = -1;
    }
}

static void network_off(void) {
    hang_up();
    if (soc) {
        socExit();
        free(soc);
        soc = NULL;
    }
}

/* Until the PC answers. START or the system ends the program. */
static void call_pc(void) {
    if (!soc) {
        soc = memalign(0x1000, SOC_SIZE);
        /* It is on already when 3dslink started the program. */
        if (soc && R_FAILED(socInit(soc, SOC_SIZE))) {
            free(soc);
            soc = NULL;
        }
    }
    hang_up();
    buffer_at = buffer_size = 0;
    while (1) {
        int i;
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock >= 0 && connect(sock, (struct sockaddr *)&pc, sizeof pc) == 0) {
            return;
        }
        hang_up();
        for (i = 0; i < 60; i++) {
            hidScanInput();
            if (!aptMainLoop() || (hidKeysDown() & KEY_START)) {
                exit(0);
            }
            gspWaitForVBlank();
        }
    }
}

static int send_all(const void *data, size_t size) {
    const char *at = data;
    while (size) {
        ssize_t sent = send(sock, at, size, 0);
        if (sent <= 0) {
            return -1;
        }
        at += sent;
        size -= (size_t)sent;
    }
    return 0;
}

static int fill_buffer(void) {
    ssize_t got = recv(sock, buffer, sizeof buffer, 0);
    buffer_at = 0;
    buffer_size = got > 0 ? (size_t)got : 0;
    return got > 0 ? 0 : -1;
}

static int read_line(char *line, size_t size) {
    size_t n = 0;
    while (1) {
        char c;
        if (buffer_at == buffer_size && fill_buffer() != 0) {
            return -1;
        }
        c = buffer[buffer_at++];
        if (c == '\n') {
            line[n] = 0;
            return 0;
        }
        if (n + 1 == size) {
            return -1;
        }
        line[n++] = c;
    }
}

/* --- files ---------------------------------------------------------------------------------------- */

/* A plain name, in the data folder or in agent/. */
static int name_is_safe(const char *name) {
    if (port_strncmp(name, "agent/", 6) == 0) {
        name += 6;
    }
    return name[0] && name[0] != '.' && !port_strchr(name, '/') && !port_strchr(name, ':') && !port_strchr(name, '\\');
}

/* The file is written beside the one it replaces, and takes its place once it is whole. */
static int receive_file(const char *name, size_t size) {
    char part[96];
    FILE *f;
    if (!name_is_safe(name)) {
        return -1;
    }
    snprintf(part, sizeof part, "%s.new", name);
    f = fopen(part, "wb");
    if (!f) {
        return -1;
    }
    while (size) {
        size_t n;
        if (buffer_at == buffer_size && fill_buffer() != 0) {
            break;
        }
        n = buffer_size - buffer_at < size ? buffer_size - buffer_at : size;
        if (fwrite(buffer + buffer_at, 1, n, f) != n) {
            break;
        }
        buffer_at += n;
        size -= n;
    }
    if (fclose(f) != 0 || size) {
        remove(part);
        return -1;
    }
    remove(name);
    return rename(part, name);
}

static void send_file(const char *path, const char *name) {
    char line[128];
    long left;
    FILE *f = fopen(path, "rb");
    if (!f) {
        return;
    }
    fseek(f, 0, SEEK_END);
    left = ftell(f);
    fseek(f, 0, SEEK_SET);
    snprintf(line, sizeof line, "FILE %s %ld\n", name, left);
    send_all(line, port_strlen(line));
    while (left > 0) {
        size_t n = fread(buffer, 1, sizeof buffer, f);
        if (n == 0 || send_all(buffer, n) != 0) {
            hang_up(); /* the PC sees a file cut short */
            break;
        }
        left -= (long)n;
    }
    fclose(f);
}

/* Call visit for each of the files the run wrote: its frames and its sound. */
static void each_output(void (*visit)(const char *path, const char *name)) {
    char path[300];
    struct dirent *e;
    DIR *dir = opendir("agent/out");
    if (!dir) {
        return;
    }
    while ((e = readdir(dir)) != NULL) {
        if (e->d_name[0] != '.') {
            snprintf(path, sizeof path, "agent/out/%s", e->d_name);
            visit(path, e->d_name);
        }
    }
    closedir(dir);
}

static void remove_output(const char *path, const char *name) {
    remove(path);
}

static void send_results(const char *status) {
    char line[64];
    remove(RUNNING);
    call_pc();
    snprintf(line, sizeof line, "DONE status=%s\n", status);
    send_all(line, port_strlen(line));
    send_file("ff8.log", "ff8.log");
    each_output(send_file);
    send_all("END\n", 4);
    hang_up();
}

/* --- the two ends of a run ------------------------------------------------------------------------ */

static int file_exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

static int read_config(const char *path) {
    char line[64], *port;
    FILE *f = fopen(path, "r");
    if (!f) {
        return -1;
    }
    line[0] = 0;
    if (fgets(line, sizeof line, f)) {
        size_t n = port_strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r' || line[n - 1] == ' ')) {
            line[--n] = 0;
        }
    }
    fclose(f);
    port = port_strchr(line, ':');
    if (port) {
        *port++ = 0;
    }
    pc.sin_family = AF_INET;
    pc.sin_port = htons((unsigned short)(port ? atoi(port) : DEFAULT_PORT));
    if (!inet_aton(line, &pc.sin_addr)) {
        port_log("%s: %s isn't an address\n", path, line);
        return -1;
    }
    return 0;
}

int ctr_agent_start(const char *config) {
    char line[160], name[80];
    const char *self;
    unsigned int size;
    FILE *f;
    if (read_config(config) != 0) {
        return 0;
    }
    active = 1;
    aptSetSleepAllowed(false); /* the console may lie closed between runs */
    mkdir("agent", 0777);
    mkdir("agent/out", 0777);
    port_log("agent: waiting for %s port %u. START: exit\n", inet_ntoa(pc.sin_addr), ntohs(pc.sin_port));
    if (file_exists(RUNNING)) {
        send_results("crashed");
    }
    remove("agent/scenario.txt");
    remove("agent/run.txt");
    self = self_path();
    while (1) {
        call_pc();
        snprintf(line, sizeof line, "READY model=%s relaunch=%d self=%s\n", ctr_is_new3ds() ? "new" : "old", can_relaunch(),
                 self ? port_strrchr(self, '/') + 1 : "ff8.3dsx");
        send_all(line, port_strlen(line));
        while (read_line(line, sizeof line) == 0) {
            if (sscanf(line, "PUT %79s %u", name, &size) == 2) {
                port_log("agent: %s, %u bytes\n", name, size);
                if (receive_file(name, size) != 0) {
                    port_log("agent: can't write %s\n", name);
                    break;
                }
            } else if (port_strcmp(line, "RUN") == 0) {
                network_off();
                each_output(remove_output);
                f = fopen(RUNNING, "w");
                if (f) {
                    fclose(f);
                }
                return 1;
            } else {
                if (port_strcmp(line, "RESTART") == 0) {
                    relaunch();
                }
                network_off();
                exit(0);
            }
        }
    }
}

/* --- a PC that plays (remote.c) ------------------------------------------------------------------- */

static void remote_send(const void *data, size_t size) {
    send_all(data, size); /* when the PC is gone, read_line says so next */
}

int ctr_remote_start(const char *config) {
    static const PortRemote remote = {read_line, remote_send};
    int at_once = 1;
    if (read_config(config) != 0) {
        return 0;
    }
    port_log("remote: waiting for %s port %u. START: exit\n", inet_ntoa(pc.sin_addr), ntohs(pc.sin_port));
    call_pc();
    setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, &at_once, sizeof at_once); /* each answer is waited for */
    port_remote_start(&remote);
    return 1;
}

int ctr_agent_finish(int status) {
    char text[16];
    if (!active) {
        return 0;
    }
    snprintf(text, sizeof text, "%d", status);
    ctr_spu_stop();
    port_wav_close();
    ctr_log_close();
    send_results(text);
    network_off();
    relaunch();
    return 1;
}
