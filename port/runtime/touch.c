/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The lower screen's touch (docs/touch-ui-research.md): what the stylus does with the port's own buttons at the
 * foot of the screen, and with the game's picture above them, which the game asks for itself
 * (port_touch_picture and port_touch_back, port_mem.h). Also when the room's map shows (port_field_map.h). The platform
 * draws the screen (3ds/bottom.c).
 *
 * A tap counts when the stylus is lifted where it still is on the same thing.
 */
#include <stdlib.h>

#include <psyz/input.h>

#include "runtime.h"

/* A tap that the game hasn't asked for after so many vblanks is forgotten: the menu was busy, and may show something
 * else by now. */
#define STALE 10

int port_touch_on = 1;
int port_cards_confirm;
int port_junction_sorted;
PortBottom port_bottom;

enum { NOTHING, PICTURE, BUTTONS }; /* then the button's number */

/* The game's menu picture is 384 by 216, and the lower screen shows it 320 by 216. So is what shows of Triple Triad's. */
#define PICTURE_W 384

/* What buttons on the strip stand for in a battle: Triangle, and the d-pad's left and right. */
static const unsigned short orders[PORT_BUTTON_COUNT] = {
    [PORT_BUTTON_BACK] = 0x0010, [PORT_BUTTON_L] = 0x8000, [PORT_BUTTON_R] = 0x2000};

static int title_came;
static int square; /* the button for what Square does was touched */
static int down, began, at_x, at_y;
static int from_x, from_y;
static int tapped, tap_age, back, side, swiped;

static int order, order_age; /* one of orders was, in a battle */

static int cards_turn, cards_waits, rules, place, button; /* in Triple Triad */

/* So many pixels to one side, and at most half as many up or down, turn a page. */
#define SWIPE 48

int port_bottom_button_x(int button, int *width) {
    static const short place[PORT_BUTTON_COUNT][2] = {
        {4, 96}, {108, 44}, {160, 44}, {108, 96}, {208, 52}, {208, 52}, {108, 96}, {108, 96}, {108, 96}, {208, 52}, {208, 52}, {264, 52}, {264, 52}};
    *width = place[button][1];
    return place[button][0];
}

/* What the game draws for them. The arrows are the platform's, since the game's letters have none that fit.
 * Close is there while the log is. */
#define BRIGHT 0x1000
#define PRESSED 0x1400
enum { FAILED_X = 104, FAILED_W = 156, SAVING_X = 108, SAVING_W = 80 };
static const PortStripButton strip_buttons[] = {
    {0, 4, 1, 96, 22, "Back", BRIGHT, 0},   {0, 108, 1, 44, 22, "", BRIGHT, 0},
    {0, 160, 1, 44, 22, "", BRIGHT, 0},
    {1, 4, 1, 96, 22, "Back", PRESSED, 1},  {1, 108, 1, 44, 22, "", PRESSED, 1},
    {1, 160, 1, 44, 22, "", PRESSED, 1},
    {0, 208, 1, 52, 22, "Sets", BRIGHT, 0},  {1, 208, 1, 52, 22, "Sets", PRESSED, 1},
    {2, 108, 1, 96, 22, "Remove", BRIGHT, 0}, {3, 108, 1, 96, 22, "Remove", PRESSED, 1},
    {7, 4, 1, 96, 22, "Info", BRIGHT, 0},   {8, 4, 1, 96, 22, "Info", PRESSED, 1},
    {2, 264, 4, 52, 18, "Close", BRIGHT, 0}, {3, 264, 4, 52, 18, "Close", PRESSED, 1},
    {2, 4, 1, 96, 22, "Report", BRIGHT, 0}, {3, 4, 1, 96, 22, "Report", PRESSED, 1},
    {4, 108, 1, 96, 22, "Rules", BRIGHT, 0}, {5, 108, 1, 96, 22, "Rules", PRESSED, 1},
    {4, 208, 1, 52, 22, "Place", BRIGHT, 0}, {5, 208, 1, 52, 22, "Place", PRESSED, 1},
    {6, 208, 1, 52, 22, "Escape", BRIGHT, 0}, {7, 208, 1, 52, 22, "Escape", PRESSED, 1},
    {2, 208, 1, 52, 22, "Extras", BRIGHT, 0}, {3, 208, 1, 52, 22, "Extras", PRESSED, 1},
    {0, 264, 1, 52, 22, "1x", BRIGHT, 0},   {1, 264, 1, 52, 22, "3x", PRESSED, 1},
    {8, FAILED_X, 1, FAILED_W, 22, "Autosave failed", BRIGHT, 1},
    {6, SAVING_X, 1, SAVING_W, 22, "Saving...", BRIGHT, 0},
};
#define PORT_INFO_AT 104 /* these two are drawn so far to the left of their place */
static unsigned short strip_pixels[PORT_STRIP_ROWS * PORT_STRIP_H * PORT_STRIP_W];

