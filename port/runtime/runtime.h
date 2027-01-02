/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The port's runtime (docs/port-plan.md task C4): PS1 memory, the relocation tables, loading main
 * and the overlays from the user's disc, and the names the decompilation's port build leaves to
 * it (port_gp, port_hw_addr, psx_ovl_resident, psx_bad_overlay_call).
 *
 * Nothing here includes the decompilation's headers: the runtime is built as plain C, and reaches
 * the game only through psx_ram and the generated tables (port/tools/gen_link.py).
 *
 * The runtime never calls a C library function the game's SDK also names (memcpy, memset, printf,
 * open, read, ...): those names belong to the game's link, where a function with no C yet is a
 * stub (port/tools/gen_stubs.py). It uses stdio's f* functions and its own copies instead.
 */
#ifndef PORT_RUNTIME_H
#define PORT_RUNTIME_H

#include <stddef.h>
#include <stdint.h>

#include "port_battle.h"
#include "port_mem.h"
#include "port_scenario.h"

/* --- the generated link data (port/tools/gen_link.py) ------------------------------------------ */

/* An overlay: its id (its psx_ovl_resident value), slot, load address, size in RAM with its .bss,
 * its file's first sector and size in FF8DISC1.IMG and whether the file is LZS-packed
 * (config/SLUS_008.92_FF8DISC1.IMG.lock.yaml, config/original_bin.yaml), and its path under
 * original/ (bin/menu/menumain.ovl). */
typedef struct {
    uint32_t id, slot, vram, size;
    uint32_t img_sector, disc_size, lzs;
    const char *path;
} PsxOverlay;

extern const PsxOverlay psx_overlays[];
extern const uint32_t psx_overlay_count;
extern const uint32_t psx_native_index[];
extern const uint32_t psx_native_count;
extern const uint32_t psx_linkinfo_id;

/* The scratchpad address the game keeps in $gp (port_common.h's GP_ macros). */
extern uint32_t port_gp;

#define PSX_SLOT_COUNT 7
extern uint16_t psx_ovl_resident[PSX_SLOT_COUNT];

/* --- worker threads (host/async.c, 3ds/async.c) -------------------------------------------------- */

typedef enum {
    PORT_WORKER_MOVIE, /* decoding: on a core of its own */
    PORT_WORKER_DISC,  /* reading ahead: it mostly waits for the card */
    PORT_WORKER_SAVE,  /* writing an autosave, when nothing else is to do */
    PORT_WORKER_COUNT
} PortWorker;

/* Run fn(arg) on the worker, once its job before is done. Returns 0 when there is no such worker: the
 * caller does the job itself. Only one thread may give a worker its jobs. */
int plat_async(PortWorker worker, void (*fn)(void *), void *arg);
/* Wait until the worker has nothing to do. */
void plat_async_wait(PortWorker worker);
/* A worker calls it between two pieces of long work: it waits there while the console is asleep or in the HOME Menu. */
void plat_rest_point(PortWorker worker);
/* For tests, on the 3DS: as if the player had opened the HOME Menu, or shut the lid, and come back after so many seconds. */
void plat_away(int sleep, unsigned int seconds);

/* --- messages ------------------------------------------------------------------------------------ */

void port_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void port_fatal(const char *fmt, ...) __attribute__((format(printf, 1, 2), noreturn));

/* The platform's end of a fatal stop (exit on the host). */
void plat_exit(int code) __attribute__((noreturn));

/* Host only (port/runtime/host/watch.c): from now on, log every write into psx_ram's kernel area
 * and the function that made it (--watch-kernel). */
void port_watch_kernel_area(void);

/* Host only (port/runtime/host/divide.c): from now on a division by zero gives what the PS1's div does,
 * instead of stopping the program. The 3DS's needs no start (port/runtime/3ds/divide.c). */
void port_allow_divisions(void);

