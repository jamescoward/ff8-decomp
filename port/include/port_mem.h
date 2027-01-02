/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The PS1's memory in the port (docs/port-design.md sections 2 to 4): main RAM is the 2 MiB
 * image psx_ram, 16 MiB aligned, and the scratchpad is psx_scratchpad. Both macros give an
 * integer, as the literal they replace was.
 */
#ifndef PORT_MEM_H
#define PORT_MEM_H

#define PSX_RAM_SIZE 0x200000u
#define PSX_SCRATCHPAD_SIZE 0x400u

extern unsigned char psx_ram[];
extern unsigned char psx_scratchpad[];

/* A main RAM address (0x80xxxxxx) in psx_ram. */
#define PSX_ADDR(addr) ((unsigned int)psx_ram + ((unsigned int)(addr) & (PSX_RAM_SIZE - 1)))

/* A scratchpad address in psx_scratchpad, or any other 0x1F80xxxx address through
 * port_hw_addr, which knows the device registers the port emulates and stops on the rest.
 * The offset is the address's low bits, not addr - 0x1F800000: gcc would fold the subtraction
 * into psx_scratchpad's relocation, and a .3dsx can't hold one that points below the program. */
unsigned int port_hw_addr(unsigned int addr);
#define PSX_HW(addr) ((unsigned int)(addr) - 0x1F800000u < PSX_SCRATCHPAD_SIZE \
    ? (unsigned int)psx_scratchpad + ((unsigned int)(addr) & (PSX_SCRATCHPAD_SIZE - 1)) : port_hw_addr(addr))

/* A pointer the original reads while it can be NULL: NULL reads the bottom of psx_ram, as the
 * PS1 reads low RAM. */
#define PSX_NZ(p) ({ __typeof__(p) port_nz_ = (p); port_nz_ == 0 ? (__typeof__(p))(void *)psx_ram : port_nz_; })

/* The game's loader has finished a read from the disc into dest, LZS-packed data unpacked, and is
 * about to call the read's callback: the runtime relocates an overlay it landed (port/runtime/load.c).
 * Called from src/cdread.c's cdClearStatusAndCallback, through port/config/patches.txt. */
void port_cd_read_done(void *dest);
/* Whether the read that the game's loader is about to start has to wait for the disc's worker. status, lba and
 * sectors are g_cdReadState's. Called from src/cdread.c's UpdateCdRead, through port/config/patches.txt. */
int port_cd_read_pending(int status, int lba, unsigned int sectors);
/* The game has copied what its last read to `from` brought to `to`, an overlay's load address. */
void port_overlay_copied(void *to, const void *from);
/* The game has unpacked that overlay to its load address from memory, not from the disc (src/main.c). */
void port_overlay_unpacked(const char *path);

/* The first count words at p came from a file on the disc that holds main RAM addresses, such as
 * the header of a field's data archive: make each one that still is one a pointer into psx_ram. */
void port_file_ptrs(void *p, unsigned int count);

/* Put the image of that disc of the game in the drive (port/runtime/disc.c). Returns 0 when the user has none.
 * The game's screen that asks for a disc calls it first, and doesn't show when there is one
 * (port/config/patches.txt). */
int port_disc_insert(int number);

/* The field overlay's tables of what is on the disc, which have another length on each (port/runtime/load.c):
 * the files of each field, the entry there of each field number, and the movies. */
extern void *port_field_files, *port_field_index, *port_field_movies;
extern unsigned int port_field_movie_count;
unsigned int port_field_size(int field); /* of the room's file that is read ahead */

/* A scenario fixture was read and the game hasn't reached it yet (port/runtime/scenario.c): the
 * runtime is pressing Cross to get through the intro and the title menu, which starts its hand on
 * NEW GAME for it (port/config/patches.txt). */
int port_scenario_waiting(void);