const PortStripButton *port_strip_buttons(int *count, unsigned short **pixels) {
    *count = sizeof strip_buttons / sizeof *strip_buttons;
    *pixels = strip_pixels;
    return port_touch_on && !port_bottom.styled ? strip_buttons : NULL;
}

void port_strip_drawn(void) {
    port_bottom.styled = 1;
    plat_bottom_changed();
}

const unsigned short *port_bottom_strip(int button) {
    const int others = button == PORT_BUTTON_RULES || button == PORT_BUTTON_PLACE;
    const int row = (button == PORT_BUTTON_INFO                           ? 7
                     : button == PORT_BUTTON_ESCAPE                       ? 6
                     : others                                             ? 4
                     : button == PORT_BUTTON_CLOSE || button == PORT_BUTTON_REMOVE || button == PORT_BUTTON_REPORT || button == PORT_BUTTON_EXTRAS ? 2
                                                                          : 0) +
                    (button == PORT_BUTTON_SPEED ? port_bottom.speed == PORT_SPEED_FAST : port_bottom.pressed == button);
    if ((button == PORT_BUTTON_INFO || button == PORT_BUTTON_REPORT) && port_bottom.styled) {
        return strip_pixels + row * PORT_STRIP_H * PORT_STRIP_W - PORT_INFO_AT;
    }
    return port_bottom.styled ? strip_pixels + row * PORT_STRIP_H * PORT_STRIP_W : NULL;
}

const unsigned short *port_bottom_said(int *x, int *width) {
    const int failed = port_bottom.says == PORT_SAYS_FAILED;
    *x = failed ? FAILED_X : SAVING_X;
    *width = failed ? FAILED_W : SAVING_W;
    return port_bottom.styled && port_bottom.says && !port_map_shows() ? strip_pixels + (failed ? 8 : 6) * PORT_STRIP_H * PORT_STRIP_W : NULL;
}

/* For ten seconds in which the map shows. */
#define SAYS 600
#define SAVING 60 /* a second, in vblanks */
static int says, saving;
static unsigned int saving_from;

void port_touch_say_failed(void) {
    says = SAYS;
    saving = 0;
}

void port_touch_say_saving(void) {
    saving = port_extras_there(); /* not in a scripted run */
    saving_from = port_touch_vblanks;
}

int port_button_shows(int button) {
    if (button == PORT_BUTTON_CLOSE) {
        return port_bottom.log;
    }
    if (button == PORT_BUTTON_SPEED) {
        return port_bottom.speed != PORT_SPEED_NO_BUTTON;
    }
    if (port_report_shows()) {
        return button == PORT_BUTTON_BACK;
    }
    if (port_title_shows()) {
        return button == PORT_BUTTON_BACK && port_bottom.asks;
    }
    if (port_battle_shows()) {
        return button == PORT_BUTTON_BACK     ? port_bottom.back
               : button == PORT_BUTTON_ESCAPE ? port_bottom.escape
               : button == PORT_BUTTON_L || button == PORT_BUTTON_R ? port_bottom.pages
                                              : 0;
    }
    if (button == PORT_BUTTON_ESCAPE || port_bottom.results) {
        return 0;
    }
    if (button == PORT_BUTTON_REMOVE || button == PORT_BUTTON_INFO || button == PORT_BUTTON_REPORT || button == PORT_BUTTON_SETS ||
        button == PORT_BUTTON_EXTRAS) {
        return port_bottom.menu && !port_bottom.log &&
               port_bottom.square == (button == PORT_BUTTON_REMOVE ? PORT_SQUARE_REMOVE
                                      : button == PORT_BUTTON_INFO ? PORT_SQUARE_INFO
                                      : button == PORT_BUTTON_SETS ? PORT_SQUARE_SETS
                                      : button == PORT_BUTTON_EXTRAS ? PORT_SQUARE_EXTRAS
                                                                   : PORT_SQUARE_REPORT);
    }
    return port_bottom.menu && !port_bottom.log &&
           (button == PORT_BUTTON_BACK || (button == PORT_BUTTON_RULES   ? port_bottom.rules
                                         : button == PORT_BUTTON_PLACE ? port_bottom.place
                                                                       : port_bottom.sides));
}