/* The C library's memory and string functions, under the runtime's own names (see above). */
void port_copy(void *dst, const void *src, size_t n);
void port_zero(void *dst, size_t n);
size_t port_strlen(const char *s);
int port_memcmp(const void *a, const void *b, size_t n);
int port_strcmp(const char *a, const char *b);
int port_strncmp(const char *a, const char *b, size_t n);
char *port_strchr(const char *s, int c);
char *port_strrchr(const char *s, int c);

/* --- the disc (disc.c) --------------------------------------------------------------------------- */

#define PORT_SECTOR 2048u

/* The discs of the game. */
#define PORT_DISCS 4

/* Tell the runtime of a disc image: a .cue (its first data track), a raw .bin of 2352-byte sectors, or an
 * .iso of 2048-byte ones. Returns which disc of the game it is, or 0 when it is none. */
int port_disc_add(const char *path);
/* port_disc_insert (port_mem.h) puts one of them in the drive. This is the number of the one there. */
int port_disc_number(void);
/* The name of its boot executable: "SLUS_008.92" on disc 1. */
const char *port_disc_boot_file(void);
/* The platform's part of the change (host/main.c, 3ds/main.c): PSY-Z reads CD audio from the image itself. */
void plat_disc_inserted(const char *path);
/* Read `count` 2048-byte sectors from `lba` (absolute, as the PS1 counts them). */
void port_disc_read(uint32_t lba, void *dst, uint32_t count);
/* Read `size` bytes from `lba` on. */
void port_disc_read_bytes(uint32_t lba, void *dst, uint32_t size);
/* Find a file by its ISO 9660 path ("SLUS_008.92", "DATA/X.BIN"; case and ";1" don't matter).
 * Returns 0 when it isn't there. */
int port_disc_find(const char *path, uint32_t *lba, uint32_t *size);
/* A whole 2352-byte sector as a raw image holds it. An .iso's sectors get a Mode 2 Form 1
 * header made up for them (sync, address, mode 2, a data subheader), and no EDC or ECC. */
void port_disc_read_raw(uint32_t lba, void *dst);

/* From now on the game's loader reads in the background, as on the PS1: port_disc_ready says whether `count`
 * sectors from lba are in memory, and has the disc's worker read them, and up to `total` from there on, when they
 * aren't. Without port_disc_background they always are, and reading them takes as long as it takes. speed: at most
 * so many KB a second, for tests, or 0. */
void port_disc_background(int speed);
int port_disc_ready(uint32_t lba, uint32_t count, uint32_t total);
/* Read something for the port itself while the game runs. Call it again and again, with what is still missing: it returns how many
 * sectors have come to dst now, often 0. The game's own reads go first. Without port_disc_background all are read at once. */
uint32_t port_disc_aside(uint32_t lba, uint32_t count, void *dst);

/* What the disc has cost since the start: the blocks and bytes read, the time they took, and
 * how long the game waited for them; and the longest read since the last call. In plat_ticks. */
typedef struct {
    uint32_t reads, bytes;
    uint64_t ticks, longest, waited;
} PortDiscLoad;
void port_disc_load(PortDiscLoad *load);
/* How long the game has waited for the disc since the start, in plat_ticks's. */
uint64_t port_disc_waited(void);
/* The blocks alone, from any thread. */
uint32_t port_disc_reads(void);
/* Whether the image can still be read, after the console has slept. */
int port_disc_there(void);
/* The platform's clock, in ticks of its own, and how many milliseconds so many are. */
uint64_t plat_ticks(void);
unsigned int plat_ms(uint64_t ticks);

/* --- the stick (stick.c) -------------------------------------------------------------------------- */

/* A DualShock's left stick, from how far the Circle Pad is to the right and up (some 156 at most). */
void port_stick_axes(int right, int up, unsigned char *x, unsigned char *y);
/* The d-pad's directions for it, as libetc's PADL* bits. */
unsigned int port_stick_ways(unsigned char x, unsigned char y);

/* The commit that the program was built from, with a + when files were changed (version.c). */
const char *port_version(void);