/* The effect overlay loaded at 0x801A0000, for the battle, which uses the function's own name for the
 * memory it loads into (port/config/patches.txt). */
void *port_func_801A0000(void *) __asm__("func_801A0000");

/* The battle is about to read an effect from the disc: the log gets a line with its number, the acting
 * entity (0 to 2 is the party, the enemies start at 3), and the action's command and ability. Returns the effect
 * to read, which a fixture's effect= can change. */
int port_effect_load(int effect, int entity, int command, int ability);

/* The battle starts the effect in memory by calling its first function, which returns its list of tasks,
 * NULL when there are none, and runs the list in every frame until it is empty. When there is no effect
 * the port knows, or one calls a function that has no C, the effect ends there: no list, and in *over
 * the 1 that some effects put in their argument at the end. The battle goes on without it. */
void *port_effect_start(void *(*entry)(void *), void *effect, unsigned char *over);
int port_effect_run(int (*run)(void *), void *list);
#define PORT_EFFECT(entry, effect) port_effect_start((void *(*)(void *))(entry), (effect), &(effect)->unk9)
/* How many records of an action come after its first, from their count, which is 255 when it hit nothing. */
#define PORT_ACTIONS_MORE(count) ((count) == 0xFF ? 0 : (count))
/* The battle starts another action. */
void port_effect_action(void);
/* The battle is about to do one of the action's hits: 1 when port_effect_hits has done it already. */
int port_effect_hit_done(const void *hit);
/* Do the next of the action's hits that an effect that ended too early (port_effect_cut) has left, with the
 * battle's own function. Returns 0 when there are none. */
extern int port_effect_cut;
int port_effect_hits(const void *action, void (*hit)(void *));
/* End the time for boosting a summon. Returns 1 until the battle has worked out the damage (bc_object21.c). */
int port_boost_open(void);
/* Bring in the monster that takes over from the action's, for the effects that do that at their end. Returns 0
 * (bc_object12.c). */
int port_effect_monster(void);
/* Take the character of a limit break out of the pose that the effect would have ended. Returns 0. */
int port_effect_pose(void);
/* The effect stopped at a function with no C, and the pictures that attacks share aren't read back yet. */
extern int port_effect_stopped;
/* Read them back, once the effect's own last read is over. Returns 1 until they are there. */
int port_effect_textures(void);
/* Whether the battle still has something to wait for: 0 after an effect that did it all. */
#define PORT_EFFECT_HITS()                                                                              \
    ((port_effect_stopped && port_effect_textures()) ||                                                 \
     (port_effect_cut && ((D_800F16A4->unk0[1] == 0xFE && port_boost_open()) ||                         \
                          port_effect_hits(D_800F16A4, (void (*)(void *))func_800BFE1C) || port_effect_monster() || \
                          port_effect_pose())))

/* A frame of the scenario's mode is about to start: called at the top of the mode's frame loop
 * (port/config/patches.txt), so the runtime can count the game's frames, which the PS1 and the port
 * reach after different numbers of vblanks (docs/port-plan.md task C8). */
void port_scenario_frame(void);

/* The menu on the lower screen of the 3DS (port/runtime/touch.c). The field and the world map call the first when
 * they are about to fade out for a menu, RunMenu (0x8003646C) the second when it opens one, and the third when it is
 * closed again. Behind the title there is nothing, so the upper screen has its picture (port_title.h). */
void port_menu_coming(void);
void port_menu_open(int behind);
void port_menu_close(void);
/* The title menu says for each picture whether it is the title itself that shows, or what opens from it, before it draws that.
 * Returns 1 when it has just come. The second says that its lines are on the lower screen, not in the PS1's picture. */
int port_title_now(int title);
int port_title_below(void);
/* The question at a new game is there, or gone: Back is below it. */
void port_touch_ask(int on);
/* The stylus on the game's menu, once for each picture: where it is, in the game's own pixels, and whether it is held
 * there or was just lifted. */
