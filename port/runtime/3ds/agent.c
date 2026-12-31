/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The hardware harness's console side (docs/port-plan.md task D5): when the data folder has an
 * agent.txt, naming a PC (its address, or address:port), the program takes its scripted run from
 * port/tools/hwrun.py there, sends back the log and the frames, and starts itself again for the next.
 *
 * The console connects, and is the one that speaks first. Lines end in \n, and file data follows its line:
 *
 *   at the start  console: READY model=new|old relaunch=0|1 self=NAME restarts=N
 *                 PC:      PUT NAME SIZE, and the file: for the data folder, or the agent folder in it
 *                          RUN [hang=SECONDS] [restart=apt|ns|ptm] [cause=hang|stuck|abort|fatal:VBLANK]:
 *                          play agent/scenario.txt and agent/run.txt, those that were sent
 *                          RESTART: start the program again (a new build was sent)
 *                          QUIT: back to the launcher
 *   at the end    console: DONE status=N failures=N gave_up=0|1 restarts=N, or in place of the number
 *                          "hang" (no frame for too long), "crashed" (the run before never came to its
 *                          end) or "closed" (from the HOME Menu)
 *                          FILE NAME SIZE, and the file: ff8.log and what the run wrote to agent/out/
 *                          END
 *
 * Between the two the network is off and its memory given back, so a run has what it has without an agent.
 *
 * A run that hangs or crashes ends with nobody at the console:
 *
 *   - A thread of its own, the guard, has a time by which something must happen: the next frame during a run,
 *     the next step while one ends. When a frame doesn't come, another thread, the ender, sends the log and the
 *     frames and starts the program again. When a step of an ending doesn't come, the guard restarts the console.
 *   - After a CPU exception ctr.c saves the log and calls ctr_agent_crashed, which restarts the console.
 *     Luma3DS then starts /boot.3dsx, which is port/boot/boot.c, and that starts this program.
 *   - agent/running says what the program was at, so that the next start can tell the PC. It counts the runs in a
 *     row that hung or crashed too, and after three the program ends in the launcher.
 *
 * The guard and ctr_agent_crashed call only the system: any lock of libctru's or the C library's may be held by a
 * thread that hangs or has crashed.
 *
 * Ending a hung run from a thread that watches the frames is adapted from ff9-3ds port/3ds/agent.c and
 * port/3ds/platform.c (https://github.com/maurizi/ff9-3ds, commit c38de6b), GPL-3.0-or-later. The rest does what
 * that agent does in a smaller way.
 */
#include <3ds.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <malloc.h>
#include <reent.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../runtime.h"
#include "ctr.h"

#define DEFAULT_PORT 5008
#define SOC_SIZE 0x100000
#define RUNNING "agent/running"
#define RESTARTS "agent/restarts" /* how often port/boot/boot.c has started the program since it last reached the PC */
#define MAX_FAILURES 3            /* runs in a row that hang or crash; boot.c has the same limit for RESTARTS */
#define HANG_SECONDS 30
#define END_SECONDS 20  /* for one step of ending a run */
#define NET_SECONDS 300 /* for a call to the PC, which may be off: connecting to nobody takes long */

extern int __system_argc;
extern char **__system_argv;

static struct sockaddr_in pc;
static int active, sock = -1;
static u32 *soc;
static char buffer[0x4000];
static size_t buffer_at, buffer_size;

/* --- starting again ------------------------------------------------------------------------------- */

static const char *self_path(void) {
    const char *self = __system_argc > 0 && __system_argv ? __system_argv[0] : NULL;
    /* A title has only the folder there (title.c). */
    return self && port_strncmp(self, "sdmc:/", 6) == 0 && self[port_strlen(self) - 1] != '/' ? self + 5 : NULL;
}

int ctr_can_relaunch(void) {
    return self_path() && ctr_loader_there();
}

static void relaunch(void) {
    if (self_path()) {
        ctr_start_next(self_path());
    }
}

/* --- what the program was at ---------------------------------------------------------------------- */

static FILE *running; /* kept open, so that a hung run's end needs no new file */
static int failures;  /* runs in a row that hung or crashed */
static int restarts;

/* The state is what the PC is told if the program ends here; "between" when there is nothing to tell. */
static void write_state(int count, const char *state) {
    if (!running) {
        running = fopen(RUNNING, "w");
    }
    if (running) {
        fseek(running, 0, SEEK_SET);
        fprintf(running, "%d %-10s\n", count, state);
        fflush(running);
        fsync(fileno(running));
    }
}

/* Returns 0 when there is no such file. */
static int read_state(int *count, char state[16]) {
    FILE *f = fopen(RUNNING, "r");
    if (!f) {
        return 0;
    }
    if (fscanf(f, "%d %15s", count, state) != 2) {
        *count = 1;
        snprintf(state, 16, "crashed");
    }
    fclose(f);
    return 1;
}

static void forget_state(void) {
    if (running) {
        fclose(running);
        running = NULL;
    }
    remove(RUNNING);
}

static void write_restarts(int count) {
    FILE *f = fopen(RESTARTS, "w");
    if (f) {
        fprintf(f, "%d\n", count);
        fclose(f);
    }
}

static int read_restarts(void) {
    int count = 0;
    FILE *f = fopen(RESTARTS, "r");
    if (f) {
        if (fscanf(f, "%d", &count) != 1) {
            count = 0;
        }
        fclose(f);
    }
    return count;
}

/* --- restarting the console ----------------------------------------------------------------------- */

/* After a restart Luma3DS starts homebrew only when NS has left it no title to start (configureHomebrewAutoboot in
 * its arm9/source/deliver_arg.c). The first goes through APT, and is also what the Homebrew Launcher and Luma3DS's own menu restart
 * with. The third asks PTM directly, and is the one that brought a New 2DS XL back to ff8 by itself after a crash. So that one is tried first, then
 * the others from the first on. */
static const char *const restart_names[] = {"apt", "ns", "ptm"};
#define RESTART_WAYS 3
static int restart_first = 2;
static Handle ns_handle, ptm_handle; /* opened when a run starts */

static int restart_by_name(const char *name) {
    int i;
    for (i = 0; i < RESTART_WAYS; i++) {
        if (port_strcmp(name, restart_names[i]) == 0) {
            restart_first = i;
            return 0;
        }
    }
    return -1;
}

/* What libctru's APT_HardwareResetAsync, NS_RebootSystem and PTMSYSM_RebootAsync send, without the first one's lock,
 * which a crashed thread may hold. */
static Result ask_restart(int way) {
    u32 *command = getThreadCommandBuffer();
    Handle h = way == 1 ? ns_handle : ptm_handle;
    Result result;
    if (way == 0) {
        srvSetBlockingPolicy(true); /* as in start_guard */
        result = srvGetServiceHandleDirect(&h, "APT:S");
        if (R_FAILED(result)) {
            result = srvGetServiceHandleDirect(&h, "APT:U");
        }
        srvSetBlockingPolicy(false);
        if (R_FAILED(result)) {
            return result;
        }
        command[0] = IPC_MakeHeader(0x4E, 0, 0);
    } else if (way == 1) {
        command[0] = IPC_MakeHeader(0x16, 0, 0);
    } else {
        u64 timeout = 3000000000ULL; /* for the programs to end */
        command[0] = IPC_MakeHeader(0x409, 2, 0);
        command[1] = (u32)timeout;
        command[2] = (u32)(timeout >> 32);
    }
    if (!h) {
        return -1;
    }
    result = svcSendSyncRequest(h);
    result = R_SUCCEEDED(result) ? (Result)command[1] : result;
    if (way == 0) {
        svcCloseHandle(h);
    }
    return result;
}

static void __attribute__((noreturn)) restart_console(void) {
    int n;
    for (n = 0;; n++) {
        int way = (restart_first + n) % RESTART_WAYS;
        Result result;
        ctr_log_now("agent: restarting the console (%s)\n", restart_names[way]);
        result = ask_restart(way);
        svcSleepThread(10000000000LL);
        ctr_log_now("agent: still here (%08lx)\n", (unsigned long)result);
    }
}

/* --- the guard ------------------------------------------------------------------------------------ */

typedef enum { AT_REST, AT_RUN, AT_END, AT_CRASH, AT_RESTART } Phase;
static volatile Phase phase;
static volatile u32 due; /* the second by which something must happen */
static volatile int paused;
static int hang_seconds = HANG_SECONDS;
static Thread guard, ender;
static Handle game; /* the thread that starts the run */
static LightEvent hung;
static volatile u32 last_stack; /* the game's stack pointer at the last frame */

void Psyz_3dsThreadLeft(void); /* PSY-Z's private 3ds_platform.h */

static u32 seconds_now(void) {
    return (u32)(svcGetSystemTick() / SYSCLOCK_ARM11);
}

static void allow(int seconds) {
    due = seconds_now() + (u32)seconds;
}

static void __attribute__((noreturn)) stay_here(void) {
    while (1) {
        svcSleepThread(1000000000);
    }
}

/* The one thread that may end the run: the others stop here. */
static void begin_end(void) {
    static volatile int taken;
    if (__sync_lock_test_and_set(&taken, 1)) {
        stay_here();
    }
    allow(END_SECONDS);
    __sync_synchronize();
    phase = AT_END;
}

/* In the HOME Menu there are no frames. */
static void on_apt(APT_HookType type, void *arg) {
    (void)arg;
    if (type == APTHOOK_ONSUSPEND || type == APTHOOK_ONSLEEP) {
        paused = 1;
    } else if (type == APTHOOK_ONRESTORE || type == APTHOOK_ONWAKEUP) {
        allow(phase == AT_RUN ? hang_seconds : END_SECONDS);
        paused = 0;
    }
}

static void guard_main(void *arg) {
    u32 last_due = 0, reads = 0;
    int loads = 0;
    (void)arg;
    ctr_watch_thread("guard");
    while (1) {
        svcSleepThread(250000000);
        ctr_rest_wait();
        ctr_rest_ran(CTR_RAN_GUARD);
        if (paused) {
            allow(phase == AT_RUN ? hang_seconds : END_SECONDS);
            continue;
        }
        if (due != last_due) {
            last_due = due;
            reads = port_disc_reads();
            loads = 0;
        }
        if (phase == AT_RESTART) {
            restart_console();
        }
        if (phase == AT_REST || (s32)(seconds_now() - due) < 0) {
            continue;
        }
        if (phase != AT_RUN) {
            ctr_log_now("agent: the run doesn't end\n");
            restart_console();
        }
        /* A load that is still reading isn't a hang, up to a point. */
        if (port_disc_reads() != reads && loads < 3) {
            reads = port_disc_reads();
            loads++;
            allow(hang_seconds);
            last_due = due;
            continue;
        }
        allow(END_SECONDS);
        phase = AT_END;
        LightEvent_Signal(&hung);
    }
}

static void log_where(void) {
    int i;
    ctr_log_now("hang: no frame for %d seconds after vblank %u, with", hang_seconds, port_script_vblank());
    for (i = 0; i < PSX_SLOT_COUNT; i++) {
        const PsxOverlay *o = psx_ovl_resident[i] ? psx_overlay_by_id(psx_ovl_resident[i]) : NULL;
        if (o) {
            ctr_log_now(" %s", o->path);
        }
    }
    ctr_log_now(" loaded\n");
    ctr_log_calls("hang", last_stack - 0x400);
}

static void send_results(const char *status, int count);

static void ender_main(void *arg) {
    (void)arg;
    ctr_watch_thread("ender");
    LightEvent_Wait(&hung);
    begin_end();
    log_where();
    /* If it goes round for ever, libctru's thread for APT, which is below it, never gets to end. */
    svcSetThreadPriority(game, 0x3F);
    write_state(failures + 1, "hang");
    ctr_spu_stop();
    port_wav_close();
    ctr_log_close();
    allow(END_SECONDS);
    send_results("hang", failures + 1);
    exit(0);
}

/* The program ends during a run that nothing here has ended: from the HOME Menu, or with the power button. */
static void on_exit_early(void) {
    if (phase == AT_RUN) {
        phase = AT_REST;
        write_state(failures, "closed");
    }
}

static void start_guard(void) {
    static aptHookCookie cookie;
    s32 priority = 0x30;
    int core = ctr_is_new3ds() ? 2 : 0;
    svcGetThreadPriority(&priority, CUR_THREAD_HANDLE);
    srvSetBlockingPolicy(true); /* an error, not a wait, when a service has no session free */
    if (R_FAILED(srvGetServiceHandle(&ns_handle, "ns:s"))) {
        ns_handle = 0;
    }
    if (R_FAILED(srvGetServiceHandle(&ptm_handle, "ptm:sysm"))) {
        ptm_handle = 0;
    }
    srvSetBlockingPolicy(false);
    svcDuplicateHandle(&game, CUR_THREAD_HANDLE);
    LightEvent_Init(&hung, RESET_ONESHOT);
    /* The loads before the first frame come on top. */
    allow(hang_seconds + 30);
    phase = AT_RUN;
    aptHook(&cookie, on_apt, NULL);
    /* The guard is there until the process ends, so its memory must be too. */
    Psyz_3dsThreadLeft();
    ender = threadCreate(ender_main, NULL, 16 * 1024, priority - 3, core, false);
    guard = threadCreate(guard_main, NULL, 8 * 1024, priority - 4, core, false);
    atexit(on_exit_early);
}

void ctr_agent_crashing(void) {
    if (phase == AT_RUN) {
        allow(END_SECONDS);
        phase = AT_CRASH;
    }
}

void ctr_agent_crashed(void) {
    if (phase == AT_REST) {
        return;
    }
    if (phase == AT_END) { /* the guard restarts the console if the end doesn't come */
        stay_here();
    }
    /* From the guard's thread first: this one may have left a service waiting for it. */
    phase = AT_RESTART;
    svcSleepThread(15000000000LL);
    restart_console();
}

/* --- causes, to test all this --------------------------------------------------------------------- */

static char cause[8];
static unsigned int cause_at;

static void do_cause(void) {
    int *volatile nowhere = NULL;
    port_log("agent: %s, as asked\n", cause);
    if (port_strcmp(cause, "abort") == 0) {
        *(volatile int *)nowhere = 1;
    } else if (port_strcmp(cause, "fatal") == 0) {
        port_fatal("asked for by the PC");
    } else if (port_strcmp(cause, "stuck") == 0) {
        __malloc_lock(_REENT); /* nobody can open a file any more, so the run can't end cleanly */
    }
    while (1) {
        __asm__ volatile("");
    }
}

void ctr_agent_vsync(void) {
    int here;
    if (phase == AT_END) { /* the frame came after all, but the run is being ended */
        stay_here();
    }
    if (phase != AT_RUN) {
        return;
    }
    last_stack = (u32)&here;
    allow(hang_seconds);
    if (cause[0] && port_script_vblank() >= cause_at) {
        do_cause();
    }
}

/* The words after RUN. */
static void read_run_options(char *text) {
    char *word;
    while ((word = port_strchr(text, ' ')) != NULL) {
        char value[16];
        text = word + 1;
        if (sscanf(text, "hang=%d", &hang_seconds) == 1 || sscanf(text, "cause=%7[a-z]:%u", cause, &cause_at) >= 1) {
            continue;
        }
        if (sscanf(text, "restart=%15[a-z]", value) == 1) {
            restart_by_name(value);
        }
    }
    if (hang_seconds < 5) {
        hang_seconds = HANG_SECONDS;
    }
}

/* --- the connection ------------------------------------------------------------------------------- */

static void hang_up(void) {
    if (sock >= 0) {
        closesocket(sock);
        sock = -1;
    }
}

static int wifi; /* the service that knows about it is open */

void ctr_network_off(void) {
    hang_up();
    if (wifi) {
        wifi = 0;
        acExit();
    }
    if (soc) {
        socExit();
        free(soc);
        soc = NULL;
    }
}

int ctr_network_on(void) {
    if (!soc) {
        soc = memalign(0x1000, SOC_SIZE);
        /* It is on already when 3dslink started the program. */
        if (soc && R_FAILED(socInit(soc, SOC_SIZE))) {
            free(soc);
            soc = NULL;
        }
    }
    return soc != NULL;
}

/* The HOME Menu has the console join its access point. When it hasn't after a while, ask for it. */
int ctr_join_wifi(int seconds) {
    static Handle joined;
    static acuConfig config;
    u32 status = 1;
    if (!wifi) {
        wifi = R_SUCCEEDED(acInit());
    }
    if (!wifi || R_FAILED(ACU_GetWifiStatus(&status)) || status) {
        return 1;
    }
    if (seconds == 2) {
        port_log("agent: waiting for Wi-Fi\n");
    }
    if (seconds % 30 == 20 && (joined || R_SUCCEEDED(svcCreateEvent(&joined, RESET_ONESHOT))) &&
        R_SUCCEEDED(ACU_CreateDefaultConfig(&config))) {
        ACU_ConnectAsync(&config, joined);
    }
    return 0;
}

/* The owner ends the program: nothing is to start it again but the owner. */
static void __attribute__((noreturn)) leave(int results_kept) {
    if (results_kept) {
        write_restarts(MAX_FAILURES);
    } else {
        forget_state();
    }
    exit(0);
}

/* Until the PC answers. START or the system ends the program. */
static void call_pc(int results_kept) {
    int seconds;
    hang_up();
    buffer_at = buffer_size = 0;
    for (seconds = 0;; seconds++) {
        int i;
        allow(NET_SECONDS);
        ctr_network_on();
        ctr_join_wifi(seconds);
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock >= 0 && connect(sock, (struct sockaddr *)&pc, sizeof pc) == 0) {
            allow(END_SECONDS);
            remove(RESTARTS);
            return;
        }
        hang_up();
        for (i = 0; i < 60; i++) {
            hidScanInput();
            if (!aptMainLoop() || (hidKeysDown() & KEY_START)) {
                leave(results_kept);
            }
            svcSleepThread(16700000); /* and not a vblank, which a hung run's GPU may not give */
        }
    }
}