/* --- the extras (extras.c, port_mem.h) ------------------------------------------------------------ */

/* What the player has chosen, or Enhanced when there is nothing yet. Without this call the game is as the original, and has no
 * page for them: so it is in a scripted run. */
void port_extras_load(void);
/* --extras. Returns -1 for a name that isn't one. */
int port_extras_option(const char *value);

/* --- autosaves (autosave.c, port_autosave.h) ------------------------------------------------------ */

/* The extra for them. In a fixture none are written unless it asks, with --autosave. */
extern int port_autosave_on;
void port_autosave_ask(void);
/* Write a new file, whole or not at all. Returns 0 when it is there. */
int port_file_put(const char *name, const void *data, size_t size);
/* For tests: write psx_ram to a file in that folder with each autosave, and once after one is loaded. */
void port_autosave_ram(const char *folder);

/* --- relocation and loading (load.c) ------------------------------------------------------------- */

/* The game has reached its next VSync, for port_cd_read_pending (port_mem.h). */
void port_cd_vsync(void);

/* Read psxrel.bin (port/tools/gen_relocs.py) and check it was made for this program. */
void psx_relocs_load(const char *path);
/* What such a file is, from its head and its length alone. */
typedef enum { PSX_RELOCS_FIT, PSX_RELOCS_MISSING, PSX_RELOCS_CUT, PSX_RELOCS_OTHER } PsxRelocsState;
PsxRelocsState psx_relocs_state(const char *path);
/* The relocations of a section: 0 for main, an overlay's id for an overlay. NULL if it has none. */
const uint32_t *psx_relocs(uint32_t section);
/* Convert the pointer words of a section that lie in psx_ram's [off, off + len). */
void psx_relocate(const uint32_t *relocs, uint32_t off, uint32_t len);

/* Read main's data from the disc into psx_ram and relocate it. */
void psx_load_main(void);

const PsxOverlay *psx_overlay_by_id(uint32_t id);
const PsxOverlay *psx_overlay_by_name(const char *name);

/* An overlay's bytes have landed in psx_ram's [off, off + len): relocate them, and make it the
 * resident overlay of its slot. Any other slot whose overlay the load overwrote is cleared. Called
 * when the game's loader has landed one (port_cd_read_done, below). */
void psx_overlay_landed(uint32_t id, uint32_t off, uint32_t len);

/* The game's reads from the disc (task C5). PSY-Z's libcd reads every data sector through the
 * platform, which reports each one here; the game's loader reports the end of each read, after
 * LZS-packed data is unpacked, through port_cd_read_done (port_mem.h, from a patch in
 * src/cdread.c). A read that covered an overlay's file, and went to the overlay's load address,
 * has landed it: psx_overlay_landed. */
void psx_cd_sector_read(uint32_t lba);

/* Another disc is in the drive: read where its overlays are. */
void psx_disc_changed(void);

/* Load an overlay into its slot through the game's own loader (cdReadSync, or cdReadAsyncSync for
 * an LZS-packed file), from its place on the disc, before the game starts. */
void port_overlay_load(const char *name);
/* An overlay's file as it is on the disc in the drive, in memory that the caller frees. NULL when it is packed. */
unsigned char *port_overlay_file(const PsxOverlay *o, uint32_t *size);
/* The bytes of one that isn't packed that would be at that address, from the disc. Returns 0 when it has none there. */
int port_overlay_part(const PsxOverlay *o, uint32_t vram, void *dst, uint32_t size);

/* --- scenario fixtures (scenario.c) -------------------------------------------------------------- */

/* Read a fixture. Stops the program when it can't. */
void port_scenario_load(const char *path);
/* Pad 1's buttons for the next vblank while port_scenario_waiting() (port_mem.h): libetc's PAD*
 * bits, pressed = 1. They take the game through the intro and the title menu's NEW GAME. */