enum { PORT_TOUCH_NONE, PORT_TOUCH_HELD, PORT_TOUCH_TAP };
int port_touch_picture(int *x, int *y);
/* libetc's PADRup (Triangle) once after a tap on the Back button, else 0. */
int port_touch_back(void);
/* That, or PADRdown (Cross) once after a tap on the menu's picture. */
int port_touch_lesson(void);
/* The stylus has gone to the left (below 0) or the right, from there. Once for each time it is held. */
int port_touch_swipe(int *x, int *y);

/* Touch in all the menu's screens (port/runtime/touch_menu.c). func_801F1584 calls the first once for each picture,
 * with the buttons it has read. The others tell it what the screens do: where the hand points or, parked, where it
 * was left; the cursor that moves among rows, or among labels with a bit for each that can be chosen (both return
 * where it is to be); how far each label is from the first, and the end of the last; where the
 * hand is for each choice when they are neither; a window, and whether it has pages; how far apart the hand's columns and rows are, where they are
 * no plain list; that left and right turn pages, with arrows at the sides of the screen; that a
 * number is being chosen; how many values left and right give the hand's row, the one it has, and how far from the hand the first
 * and the last are; and that the screen has asked port_touch_picture itself. */
void port_touch_menu_frame(unsigned short *repeat, unsigned short *fresh);
void port_touch_hand(int x, int y, int parked);
int port_touch_row(int count, int at);
int port_touch_label(int mask, int at);
void port_touch_labels(const short *x, int count);
void port_touch_place(int choice, int x, int y);
void port_touch_window(int x, int y, int w, int h, int pages);
void port_touch_cells(int column, int row);
void port_touch_side_arrows(void);
void port_touch_number(void);
void port_touch_values(int count, int at, int first, int last);
void port_touch_claim(void);
/* A part of the picture that the screen looks after itself, with a number for it, once for each picture; and which of those of the last
 * picture the stylus is on now, or -1, and whether it is held there or was just lifted. */
void port_touch_area(int number, int x, int y, int w, int h);
int port_touch_area_hit(int *touch);
/* A screen asks whether L is pressed, so L and R do something there: the arrows for them show. Returns buttons. */
int port_touch_sides(int buttons);
/* The same where they bring another member of the party or another Guardian Force, as a swipe then does too. */
int port_touch_members(int buttons);
/* A screen would do that on Square: its button shows, beside Back. Returns PADRleft (Square) once after a tap on it, else 0. */
enum { PORT_SQUARE_NOTHING, PORT_SQUARE_REMOVE, PORT_SQUARE_INFO, PORT_SQUARE_REPORT, PORT_SQUARE_SETS, PORT_SQUARE_EXTRAS };
int port_touch_square(int what);
/* Whether Triangle comes from the Back button in this picture, for a screen that has another button for that. */
int port_touch_went_back(void);

/* Triple Triad on the lower screen (port_touch_cards.h). tripleTriadMainLoop calls the first when a game
 * begins, and port_menu_close when it is over; readPads calls the second once for each picture, with the buttons held. */
void port_cards_open(void);
void port_touch_cards(int buttons);
/* The button that the stylus presses in this picture of a game, in libetc's PAD* bits, or 0; and what sets it. */
int port_touch_button(void);
void port_touch_press(int button);
/* Whether the stylus is held since it came down on the picture, wherever it is now, and where that is. */
int port_touch_down(int *x, int *y);
/* The chosen card, large, on the upper screen. flipBuffers calls the first while nothing is drawn yet, to draw one
 * that is new where the next picture will be. port_upper_card has room for its pixels, or is NULL when nobody shows
 * them, and port_upper_card_drawn shows them. */
