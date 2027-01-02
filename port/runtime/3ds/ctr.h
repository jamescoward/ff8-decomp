/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The 3DS program's calls into libctru (ctr.c). libctru and PSY-Z both define s32 and u32, as
 * different C types of the same size, so no file includes both: main.c has PSY-Z's headers and
 * ctr.c has libctru's.
 */
#ifndef PORT_3DS_CTR_H
#define PORT_3DS_CTR_H

#include <stddef.h>
#include <stdint.h>

/* Copy everything written to stderr into the debug log (Azahar's, or gdb's) and into `path` in the
 * data folder, as well as the bottom screen; and log a CPU exception before the system handles it. */
void ctr_log_init(const char *path);
/* Write to the log without the bottom screen. */
void ctr_log_write(const char *text, size_t len);
/* Write to the bottom screen without the log. */
void ctr_screen_write(const char *text, size_t len);
/* Write to the log and the card at once, though another thread may have stopped with the log's locks. */
void ctr_log_now(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
/* The calls on the stack from that address on, the same way: a line that starts with the word and "calls". */
void ctr_log_calls(const char *word, uint32_t sp);
/* Close the log's file; the rest goes on. */
void ctr_log_close(void);
/* The thread that calls it: its CPU exceptions go to the log too, under that name. Again does nothing. */
void ctr_watch_thread(const char *name);

/* The HOME Menu and sleep (rest.c). From ctr_rest_start to ctr_rest_stop, the threads stop while the console is away. */
void ctr_rest_start(void);
void ctr_rest_stop(void);
/* A thread's, when it has nothing to do or between two pieces of work: returns when the console is there, at once when
 * it has been all along. Returns whether it was away. */
int ctr_rest_wait(void);
/* The program ends: nobody waits there any more. */
void ctr_rest_over(void);
/* How often the console has been away. */
unsigned int ctr_rest_times(void);
/* After each VSync. */
void ctr_rest_vsync(void);
/* A thread did some work: counted while the console is away, when none should. */
enum { CTR_RAN_SOUND, CTR_RAN_DRIVER, CTR_RAN_DISC, CTR_RAN_GUARD, CTR_RAN_KINDS };
void ctr_rest_ran(int who);
/* What sleep costs (power.c). The battery, -1 for what isn't known: 256ths of a percent, millivolts, and the system's 0 to 5. */
typedef struct {
    int parts, millivolts, fifths, charging;
} CtrBattery;
CtrBattery ctr_battery(void);
const char *ctr_battery_say(const CtrBattery *b, char *text, size_t size);
/* In percent, and percent an hour. Returns 0 when that can't be said, as on the charger. */
int ctr_battery_lost(const CtrBattery *before, const CtrBattery *after, uint64_t ms, double *lost, double *an_hour);
void ctr_time_say(uint64_t ms, char *text, size_t size);
/* When the program ends, and at the next start: what was lost since, or "". */
void ctr_power_left(void);
const char *ctr_power_since(void);
void ctr_power_let_go(void);
int ctr_power_take_back(void); /* 0 when something doesn't come back */
void ctr_power_watch(void);
void ctr_power_seen(void);
/* Wait until every worker has nothing to do or waits in ctr_rest_wait (async.c). Returns 0 when one doesn't in time. */
int ctr_workers_rest(int ms);
/* Write what there is of the log to the card, and return once it is there. */
void ctr_log_flush(void);
/* The game's thread has crashed. */
int ctr_crashed(void);

/* How long things take (perf.c). Once the game starts, a line every 5 seconds in the log and one a second
 * at the foot of the bottom screen. */
void ctr_perf_start(void);
/* After each VSync. */
void ctr_perf_vsync(void);
/* Around a wait that isn't to count as the console's time. */
void ctr_perf_away(void);
void ctr_perf_back(void);
/* The console was away for so many system ticks, in ctr_perf_away. */
void ctr_perf_was_away(uint64_t ticks);
/* The vblanks that passed before the last VSync began to wait, while the game was working. */
unsigned int ctr_vblanks_missed(void);
/* How many vblanks the game has had more than there were, by going faster (port/runtime/speed.c). */
unsigned int ctr_vblanks_ahead(void);
/* Whether the last VSync waited for one and showed a picture. */
int ctr_vblank_was_real(void);
/* 0: PSY-Z's VSync shows the picture and doesn't wait, until this is called with 1. */
void ctr_vsync_waits(int on);
/* System ticks that core 2 has spent mixing, the longest tick of the sound driver, and the 11.6 ms buffers
 * that came late or had no room, since the start (audio.c). */
typedef struct {
    uint64_t ticks, longest;
    uint32_t late, dropped;
} CtrAudioLoad;
void ctr_audio_load(CtrAudioLoad *load);
/* System ticks that the movie worker has worked since the start (async.c). */
uint64_t ctr_movie_ticks(void);

/* Whether [base, base + size) is the start of the application heap that PSY-Z kept for its arena,
 * mapped and outside malloc's reach (psyz/src/3ds/3ds_os.c). */
int ctr_heap_reserved(uintptr_t base, size_t size);

/* The New 3DS family: 804 MHz, the L2 cache and core 2. */
int ctr_is_new3ds(void);

/* The lower screen (bottom.c): the game's menu and the port's buttons, with the log behind one of them. Without
 * port_touch_on (runtime.h) these do nothing, and the log has the screen. */
void ctr_bottom_start(void);
void ctr_bottom_vsync(void);
/* Before a picture goes on the upper screen. */
void ctr_bottom_between(void);
/* The rows of text that the log and the statistics have. */
int ctr_log_rows(void);
/* A page of text in the log's place, until Close: the first line large, lines that start with ! in red, 38 letters each. */
void ctr_bottom_page(const char *text);
/* The program has stopped: show what the log has now, and nothing else any more. */
void ctr_bottom_log_only(void);

/* Starting for a player (title.c). Whether the program is an installed title, and not a .3dsx. */
int ctr_is_title(void);
/* Text on the whole lower screen until A. START ends the program. The name goes to the debug log, for tests. */
void ctr_page(const char *name, const char *text);
/* An old 3DS, or a file that is missing: say so and end. Without the sound's firmware the player can go on. */
void ctr_check_model(void);
void ctr_check_files(int disc_named);
/* The credits and licences on the lower screen, when SELECT is held while the program starts. */
void ctr_show_notices(void);
/* How to update a title, which "Update from a phone" can't do. */
void ctr_title_update(void);

/* Which button of the PS1 each of the 3DS's presses. */
void ctr_set_buttons(void);

/* Where the Circle Pad is, some 156 each way at most. */
void ctr_circle_pad(int *right, int *up);

/* After a fatal stop: keep the log on the bottom screen until START is pressed or the system asks the
 * program to close. */
void ctr_wait_for_start(void);

/* Flush all of the GPU's memory from the CPU's cache for each picture (perf.c), and not only what PSY-Z knows
 * it has changed: slower, to see whether a wrong picture on a console comes from that. */
extern int ctr_flush_all;

/* The start menu (menu.c), when the data folder has tests/: returns 1 once something is chosen, with its log's
 * path and its fixture's ("" for the game itself), and 0 without that folder. */
typedef struct {
    char log[64], scenario[64];
} CtrStart;
int ctr_menu(CtrStart *start);

/* The start menu's screen for a new console kit from a phone (update.c). The program may end in it. */
void ctr_update(void);
/* First of all: when the console went off while a kit was put in place, put the rest of it there and start the new
 * program. Without that it does nothing. */
void ctr_update_finish(void);

/* The hardware harness (agent.c). With a file at `config`, wait for the PC it names to send a run;
 * returns 1 once agent/scenario.txt and agent/run.txt are there, those that were sent, and 0 without
 * the file. */
int ctr_agent_start(const char *config);
/* The run is over: send its results to the PC and have the program started again when it ends. Returns
 * 0 when there is no agent. */
int ctr_agent_finish(int status);
/* After each vblank of the game. */
void ctr_agent_vsync(void);
/* After a CPU exception: before the log is saved, and after it. In a run for a PC the second restarts the console, and
 * when it isn't reached the console restarts all the same. It returns when there is no such run. */
void ctr_agent_crashing(void);
void ctr_agent_crashed(void);
/* The network, for the harness and update.c: its memory is given back when it is off. Returns 0 when there is none. */
int ctr_network_on(void);
void ctr_network_off(void);
/* Called once a second until it returns 1: the console is on a Wi-Fi network, or can't tell. */
int ctr_join_wifi(int seconds);
/* Whether the program can be started again when it ends, by the path it was started from. */
int ctr_can_relaunch(void);
/* Whether Luma3DS's loader can be told what to start next (loader.c). */
int ctr_loader_there(void);
/* Have the .3dsx at that path on the SD card started when this program ends. Returns 0 when it can't be. */
int ctr_start_next(const char *path);
/* With a file at `config`, connect to the PC it names, which then plays the game (port/tools/play.py). Returns
 * 0 without the file. The network stays on. */
int ctr_remote_start(const char *config);
/* Open the sound output, before the SPU starts (audio.c). */
void ctr_audio_start(void);
/* The audio thread has mixed one of the sound driver's ticks in that many system ticks. */
void ctr_audio_mixed(uint64_t ticks);
/* Stop the audio thread (spu_client.c). */
void ctr_spu_stop(void);

#endif