unsigned int port_scenario_title_pad(void);
/* Pad 1's buttons in this frame of the fixture (pad=). */
unsigned int port_scenario_pad(void);
/* The left stick of the fixture's pad, 0xXXYY, or -1 when it has a digital one. */
int port_scenario_stick(void);
/* Write what the fixture sets in psx_ram to path when the game applies it, for the emulator
 * (tools/emu/scenario.lua). */
void port_scenario_write_pokes(const char *path);
/* Write psx_ram to path at the start of that frame of the scenario's mode, counted from 1
 * (port_scenario_frame, port_mem.h). The program ends after the last one. Frames must rise;
 * returns -1 when they don't or there are too many. */
int port_scenario_ram_at(unsigned int frame, const char *path);
/* The frames the game has run since the scenario started. A mode that hangs while it loads has none. */
unsigned int port_scenario_frames(void);
extern unsigned int port_frames; /* the same since the program started, with a fixture or without */
/* The field's overlay is in memory: put the fixture's movie in its table. */
void port_scenario_field_landed(void);
/* The movie player has a picture decoded: log a hash of the start of its data, and where the sound is
 * (port/tools/movie_check.py). */
#define PORT_SCENARIO_PICTURE_BYTES 1024
void port_scenario_movie_picture(const void *data);

/* --- the SPU (port/sdk/spu.c) --------------------------------------------------------------------- */

/* Reset the emulated SPU and have it follow the sound driver's timer. Before the game starts. */
void port_spu_start(void);
/* The GPU commands PSY-Z should ignore, before the game starts (port/sdk/psyq.c). */
void port_gpu_start(void);
/* Where the game reads and writes the SPU register at that offset from 0x1F801C00. */
void *port_spu_reg(unsigned int offset);

/* A function with no C was called: ends the battle effect that called it, and doesn't return then
 * (port_effect_start, port_mem.h). Returns when no effect is running. */
void port_effect_missing(const char *name);

/* --- the sound in a WAV file (wav.c) -------------------------------------------------------------- */

/* Write what port_wav_write is given to a new file from now on. */
void port_wav_open(const char *path);
/* 44.1 kHz stereo, into the file if there is one. */
void port_wav_write(const int16_t *samples, unsigned int frames);
/* How many samples a channel are in the file. */
unsigned int port_wav_position(void);
/* Close the file before the program ends, once nothing mixes sound any more. */
void port_wav_close(void);

/* --- scripted runs (script.c) --------------------------------------------------------------------- */

/* Take one of the script's options, with the word after it when there is one (kept, not copied).
 * Returns how many words it used, 0 when it isn't one of them, or -1 when its value is wrong. */
int port_script_option(const char *name, const char *value);
/* Read a file with one option on each line. Stops the program when it can't. */
void port_script_load(const char *path);
/* A person plays: pad 1 is theirs again once a fixture has started. */
void port_script_player(void);
/* Whether there is anything to do at a vblank: an option above, or a fixture. */
int port_script_active(void);
/* Whether nobody plays, so that the run must go the same each time, however fast the platform is. */
int port_script_repeats(void);
/* What to do at each vblank: the platform calls it after the frame is shown and before the pads are
 * read (Psyz_SetVSyncCb). */
void port_script_vsync(void);
/* The vblank it is, counted as the options count them. */
unsigned int port_script_vblank(void);
/* Hold these buttons on pad 1, and nothing on pad 2, until the next vblank. */
void port_script_hold(unsigned int pressed);
/* The stylus as the program that plays the game has it (remote.c). */
void port_remote_touch(int *held, int *x, int *y);
/* The stylus as --touch has it, when the script has any. */
void port_script_touch(int *held, int *x, int *y);

/* --- the lower screen (touch.c) -------------------------------------------------------------------- */

/* 0: the PS1's one picture, on the upper screen, and the log on the lower one. Set before the game starts. */
extern int port_touch_on;
/* 1: a card of Triple Triad put on a square waits there to be placed. Set in the start menu, or by a fixture. */
extern int port_cards_confirm;