void port_touch_card_picture(void);
enum { PORT_UPPER_CARD = 192 }; /* its width and height */
unsigned short *port_upper_card(void);
void port_upper_card_drawn(void);
/* The game waits for any button in this picture. Returns 0. The second says whether it did since the last call. */
int port_touch_waits(void);
int port_touch_anywhere(void);
/* PADRright (Circle) once after a tap on the button Rules, else 0. */
int port_touch_rules(void);
/* Whether a card that is put on a square waits there for a second tap, or for the button Place, which this one tells of once. */
int port_touch_confirm(void);
int port_touch_place_pressed(void);
/* Whether a swipe turns pages now, and whether the buttons for the rules and for placing a card show. */
void port_touch_cards_can(int turn, int rules, int place);

/* Two pictures over the lower screen, for what the game's own functions draw there (3ds/bottom.c). Between the first and
 * port_layer_end, a layer takes the packets at from and up to to out of the display lists that are drawn, or, with NULL,
 * everything that port_layer_draw draws. It is only drawn when that isn't what it shows already. port_layer_begin returns
 * -1 when there is no lower screen: then everything stays in the PS1's picture. port_layer_again has a layer drawn the
 * next time in any case, for when a texture has changed. */
enum { PORT_LAYER_STILL, PORT_LAYER_MOVING, PORT_LAYER_UPPER, PORT_LAYER_BETWEEN, PORT_LAYER_COUNT };
int port_layer_begin(int layer, const void *from, const void *to);
void port_layer_draw(void *list);
void port_layer_end(void);
void port_layer_again(int layer);
/* The third layer is for the upper screen, over the dimmed room while a menu is open: so large, and in its middle. port_upper_shows
 * says whether there is such a screen, with a menu. port_upper_show is called for each picture in which the layer is to be there, and
 * returns whether it was already: when it isn't called any more, it goes. */
enum { PORT_UPPER_W = 400, PORT_UPPER_H = 224 };
int port_upper_shows(void);
int port_upper_show(void);
/* For tests: the numbers that the layer was drawn from last, which stay there (port/tools/play.py). */
void port_upper_tell(const int *words, int count);
/* A character as in a battle, over the third layer (port/runtime/model.c): the game's number of the character, of the clothes and of the
 * weapon, counted from the character's first; where, on that layer, at most so large; and how bright, 0x1000 at most. Once for each
 * picture in which the model is to be there. Returns 0 while it is still being read, and -1 when there is none. */
enum { PORT_MODEL_W = 192, PORT_MODEL_H = 224 };
int port_model_show(int character, int variant, int weapon, int x, int y, int w, int h, int brightness);
/* Which step of its animation it shows, for tests. */
int port_model_step(void);

/* Smoother battles: a picture between each two of the game's (port/runtime/smooth.c, port_smooth.h). Before each model that the
 * battle draws, port_smooth_model gets its joints, which it changes when the model is to be drawn again for the picture
 * between, into the table and the memory that again says. port_smooth_model_done puts them back, and
 * port_smooth_model_drawn hears where the game's own packets are. port_smooth_shadow hears the same of a fighter's shadow, and
 * where the fighter is. While port_smooth_catches is set, port_smooth_catch hears of each point or three that the GTE has put on
 * the screen. func_800C675C calls port_smooth_picture when a picture's list has been drawn, with the corner of its drawing area
 * in the video memory, its drawing offset, and the camera of the next one, and func_800D0608 port_smooth_flipped when it shows a picture, for so
 * many vblanks. port_smooth_over gets the list that the battle draws over its picture at each vblank, and port_smooth_timed whether that has a
 * move that is timed, or the pause. port_smooth_vsync draws the picture between when its time has come, into the fourth layer, and
 * port_smooth_shows says whether that belongs on the screen now. func_800C675C calls port_smooth_waited once the last picture is
 * shown, before it works on the next: on the 3DS that is when it gets to the screen, and the picture between is then drawn as soon
 * as it can be and shows by itself at its time. */
