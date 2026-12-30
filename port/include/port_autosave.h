/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What an autosave holds, and how the game and port/runtime/autosave.c hand it to each other. The build includes this in
 * its copies of the files that port/config/patches.txt names. The runtime writes the files.
 *
 * A save of the game's own is all of g_gameState, which has the story, the party, what it owns, the script's variables and
 * a countdown that is running, and where the player stands. It doesn't have the music, the sounds that are loaded, or
 * where the player came from, which some scripts ask for. Those are beside it here.
 */
#ifndef PORT_AUTOSAVE_H
#define PORT_AUTOSAVE_H

enum { PORT_AUTOSAVES = 3 };
#define PORT_AUTOSAVE_GAME_SIZE 0x13A4 /* SaveData in src/menu/menusav/menusav.c */

typedef struct {
    int room;
    int from;    /* the mode before it: a room, or the world map */
    int music;   /* the piece that plays, or -1 */
    int second;  /* the one that plays beside it, or -1 */
    int next;    /* the one that a script has loaded and not started, or -1 */
    int effects; /* the sounds that a script has loaded, or -1 */
    unsigned char game[PORT_AUTOSAVE_GAME_SIZE];
} PortAutosave;

/* The field's loop begins a room: the player has come through a door, or is back in it from a battle or a menu, or the game
 * has just started. Returns where to put what is saved, or NULL when nothing is. */
enum { PORT_AUTOSAVE_THROUGH, PORT_AUTOSAVE_BACK, PORT_AUTOSAVE_STARTED };
PortAutosave *port_autosave_door(int room, int how);
/* What it took at the door isn't to be saved. */
void port_autosave_not_here(void);
/* Once for each picture, with whether the player can walk. Returns what was taken at the door when it is time to write it,
 * which port_autosave_write does. seconds is the play time. */
PortAutosave *port_autosave_free(int walks);
void port_autosave_write(unsigned int seconds);

/* The title menu. The first reads the files and returns how many can be loaded, the newest first. */
int port_autosave_list(void);
const PortAutosave *port_autosave_listed(int i);
/* The list is on the screen, until the title comes back or a room begins. Meanwhile the second gives the start of the save in
 * each of its rows, and NULL otherwise. The list of a memory card has these in the game's memory, where the menu loads its
 * pictures while it closes. */
void port_autosave_show(int on);
void *port_autosave_header(int row);
void port_autosave_load(int i);
/* The one whose room the field is entering now, or NULL. */
const PortAutosave *port_autosave_entering(void);
/* The game is over: the title menu comes at once, with its hand on the autosaves, when there are any. */
void port_autosave_defeat(void);
int port_autosave_after_defeat(void);
void port_autosave_title_came(void);
/* The game has saved on a memory card; and whether the newest autosave is newer than that. */
void port_autosave_card_saved(void);
int port_autosave_newer(void);

#endif