static int find(int x, int y) {
    int i;
    if (y < PORT_BOTTOM_STRIP) {
        return (port_bottom.menu || port_bottom.title || port_bottom.battle) && !port_bottom.log ? PICTURE : NOTHING;
    }
    for (i = 0; i < PORT_BUTTON_COUNT; i++) {
        int width, left = port_bottom_button_x(i, &width);
        if (port_button_shows(i) && x >= left && x < left + width) {
            return BUTTONS + i;
        }
    }
    return NOTHING;
}

static int can_swipe(void) {
    return port_bottom.battle && !port_bottom.menu ? 0 /* the battle sees to that itself */
           : port_bottom.cards                     ? cards_turn
                                                   : port_touch_can_swipe(from_x * PICTURE_W / PORT_BOTTOM_W, from_y);
}

unsigned int port_touch_vblanks;

/* L, R and SELECT, held for half a second, open the log and close it. Nothing else uses these three together: the PS1's reset needs
 * L2, R2 and START too, and Luma3DS's own menu is L, down and SELECT. The game gets no SELECT meanwhile, and none of the three
 * after that until all are let go. */
static void log_buttons(void) {
    enum { SELECT = 0x0100, SIDES = 0x000C, OTHERS = 0x0803, HOLD = 30 };
    static int since, used;
    char frame[PSYZ_PAD_BUF_LEN];
    unsigned int pressed, kept;
    Psyz_PadsGet(0, frame, sizeof frame);
    pressed = frame[0] ? 0 : ~((unsigned char)frame[2] << 8 | (unsigned char)frame[3]) & 0xFFFF;
    kept = pressed;
    used = used && pressed & (SELECT | SIDES);
    if (used) {
        kept &= ~(SELECT | SIDES);
    } else if ((pressed & SIDES) == SIDES && !(pressed & OTHERS)) {
        kept &= ~SELECT;
        since = pressed & SELECT ? since + 1 : 0;
        if (since == HOLD) {
            used = 1;
            since = 0;
            port_bottom.log = !port_bottom.log;
            port_log("touch: the log %s\n", port_bottom.log ? "opens" : "closes");
        }
    } else {
        since = 0;
    }
    if (kept != pressed) {
        frame[2] = (char)~(kept >> 8);
        frame[3] = (char)~kept;
        Psyz_PadsSet(0, frame, sizeof frame);
    }
}