typedef struct {
    const void *skeleton, *parts;
    void *joints; /* a MATRIX every stride bytes */
    int stride, count;
    int entry; /* of the picture's ordering table */
} PortSmoothCall;
typedef struct {
    int index, catches;
    unsigned int began; /* when, in microseconds */
    void *ot;
    void *packets, *end;
} PortSmoothAgain;
enum { PORT_BETWEEN_W = 320, PORT_BETWEEN_H = 216 };
/* The directions of the d-pad that only the stick gives (port/runtime/stick.c). */
extern unsigned int port_stick_dpad;
extern int port_smooth_on, port_smooth_catches;
int port_smooth_model(const PortSmoothCall *call, PortSmoothAgain *again);
void port_smooth_model_done(const PortSmoothCall *call, const PortSmoothAgain *again, void *end);
void port_smooth_model_drawn(const PortSmoothAgain *again, const void *from, const void *to);
int port_smooth_shadow_begin(void);
void port_smooth_shadow(int fighter, const int *at, const void *from, const void *to, int catches);
void port_smooth_catch(int points);
void port_smooth_picture(const void *table, const short *corner, const short *offset, const void *view);
void port_smooth_flipped(int vblanks);
void port_smooth_over(const void *table, int x, int y);
void port_smooth_timed(int on);
void port_smooth_waited(void);
void port_smooth_vsync(void);
int port_smooth_shows(void);

/* Battles in widescreen (port/runtime/wide.c): the battle begins to draw the one of its two pictures that is at this place in the video
 * memory, and the camera is where the matrix says for the next. port_wide_fighter hears where a fighter's shadow is. The game leaves out what is wholly outside of its picture. That
 * is so many pixels further out, on either side and above and below, or 0. */
extern int port_wide_on, port_wide_beside, port_wide_above;
#define PORT_PAST(v, last, further) /* v is past the last pixel; the PS1's code counts what is below 0 too when v has no sign */ \
    ((__typeof__(v))-1 > 0 ? (unsigned short)((v) + (further)) > (last) + 2 * (further) : (v) > (last) + (further))
#define PORT_WITHIN(v, size, further) ((unsigned short)((v) + (further)) < (size) + 2 * (further)) /* v is one of the picture's columns or lines */
void port_wide_begin(int x, int y, const void *view);
void port_wide_world(int x, int y, int h);
void port_wide_swirl(int kept);
void port_wide_fighter(int fighter, const int *at);

/* The room's map on the lower screen (port_field_map.h, touch.c). The field's loop calls the first once for each
 * picture, with whether the player can walk, and whether there is no room to show, as in a movie. It returns 1 when
 * the map is to be drawn, and sets again when that means all of it. The loop calls the second when it is over, with
 * whether another room follows. port_map_says is what a map has to say about an autosave now. The place's name is in the
 * game's letters. */
int port_field_shown(int room, int walks, int no_room, int stays, int *again);
void port_field_left(int room_follows);
enum { PORT_SAYS_NOTHING, PORT_SAYS_FAILED, PORT_SAYS_SAVING };
int port_map_says(void);
extern int port_map_show_exits;
/* The extra that puts the best spells for a stat first in the junction menu (port_junction.h). */
extern int port_junction_sorted;
/* The extra with sets of junctions to keep and put on anyone (port_junction_sets.h, port/runtime/junction_sets.c): the character's number,
 * a bit for each Guardian Force, the commands and abilities, and the spell for each stat with how many there were of it. There are
 * always PORT_SETS of them, in the data folder and never in a save. port_sets_write keeps what is in them now. */
enum { PORT_SETS = 8, PORT_SET_SPELLS = 19 };
typedef struct {
    unsigned char used, character;
    unsigned short gfs;
    unsigned char commands[4], abilities[4]; /* the last command isn't used */
    unsigned char spells[PORT_SET_SPELLS], counts[PORT_SET_SPELLS];
} PortJunctionSet;
extern int port_sets_on;
PortJunctionSet *port_sets_kept(void);
void port_sets_write(void);
void port_set_clear(PortJunctionSet *set);