static int send_all(const void *data, size_t size) {
    const char *at = data;
    while (size) {
        ssize_t sent;
        allow(NET_SECONDS);
        sent = send(sock, at, size, 0);
        if (sent <= 0) {
            return -1;
        }
        at += sent;
        size -= (size_t)sent;
    }
    allow(END_SECONDS);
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

/* count: the runs in a row that hung or crashed, this one too. After the last of them the program isn't set to start
 * again. */
static void send_results(const char *status, int count) {
    char line[96];
    int gave_up = count >= MAX_FAILURES;
    call_pc(1);
    snprintf(line, sizeof line, "DONE status=%s failures=%d gave_up=%d restarts=%d\n", status, count, gave_up, restarts);
    send_all(line, port_strlen(line));
    send_file("ff8.log", "ff8.log");
    each_output(send_file);
    send_all("END\n", 4);
    if (gave_up) {
        forget_state();
        ctr_network_off();
        exit(0);
    }
    write_state(count, "between");
    if (phase == AT_END) {
        ctr_network_off();
        relaunch();
        allow(END_SECONDS);
    } else {
        hang_up();
    }
    failures = count;
    restarts = 0;
}

/* --- the two ends of a run ------------------------------------------------------------------------ */

static int read_config(const char *path) {
    char line[64], more[64], *port;
    FILE *f = fopen(path, "r");
    if (!f) {
        return -1;
    }
    line[0] = more[0] = 0;
    if (fgets(line, sizeof line, f)) {
        size_t n = port_strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r' || line[n - 1] == ' ')) {
            line[--n] = 0;
        }
    }
    while (fgets(more, sizeof more, f)) {
        char name[16];
        if (sscanf(more, "restart=%15[a-z]", name) == 1 && restart_by_name(name) != 0) {
            port_log("%s: no way to restart is called %s\n", path, name);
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
    char line[160], name[80], state[16];
    const char *self;
    unsigned int size;
    int count;
    if (read_config(config) != 0) {
        return 0;
    }
    active = 1;
    aptSetSleepAllowed(false); /* the console may lie closed between runs */
    mkdir("agent", 0777);
    mkdir("agent/out", 0777);
    port_log("agent: waiting for %s port %u. START: exit\n", inet_ntoa(pc.sin_addr), ntohs(pc.sin_port));
    restarts = read_restarts();
    if (read_state(&count, state)) {
        failures = count;
        if (port_strcmp(state, "between") != 0) {
            send_results(state, count);
        }
    }
    remove("agent/scenario.txt");
    remove("agent/run.txt");
    self = self_path();
    while (1) {
        call_pc(0);
        snprintf(line, sizeof line, "READY model=%s relaunch=%d self=%s restarts=%d\n", ctr_is_new3ds() ? "new" : "old",
                 ctr_can_relaunch(), self ? port_strrchr(self, '/') + 1 : "ff8.3dsx", restarts);
        restarts = 0;
        send_all(line, port_strlen(line));
        while (read_line(line, sizeof line) == 0) {
            if (sscanf(line, "PUT %79s %u", name, &size) == 2) {
                port_log("agent: %s, %u bytes\n", name, size);
                if (receive_file(name, size) != 0) {
                    port_log("agent: can't write %s\n", name);
                    break;
                }
            } else if (port_strncmp(line, "RUN", 3) == 0) {
                read_run_options(line);
                ctr_network_off();
                each_output(remove_output);
                write_state(failures + 1, "crashed"); /* until it is known to be anything else */
                start_guard();
                return 1;
            } else {
                if (port_strcmp(line, "RESTART") == 0) {
                    relaunch();
                } else {
                    forget_state();
                }
                ctr_network_off();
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
    call_pc(0);
    setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, &at_once, sizeof at_once); /* each answer is waited for */
    port_remote_start(&remote);
    return 1;
}

int ctr_agent_finish(int status) {
    char text[16];
    if (!active) {
        return 0;
    }
    begin_end();
    snprintf(text, sizeof text, "%d", status);
    write_state(0, text);
    ctr_spu_stop();
    port_wav_close();
    ctr_log_close();
    send_results(text, 0);
    return 1;
}