void port_touch_vsync(int held, int x, int y) {
    static const char *const names[PORT_BUTTON_COUNT] = {"Back", "L", "R", "Rules", "Place", "Escape", "Remove", "Info", "Report", "Sets", "Extras", "Close", "Speed"};
    int target;
    port_touch_vblanks++;
    if (!port_touch_on) {
        return;
    }
    log_buttons();
    port_script_touch(&held, &x, &y);
    port_remote_touch(&held, &x, &y);
    if (tapped && ++tap_age > STALE) {
        tapped = 0;
    }
    if (order && ++order_age > STALE) {
        order = 0;
    }
    if (held) {
        at_x = x;
        at_y = y;
        if (!down) {
            began = find(x, y);
            from_x = x;
            from_y = y;
        }
        if (began == PICTURE && abs(x - from_x) >= SWIPE && abs(y - from_y) <= abs(x - from_x) / 2 && can_swipe()) {
            swiped = x - from_x;
            began = NOTHING; /* lifting the stylus is no tap then */
            port_log("touch: a swipe to the %s from %d,%d\n", swiped < 0 ? "left" : "right", from_x, from_y);
        }
    }
    target = find(at_x, at_y);
    if (down && !held && target == began) {
        if (began == PICTURE) {
            tapped = 1;
            tap_age = 0;
        } else if (port_battle_shows() && began >= BUTTONS && orders[began - BUTTONS]) {
            order = orders[began - BUTTONS];
            order_age = 0;
        } else if (began == BUTTONS + PORT_BUTTON_BACK) {
            back = 1;
        } else if (began == BUTTONS + PORT_BUTTON_L) {
            side = 0x0004; /* L1 */
        } else if (began == BUTTONS + PORT_BUTTON_R) {
            side = 0x0008; /* R1 */
        } else if (began == BUTTONS + PORT_BUTTON_REMOVE || began == BUTTONS + PORT_BUTTON_INFO || began == BUTTONS + PORT_BUTTON_REPORT ||
                   began == BUTTONS + PORT_BUTTON_SETS || began == BUTTONS + PORT_BUTTON_EXTRAS) {
            square = port_bottom.square;
        } else if (began == BUTTONS + PORT_BUTTON_RULES) {
            rules = 0x0020; /* Circle */
        } else if (began == BUTTONS + PORT_BUTTON_PLACE) {
            place = 1;
        } else if (began == BUTTONS + PORT_BUTTON_CLOSE) {
            port_bottom.log = 0;
        } else if (began == BUTTONS + PORT_BUTTON_SPEED) {
            port_speed_tap();
        }
        if (began != NOTHING) {
            port_log("touch: %s at %d,%d\n", began == PICTURE ? "the menu" : names[began - BUTTONS], at_x, at_y);
        }
    }
    port_bottom.says = says > 0 && port_map_shows() ? PORT_SAYS_FAILED
                       : saving && !port_bottom.menu && !port_bottom.title && !port_bottom.battle && !port_bottom.report && !port_bottom.log
                           ? PORT_SAYS_SAVING
                           : PORT_SAYS_NOTHING;
    says -= port_bottom.says == PORT_SAYS_FAILED;
    saving = saving && port_touch_vblanks - saving_from < SAVING;
    down = held;
    port_bottom.speed = port_bottom.menu || port_bottom.title || port_bottom.log || port_report_shows() ? PORT_SPEED_NO_BUTTON : port_speed_button();
    port_bottom.pressed = held && began >= BUTTONS && target == began ? began - BUTTONS : -1;
}

int port_touch_picture(int *x, int *y) {
    int touch = tapped ? PORT_TOUCH_TAP : down && began == PICTURE && find(at_x, at_y) == PICTURE ? PORT_TOUCH_HELD
                                                                                                 : PORT_TOUCH_NONE;
    tapped = 0;
    *x = at_x * PICTURE_W / PORT_BOTTOM_W;
    *y = at_y + (port_bottom.cards ? PORT_CARDS_ABOVE : 0);
    return touch;
}

int port_touch_swipe(int *x, int *y) {
    int way = swiped;
    swiped = 0;
    *x = from_x * PICTURE_W / PORT_BOTTOM_W;
    *y = from_y;
    return way;
}

int port_touch_side_pressed(void) {
    int pressed = side;
    side = 0;
    return pressed;
}

void port_touch_square_shows(int what) {
    port_bottom.square = what;
}

int port_touch_square_pressed(void) {
    int pressed = square;
    square = PORT_SQUARE_NOTHING;
    return pressed;
}

int port_touch_back(void) {
    int pressed = back ? 0x0010 : 0; /* Triangle, which goes back */
    back = 0;
    return pressed;
}

int port_touch_lesson(void) {
    int x, y, pressed = port_touch_back();
    port_upper_frame();
    return port_touch_picture(&x, &y) == PORT_TOUCH_TAP ? pressed | 0x0040 : pressed;
}

int port_touch_down(int *x, int *y) {
    *x = at_x * PICTURE_W / PORT_BOTTOM_W;
    *y = at_y + PORT_CARDS_ABOVE;
    return down && began == PICTURE;
}

unsigned short *port_upper_card(void) {
    return port_bottom.cards ? plat_upper_card() : NULL;
}

void port_upper_card_drawn(void) {
    if (port_bottom.cards) {
        plat_upper_card_drawn();
    }
}

int port_touch_button(void) {
    return button;
}