/* The report on the SeeD exam (port_exam.h draws it, port/runtime/exam.c). What was marked, all from the scripts' variables:
 * seconds left when the party was back at the shore, seconds to spare in the Fire Cavern, enemies beaten and battles fled from in
 * Dollet, and what was deducted there; and when that was, by the play time and the steps. */
enum { PORT_EXAM_ROBOT = 1, PORT_EXAM_PUB = 2, PORT_EXAM_CLIFF = 4, PORT_EXAM_GUNBLADE = 8 };
typedef struct {
    int left, spare, beaten, fled, deducted, flags;
    int seconds, steps;
} PortExam;
/* For each mark, the points out of 100 that the game shows, and what it adds to the rank, where 100 are one rank. */
enum { PORT_EXAM_MARKS = 5 };
typedef struct {
    char what[96];
    int points, worth;
} PortExamMark;
typedef struct {
    PortExamMark marks[PORT_EXAM_MARKS]; /* in the order in which the game shows them, not in which it adds them */
    int start, robot, gunblade, total;
} PortExamReport;
void port_exam_marks(const PortExam *exam, PortExamReport *report);
/* Once for each picture of the field, with whether the room shows a message. NEW: the report is to be drawn. SHOWS: it is there, and no map. */
enum { PORT_EXAM_NONE, PORT_EXAM_SHOWS, PORT_EXAM_NEW };
int port_exam_field(int room, int result, int no_room, const PortExam *exam);
/* Whether the exam is over for the game that is played, by how far its story is. When its values are no longer the exam's, exam
 * becomes what was kept of them. */
int port_exam_past(PortExam *exam, int story);
/* Whether the report is still to come, in the scenes before the result: a map shows all the time until then. */
int port_exam_awaited(int story);
/* The game goes to another room, where the report doesn't belong any more. */
void port_exam_room(int room);
/* In the main menu, the report takes the place of the menu's picture. */
void port_report_open(const PortExam *exam);
void port_report_close(void);
int port_report_there(void);
/* Whether what is in the layers has to be drawn again, since this was asked last. */
int port_map_lost(void);

/* The extras (port/runtime/extras.c), for their page in Config (port_extras.h). Whether it can be opened; the switches, by
 * number: a name, a line of help, and whether one is on; whether all are as in the original (0), as Enhanced has them (1) or
 * neither (-1); and that the page is left, so that the settings are written when they have changed. */
int port_extras_there(void);
int port_extras_count(void);
const char *port_extras_name(int i);
const char *port_extras_help(int i);
const char *port_extras_all_help(void);
int port_extras_on(int i);
void port_extras_set(int i, int on);
int port_extras_all(void);
void port_extras_set_all(int enhanced);
void port_extras_keep(void);
/* The extra that keeps random encounters away, as the game's own ability does. */
extern int port_no_encounters;
/* The question at a new game (port_title.h): whether it is asked, which is only when a person plays, which of the two the
 * player chose last, 1 for Enhanced, and the answer. The same as last time leaves switches alone that were set by hand. */
int port_extras_asks(void);
int port_extras_chosen(void);
void port_extras_answer(int enhanced);
/* Three times the speed (port/runtime/speed.c). A room, the world map and a battle say for each of their pictures or vblanks whether they
 * keep their own pace now; for a room that is also where the player can't walk for longer than a door takes, and for a battle while a
 * monster speaks, which port_speed_speech tells of, until the window has come and gone. port_speed_draws is asked before a picture is drawn, with
 * its drawing area (a RECT) and its list, which may change something in the video memory for longer (NULL: it doesn't), and port_speed_shows before one is shown, with its DISPENV: when they say 0 that is left out. port_speed_drew and
 * port_speed_held repeat what they said last. port_speed_settle makes the two places that the game draws in the same again, for who fades
 * or keeps them. port_speed_third is 1 in each third vblank, or in all of them at the normal speed. */