#define PORT_BOTTOM_W 320
#define PORT_BOTTOM_H 240
/* The game's menu is above this line, and the port's buttons below it. */
#define PORT_BOTTOM_STRIP 216
/* Triple Triad's picture has 8 lines more, and the first ones, with nothing in them, are left out. */
#define PORT_CARDS_ABOVE 8
enum {
    PORT_BUTTON_BACK,
    PORT_BUTTON_L,
    PORT_BUTTON_R,
    PORT_BUTTON_RULES,
    PORT_BUTTON_PLACE,
    PORT_BUTTON_ESCAPE,
    PORT_BUTTON_REMOVE,
    PORT_BUTTON_INFO,
    PORT_BUTTON_REPORT,
    PORT_BUTTON_SETS,
    PORT_BUTTON_EXTRAS,
    PORT_BUTTON_CLOSE,
    PORT_BUTTON_COUNT
};

/* What the platform shows there. */
typedef struct {
    int still;   /* the upper screen keeps the room the menu is opened from, dimmed */
    int menu;    /* the game's menu, and Back */
    int title;   /* the title's lines in a layer, while its picture is on the upper screen */
    int asks;    /* the question at a new game in the place of the title's lines, and Back */
    int sides;   /* the arrows that press L and R, where the menu uses those */
    int square;  /* or the button for what Square does there (PORT_SQUARE_REMOVE and so on, port_mem.h) */
    int cards;   /* the menu is a game of Triple Triad */
    int rules;   /* and it would show the rules: the button for them */
    int place;   /* and a card lies on a square, until it is placed: the button for that */
    int field;   /* the map of the room or of the world, on the whole screen, while no menu is open */
    int battle;  /* a battle's own windows, while no menu is open */
    int back;    /* and Back would close one of them */
    int escape;  /* and the party can be given orders, so it can try to escape: Escape, which is held */
    int pages;   /* and a list has more pages than are shown: the arrows, to turn them */
    int results; /* the menu is what a battle brought, where a tap goes on, without Back */
    int styled;  /* the game has drawn the buttons (port_bottom_strip) */
    int says;    /* what the port says about an autosave for a while: PORT_SAYS_FAILED or PORT_SAYS_SAVING */
    int report;  /* the report on the SeeD exam in a layer, in the place of the map or of the menu, and Back */
    int above;   /* the upper screen has the third layer over the room that it keeps */
    int log;     /* the log and the statistics in place of all that, and Close (port_touch_vsync) */
    int pressed; /* the button under the stylus, or -1 */
} PortBottom;
extern PortBottom port_bottom;

/* The strip in which the game has drawn that button as it is now, or NULL before the first menu. */
const unsigned short *port_bottom_strip(int button);
/* The same for what it says about an autosave, and where that is, or NULL while a map says it (port_map_says, port_mem.h). */
const unsigned short *port_bottom_said(int *x, int *width);
/* Whether it is there now. */
int port_button_shows(int button);
/* Where a button is in the strip: its left edge and its width. */
int port_bottom_button_x(int button, int *width);
/* The platform tells of the stylus after each vblank. It then draws port_bottom. */
void port_touch_vsync(int held, int x, int y);
/* How many vblanks it has told of, also when a person plays and there is no script to count them. */
extern unsigned int port_touch_vblanks;
/* Say that an autosave is being written. */
void port_touch_say_saving(void);
/* Say that an autosave couldn't be written. */
void port_touch_say_failed(void);
/* Whether the screen asks for Square, and what for, in place of what port_touch_square told. */
void port_touch_square_shows(int what);
/* That once, after a tap on its button. */
int port_touch_square_pressed(void);
/* L1 or R1 once after a tap on its arrow, else 0. */
int port_touch_side_pressed(void);
/* Whether a swipe that starts at that place of the menu's picture turns a page. */
int port_touch_can_swipe(int x, int y);
/* Where the menu's hand pointed last (touch_menu.c). */
void port_touch_last_hand(int *x, int *y);
/* Room for the card on the upper screen (port_upper_card, port_mem.h), or NULL when there is no such screen; and its
 * pixels are there. */