void port_touch_press(int pressed) {
    button = pressed;
}

int port_touch_waits(void) {
    cards_waits = 1;
    return 0;
}

int port_touch_anywhere(void) {
    int waits = cards_waits;
    cards_waits = 0;
    return waits;
}

int port_touch_rules(void) {
    int pressed = rules;
    rules = 0;
    return pressed;
}

int port_touch_confirm(void) {
    return port_cards_confirm || port_scenario.card_confirm == 1;
}

int port_touch_place_pressed(void) {
    int pressed = place;
    place = 0;
    return pressed;
}

void port_touch_cards_can(int turn, int show_rules, int show_place) {
    cards_turn = turn;
    port_bottom.rules = show_rules;
    port_bottom.place = show_place;
}

/* --- the room's map ------------------------------------------------------------------------------- */

int port_map_on, port_map_show_exits;
static int map_room = -1, map_again;

int port_map_says(void) {
    return port_bottom.says;
}

int port_map_shows(void) {
    return port_bottom.field && !port_bottom.menu && !port_bottom.log && !port_bottom.report;
}

void port_map_again(void) {
    map_again = 1;
}

int port_map_lost(void) {
    const int lost = map_again;
    map_again = 0;
    return lost;
}

void *port_map_list_memory(void) {
    static void *memory;
    return port_list_memory(&memory, PORT_MAP_LIST_SIZE);
}

/* A room's map comes once the player has been free to walk there for so many pictures, half a second: a room often is
 * free for a moment before its script begins a scene, and one that is only for a scene has no floor worth showing.
 * Behind a door the last room's map stays until then, but no longer than two seconds. */
#define WALKED 15
#define WAITED 60

/* Once it is there it stays while a scene plays, and goes for a movie, as it does for a battle and the world map. */
int port_field_shown(int room, int walks, int no_room, int stays, int *again) {
    static int new_room = -1, walked, waited;
    if (stays && no_room && port_touch_on && port_map_on) {
        return 0; /* the last room's map, if there is one: here is nobody to walk */
    }
    if (!port_touch_on || !port_map_on || no_room) {
        port_bottom.field = 0;
        return 0;
    }
    if (room != map_room) {
        if (room != new_room) {
            new_room = room;
            walked = waited = 0;
        }
        walked = walks || stays ? walked + 1 : 0;
        if (walked < WALKED) {
            port_bottom.field = port_bottom.field && (stays || ++waited < WAITED);
            return 0;
        }
    }
    *again = map_again || !port_bottom.field;
    if (*again) { /* a battle or a movie may have changed the letters */
        port_layer_again(PORT_LAYER_STILL);
    }
    map_again = 0;
    map_room = room;
    new_room = -1;
    port_bottom.field = 1;
    return 1;
}

void port_field_left(int room_follows) {
    if (!room_follows) {
        port_report_close();
        port_bottom.field = 0;
    }
}

/* --- a battle's windows ---------------------------------------------------------------------------- */

int port_battle_shows(void) {
    return port_bottom.battle && !port_bottom.menu && !port_bottom.log;
}

void port_battle_open(void) {
    port_speed_pictures_begin();
    if (port_touch_on) {
        port_bottom.field = 0;
        port_bottom.battle = 1;
        port_battle_can(0, 0, 0);
        port_battle_sight(0, 0, 0, NULL);
        order = 0;
        plat_bottom_changed();
    }
}

void port_battle_close(int results_follow) {
    port_speed_pictures_begin();
    port_bottom.battle = 0;
    port_bottom.still = port_bottom.still && results_follow;
    port_battle_can(0, 0, 0);
    plat_bottom_changed();
}

int port_battle_below(void) {
    return port_bottom.battle && plat_layer_there();
}

int port_battle_stylus(int *x, int *y) {
    *x = at_x;
    *y = at_y;
    return down && began == PICTURE && port_battle_shows();
}

void port_battle_can(int can_back, int sides, int can_escape) {
    port_bottom.pages = sides;
    port_bottom.back = can_back;
    port_bottom.escape = can_escape;
}

int port_battle_button(void) {
    int pressed = order;
    order = 0;
    return pressed;
}

static struct {
    int kind, steady, count;
    const short *areas;
} sight;