enum { PORT_SPEED = 3 };
void port_speed_room(int walks, int no_room, int own_pace);
void port_speed_world(int own_pace);
void port_speed_battle(int own_pace, int window);
void port_speed_speech(void);
void port_speed_pictures_begin(void);
int port_speed_draws(const short *clip, const void *list);
int port_speed_drew(void);
int port_speed_shows(const void *env);
int port_speed_held(void);
void port_speed_settle(void);
int port_speed_third(void);
/* What the button on the lower screen is for now: there is none, or the speed is normal, or three times that. */
enum { PORT_SPEED_NO_BUTTON, PORT_SPEED_NORMAL, PORT_SPEED_FAST };
int port_speed_button(void);
/* A text of the port's in the game's code for letters: letters, digits, spaces and , . ? : + - ( ) and the apostrophe. Returns to. */
unsigned char *port_letters(unsigned char *to, const char *from);
unsigned char *port_place_name(int place);

/* The memory for the lists that both this map and the world's are drawn from. There is only one for the two, since all of
 * port_list_memory's is 32 KiB. */
enum { PORT_MAP_LIST_SIZE = 0x1000 };
void *port_map_list_memory(void);

/* The world's map there (port_world_map.h, touch_world.c). WorldMain calls the first once for each picture, with whether
 * the map is there now. It returns 1 when the map is to be drawn, and sets again when that means all of it. The second is for when the loop is over. The third says that the lower screen has the map, so that
 * the upper one needs no globe. The last two are for SELECT, which goes from one of the game's own maps to the next: from
 * which one it goes on, and which one there is afterwards. */
int port_world_shown(int shows, int *again);
void port_world_left(int menu_follows);
int port_world_below(void);
int port_world_select(int map);
int port_world_selected(int map);

/* The buttons below the menu, which the game draws (port_touch_strip.h) into rows of this size. The first returns them, or
 * NULL when nobody needs them, and where their pixels go. The second says that those are there. */
enum { PORT_STRIP_W = 320, PORT_STRIP_H = 24, PORT_STRIP_ROWS = 9 };
typedef struct {
    int row, x, y, w, h;
    const char *text;
    int brightness; /* 0x1000 is the menu's own */
    int yellow;     /* the letters, not white */
} PortStripButton;
const PortStripButton *port_strip_buttons(int *count, unsigned short **pixels);
void port_strip_drawn(void);

/* The field is about to show a picture of this room: the log gets each room the player comes to. */
void port_field_room(int room);

/* A frame of a film is about to show, with these flags (MOVIE_FRAME_* in src/movie/movie.c), and the film has ended: soft sides
 * (port/runtime/sides.c) stay with one that plays in a room. */
void port_sides_film(int flags);
void port_sides_film_ends(void);
/* The room has been drawn. */
void port_sides_room(void);

/* Memory in psx_ram for a display list that the game builds on its stack (patches in
 * port/config/patches.txt). *kept is NULL before the first call, and holds the memory after it. */
void *port_list_memory(void **kept, unsigned int size);

/* What a random sequence of the game's own starts from: the fixture's seed= in a scenario that has
 * one, else value, the game's (port/config/patches.txt). */
int port_scenario_seed(int value);

/* Whether the battle's stage may show while the battle uses this one of its two display buffers.
 * It swaps them in every frame it spends loading, and the PS1 and the port spend different
 * numbers: a fixture's buffer= has the port wait a frame longer when it is on the other one, so
 * that both show the stage from the same buffer (port/config/patches.txt). */
int port_scenario_buffer(int buffer);

/* A read of the battle's has ended: sets *done, which the battle waits on, to value. A fixture's reads=
 * holds it until the frame in which a PS1 has the file (port/config/patches.txt). */
void port_scenario_read_done(int *done, int value);

#endif