unsigned short *plat_upper_card(void);
void plat_upper_card_drawn(void);
/* The model that model.c has drawn, over the third layer, there: 0 is where it lets that through. NULL takes it away. */
void plat_upper_model(int x, int y, int w, int h, const unsigned short *pixels);
/* Another picture of a menu begins (port_model_show, port_mem.h). */
void port_model_frame(void);
/* The same for port_painting_show. */
void port_painting_frame(void);
/* port_layer_begin, port_layer_end and port_layer_again (port_mem.h). */
int plat_layer_begin(int layer, const void *from, const void *to);
void plat_layer_end(void);
void plat_layer_again(int layer);
/* port_layer_draw has drawn that list. It isn't needed any more, and may be changed. */
void plat_layer_drew(void *list);
/* Whether there is a lower screen, or a picture of one is wanted, so that a layer would be drawn. */
int plat_layer_there(void);
/* What the lower screen shows, 3 bytes for each pixel, for tests, or NULL. The host has no such screen and draws it for
 * this only, from the first call on. The caller frees it. */
unsigned char *plat_lower_picture(void);
/* The same for the picture between two of a battle's (smooth.c), and its size. The second is what a drawing area in that layer
 * has to be moved by. */
unsigned char *plat_between_picture(int *w, int *h);
int plat_between_x(void);
/* Puts the game's picture on the upper screen now, and not at the next VSync. The one in a layer can then be drawn at once, to
 * show at a later vblank by itself, whatever the game does meanwhile: 0, or -1 when that can't be. plat_forget_later ends that, and says how many vblanks
 * after its time it was there, or -1 if it never was. The host has no use for any of this, and says -1. */
int plat_present_now(void);
int plat_present_later(int layer, unsigned int vblank);
int plat_forget_later(void);
void plat_lower_always(void);
/* On the host: write the whole upper screen as the 3DS would show it, soft sides included (host/sides.c). The first takes what follows
 * --screens and returns -1 when that is wrong, the second is for each vblank. */
int plat_screens_open(const char *arg);
void plat_screens_vsync(void);
/* Another picture of a menu begins (port_upper_show, port_mem.h). */
void port_upper_frame(void);
/* What port_upper_tell told last. Returns how many, 0 without a layer. */
int port_upper_told(const int **words);
/* The same for the third layer, on the upper screen (port_upper_show, port_mem.h). It is black around it. */
unsigned char *plat_upper_picture(void);
/* The extra for the map of a room and of the world. */
extern int port_map_on;
/* Whether the map shows now. */
int port_map_shows(void);
/* Whether the title's lines show now. */
int port_title_shows(void);
/* Whether a battle's windows show now. */
int port_battle_shows(void);
/* The extra for the report on the SeeD exam, and whether that shows now. */
extern int port_exam_on;
int port_report_shows(void);
/* For tests: the points and the worth of each mark in it, the bonus, the penalty and the rank, 100 for one. Returns how many, 0 without it. */
int port_exam_told(const int **words);
/* Whether the lower screen shows that layer now. */
int port_layer_shows(int layer);
/* What port_battle_sight told last: count areas, or -1 without a battle. */
int port_battle_last_sight(int *kind, int *steady, const short **areas);
/* Have the map drawn from the beginning, for a platform that has lost it. */
void port_map_again(void);
/* Read the names of the places from the disc, before the game starts (places.c). */
void port_places_load(void);
/* The battle effect that plays, or 0 (load.c). */
int port_effect_number(void);
int port_effect_step(void); /* how many of its frames are done */

/* --- battles in widescreen (wide.c) ------------------------------------------------------------------ */

/* Whether the two pictures that the next one between is made from are 400 by 240. */
int port_wide_between(void);

/* Another part of the game is there, so there are no such pictures once a room begins, or a battle or the map draws its own. */
void port_wide_ends(void);
void port_wide_room(void);