void port_battle_sight(int kind, int steady, int count, const short *areas) {
    sight.kind = kind;
    sight.steady = steady;
    sight.count = count;
    sight.areas = areas;
}

int port_battle_last_sight(int *kind, int *steady, const short **areas) {
    *kind = sight.kind;
    *steady = sight.steady;
    *areas = sight.areas;
    return port_bottom.battle && sight.areas ? sight.count : -1;
}

int port_battle_escape(void) {
    return port_battle_shows() && port_bottom.pressed == PORT_BUTTON_ESCAPE ? 0x0003 : 0; /* L2 and R2 */
}

void port_battle_over(int won) {
    port_speed_menu();
    if (port_bottom.battle && won) {
        port_menu_coming();
    }
}

void port_results_open(void) {
    if (port_touch_on) {
        port_bottom.results = 1;
        port_menu_open(1);
    }
}

int port_results_touch(void) {
    int x, y;
    return port_bottom.results && port_touch_picture(&x, &y) == PORT_TOUCH_TAP ? 0x0040 : 0; /* Cross */
}

void port_results_close(void) {
    if (port_bottom.results) {
        port_menu_close();
    }
}

int port_layer_shows(int layer) {
    return port_report_shows() ? layer == PORT_LAYER_STILL : port_map_shows() || port_battle_shows() || port_title_shows();
}

int port_layer_begin(int layer, const void *from, const void *to) {
    return port_touch_on ? plat_layer_begin(layer, from, to) : -1;
}

void port_layer_end(void) {
    plat_layer_end();
}

void port_layer_again(int layer) {
    plat_layer_again(layer);
}

int port_upper_shows(void) {
    return port_bottom.menu && !port_bottom.cards && plat_layer_there();
}

static int upper_age; /* pictures since it was wanted last */

int port_upper_show(void) {
    const int there = port_bottom.above;
    upper_age = 0;
    port_bottom.above = 1;
    plat_bottom_changed();
    return there;
}

static const int *told;
static int told_count;

void port_upper_tell(const int *words, int count) {
    told = words;
    told_count = count;
}

int port_upper_told(const int **words) {
    *words = told;
    return port_bottom.above ? told_count : 0;
}

void port_upper_frame(void) {
    port_model_frame();
    if (port_bottom.above && ++upper_age > 2) {
        port_bottom.above = 0;
        plat_bottom_changed();
    }
}

/* All menus go to the lower screen: the main one, and naming, shops, saving at a save point, the title and the lessons. */
void port_menu_coming(void) {
    if (port_touch_on) {
        port_bottom.still = 1;
        plat_bottom_changed();
    }
}

void port_menu_open(int behind) {
    port_report_close();
    port_speed_menu();
    if (!behind) {
        port_speed_off();
    }
    if (port_touch_on) {
        port_bottom.still = port_bottom.menu = behind;
        port_bottom.title = title_came = !behind;
        plat_bottom_changed();
    }
}

void port_cards_open(void) {
    if (port_touch_on) {
        port_bottom.cards = 1;
        port_menu_open(1);
    }
}

int port_title_shows(void) {
    return port_bottom.title && !port_bottom.log;
}

int port_title_now(int title) {
    int came = title_came;
    title_came = 0;
    if (!port_touch_on || port_bottom.title == title) {
        return came;
    }
    port_bottom.title = title;
    port_bottom.menu = port_bottom.still = !title;
    tapped = back = 0;
    began = NOTHING;
    plat_bottom_changed();
    return title;
}

void port_touch_ask(int on) {
    if (port_touch_on) {
        port_bottom.asks = on;
        plat_bottom_changed();
    }
}

int port_title_below(void) {
    return port_bottom.title && plat_layer_there();
}

void port_menu_close(void) {
    port_report_close();
    if (port_bottom.menu || port_bottom.title) {
        port_bottom.still = port_bottom.menu = port_bottom.title = port_bottom.asks = 0;
        port_bottom.above = port_bottom.results = port_bottom.sides = port_bottom.cards = 0;
        port_bottom.rules = port_bottom.place = port_bottom.square = 0;
        tapped = back = side = square = swiped = rules = place = button = 0;
        began = NOTHING;
        plat_bottom_changed();
    }
}