/* On the host, with --wide-gaps: the log says where what is behind a scene ends before the wide picture does (host/wide_gaps.c).
 * With --wide-shift X,Y the battle's scene is moved by that. */
#ifdef __3DS__
#define port_wide_drew(words, off_x, off_y) ((void)0)
#define port_wide_gaps(w, h) ((void)0)
#else
extern int port_wide_gaps_on, port_wide_shift[2];
void port_wide_drew(const unsigned long *words, int off_x, int off_y);
void port_wide_gaps(int w, int h);
#endif

/* --- soft sides (sides.c) -------------------------------------------------------------------------- */

/* 1: the upper screen's black around the picture shows its edges, blurred. Set in the Extras page. */
extern int port_sides_on;
/* Before a vblank's picture goes on the screen. */
void port_sides_vsync(void);
/* The next picture is of another scene. */
void port_sides_cut(void);
/* How bright they are beside the picture and at the screen's edges, 255 for the picture's own; cut: they don't come from the
 * last ones. */
void plat_sides(int inner, int outer, int cut);
/* The one place that says which part of the 400 by 240 upper screen the picture covers. What it leaves free is what the sides fill. */
void plat_upper_area(int *x, int *y, int *w, int *h);

/* Whether a film plays, in a room or by itself. */
int port_sides_film_plays(void);

/* --- a net for black pictures (black.c) -------------------------------------------------------------- */

/* The upper screen's last picture: where in the video memory it comes from, its brightness (0 to 255), that of the sides, whether it was
 * kept from the screen, where the next one comes from, and what its frame took. Psyz3dsUpper in PSY-Z's video.h. */
typedef struct {
    int x, y, most, mean, sides, hidden, next_x, next_y, vertices, calls, flushes, commands;
    const void *pixels;
} PortUpper;

enum { PORT_BLACK_SLEEP, PORT_BLACK_HOME, PORT_BLACK_WIDE, PORT_BLACK_SMOOTH, PORT_BLACK_EVENTS };
extern int port_black_counts;
/* Before a vblank's picture goes on the screen. */
void port_black_vsync(void);
/* A room begins another picture. */
void port_black_room(int room);
/* Something happened that the log should tell of when pictures are black later. */
void port_black_event(int which);
/* The first returns -1, with only next_x and next_y set, when the last vblank left the screen as it was. The next ones keep the next picture from
 * the screen, say whether the video memory is black where it comes from (-1: can't tell), and lose pictures for a test (lose= in a fixture). */
int plat_upper_seen(PortUpper *out);
void plat_upper_hide(void);
int plat_upper_memory_black(void);
void plat_upper_lose(int how);

/* The menu opens or closes: the platform draws port_bottom before it shows another picture. */
void plat_bottom_changed(void);

/* --- another program playing (remote.c) ------------------------------------------------------------ */

/* The platform's link to it. read_line takes a line without its end, and returns -1 when there are no more. */
typedef struct {
    int (*read_line)(char *line, size_t size);
    void (*send)(const void *data, size_t size);
} PortRemote;

void port_remote_start(const PortRemote *with);
int port_remote_active(void);
/* What to do at each vblank, in place of port_script_vsync: that, and what the other program says. */
void port_remote_vsync(void);

/* --- captured frames (replay.c) ------------------------------------------------------------------- */

/* --replay: the captured frame to draw. The name is kept, not copied. */
void port_replay_open(const char *path);
int port_replay_active(void);
/* Draw it at every vblank, in place of the game. Doesn't return. */
void port_replay_run(void);

/* --- calls to functions the program doesn't have (stubs.s, port/tools/gen_stubs.py) ------------- */

/* Set by the platform: 1 to log a missing function once and return 0 from it, instead of
 * stopping. Only for finding the next missing function on a path (task C6). */
extern int port_missing_continue;

/* The game called a function with no C yet; a generated stub calls this with its name. */
uint32_t port_missing_call(const char *name);

#endif
