/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Touch in all the menu's screens at once (docs/touch-ui-research.md). The screens share one pad reading, one
 * pointing hand and three functions that move a cursor, and draw their windows with one function. The patches in
 * port/config/patches.txt report all of these here, for one picture at a time. Before the next one is made,
 * port_touch_menu_frame compares the hand's place with the stylus's. It moves the cursor, or presses the d-pad
 * where a screen moves its cursor itself, until the hand points at what the stylus is on, and then presses the button
 * that confirms. The game does the rest, as with the buttons.
 *
 * No place on the screen is written down here: rows and their distance come from where the game puts the hand.
 */
#include <stdlib.h>
#include <string.h>

#include "runtime.h"

/* libetc's PAD* bits. */
enum { UP = 0x1000, RIGHT = 0x2000, DOWN = 0x4000, LEFT = 0x8000, CROSS = 0x40, TRIANGLE = 0x10, L1 = 0x4, R1 = 0x8 };

/* The letters of most menus are 12 high and start where the hand's place is, and most lists have a row each 13. */
#define ROW_MIDDLE 6
#define USUAL_PITCH 13
/* A label starts a little left of the hand's place, in half the space between it and the one before. */
#define LABEL_LEFT 6
#define MAX_LABELS 35
#define MAX_PLACES 8
#define MAX_AREAS 16
#define PLACE_W 60 /* how far a choice reaches when no other is beside it */
/* The hand's picture is this far left of its place, on the window's frame. */
#define HAND_W 26
#define GOAL_FRAMES 60 /* then a touch the hand can't get to is forgotten */
#define BACK_FRAMES 15 /* after going back once, before going back again */
#define MAX_BACK 2
#define SIDES_FRAMES 15 /* the arrows for L and R stay so long, while the screen changes to the next member */
#define NO_HAND 12 /* pictures without a hand after which a tap is for a message, or a page without choices */

/* A row's values start so far left of the place that stands for the first. */
#define VALUE_LEFT 24
/* So many pixels of dragging for each press while a number is chosen. */
#define NUMBER_ACROSS 6
#define NUMBER_DOWN 24
#define ARROW_W 24
#define ARROW_H 10
#define HELP_H 26 /* the line of help is drawn as a list with pages is, but has none */
#define PICTURE_W 384
#define SIDE_ARROW_W 32

enum { NO_LIST, ROWS, LABELS };

typedef struct {
    int x, y;
} Place;

typedef struct {
    int kind;  /* what moved the cursor before the hand was drawn */
    int count; /* the rows, or a bit for each label that can be chosen */
    int at;
    int moved; /* by the stylus, for this picture */
} List;

typedef struct {
    short x, y, w, h;
    int pages;
} Window;

/* What one picture had. */
static struct {
    int hands; /* that point at something now. Others blink, where a screen before this one was left */
    Place hand;
    List list, last_list;
    int nparked, nwindows;
    Place parked[4];
    Window windows[32];
    int nlabels, last_nlabels;
    short label_x[MAX_LABELS + 1], last_label_x[MAX_LABELS + 1]; /* from the first label, and then their end */
    int nplaces;
    Place places[MAX_PLACES]; /* of the hand for each choice, where they aren't in a line */
    int column, row; /* the distances between the hand's columns and rows, or 0 when the screen hasn't told */
    int side_arrows;
    int values, value;           /* how many values the row has, and which it is at */
    int first_value, last_value; /* where those are, from the hand */
    int number;                  /* one is being chosen with the d-pad, and there is no hand */
    int skip;
    int nareas;
    struct {
        int number, x, y, w, h;
    } areas[MAX_AREAS];
    int sides; /* the screen has asked for L */
    int members; /* which brings the member before this one, and R the next */
    int square; /* and what Square does there */
    int claimed;
} seen, shown; /* the picture on the way, and the last whole one */

/* What the stylus wants. */
static struct {
    int on, confirm, age;
    int x, y;
    int first, moved; /* the row the cursor was on, and whether this has moved it */
    int backs;        /* how often it went back, */
    int went_back;    /* and for how long the screen has had time to follow */
    int set, value;      /* the value of a row has been changed, and was this before */
    int pressed, waited; /* the button of the d-pad pressed last, and for how long nothing has come of it */
    Place pressed_at;
} goal;

/* A row or label for the cursor, for the next call that moves a list like this one. */
static struct {
    int on, to;
    List list;
} want;

/* Where the stylus is held and nothing can be done. */
static int refused, refused_x, refused_y;

static int went_back; /* the buttons of this picture have Triangle from the Back button */
static int without_hand, still, without_sides;
static Place last_hand;

/* The distance between the rows of the list the hand is in, once it is known. */
static struct {
    int known, pitch;
    List list;
    Place hand;
} rows;

int port_touch_sides(int buttons) {
    seen.sides = 1;
    return buttons;
}

int port_touch_members(int buttons) {
    seen.members = 1;
    return port_touch_sides(buttons);
}

/* Which area the stylus is on in this picture. */
static int area_hit, area_touch;

void port_touch_area(int number, int x, int y, int w, int h) {
    if (seen.nareas < MAX_AREAS) {
        seen.areas[seen.nareas].number = number;
        seen.areas[seen.nareas].x = x;
        seen.areas[seen.nareas].y = y;
        seen.areas[seen.nareas].w = w;
        seen.areas[seen.nareas++].h = h;
    }
}

int port_touch_area_hit(int *touch) {
    *touch = area_touch;
    return area_touch == PORT_TOUCH_NONE ? -1 : area_hit;
}

static int find_area(int x, int y) {
    int i;
    for (i = 0; i < shown.nareas; i++) {
        if (x >= shown.areas[i].x && x < shown.areas[i].x + shown.areas[i].w && y >= shown.areas[i].y && y < shown.areas[i].y + shown.areas[i].h) {
            return i;
        }
    }
    return -1;
}

static int square; /* its button was tapped */

int port_touch_square(int what) {
    const int pressed = what == square ? 0x0080 : 0;
    seen.square = what ? what : seen.square;
    square = PORT_SQUARE_NOTHING;
    return what ? pressed : 0;
}

void port_touch_claim(void) {
    seen.claimed = 1;
}

void port_touch_labels(const short *x, int count) {
    if (count <= MAX_LABELS) {
        seen.last_nlabels = count;
        memcpy(seen.last_label_x, x, (count + 1) * sizeof *x);
    }
}

void port_touch_place(int choice, int x, int y) {
    if (choice >= 0 && choice < MAX_PLACES) {
        seen.places[choice].x = x;
        seen.places[choice].y = y;
        seen.nplaces = choice + 1 > seen.nplaces ? choice + 1 : seen.nplaces;
    }
}

void port_touch_hand(int x, int y, int parked) {
    int nlabels = seen.last_nlabels;
    if (seen.skip) { /* the same hand, on its way to func_801F0954 */
        seen.skip = 0;
        return;
    }
    seen.last_nlabels = 0;
    if (parked) {
        seen.skip = 1;
        if (seen.nparked < (int)(sizeof seen.parked / sizeof *seen.parked)) {
            seen.parked[seen.nparked].x = x;
            seen.parked[seen.nparked++].y = y;
        }
        return;
    }
    seen.hands++;
    seen.hand.x = x;
    seen.hand.y = y;
    seen.list = seen.last_list;
    seen.last_list.kind = NO_LIST;
    seen.nlabels = nlabels;
    memcpy(seen.label_x, seen.last_label_x, sizeof seen.label_x);
}

void port_touch_window(int x, int y, int w, int h, int pages) {
    int i;
    for (i = 0; i < seen.nwindows; i++) { /* a list with pages draws its frame again as a plain window */
        Window *old = &seen.windows[i];
        if (old->x == x && old->y == y && old->w == w && old->h == h) {
            old->pages |= pages && h > HELP_H;
            return;
        }
    }
    if (i < (int)(sizeof seen.windows / sizeof *seen.windows)) {
        Window made = {x, y, w, h, pages && h > HELP_H};
        seen.windows[seen.nwindows++] = made;
    }
}

void port_touch_cells(int column, int row) {
    seen.column = column;
    seen.row = row;
}

void port_touch_side_arrows(void) {
    seen.side_arrows = 1;
}

void port_touch_number(void) {
    seen.number = 1;
}

void port_touch_values(int count, int at, int first, int last) {
    seen.values = count;
    seen.value = at;
    seen.first_value = first;
    seen.last_value = last;
}

static int cursor(int kind, int count, int at) {
    const int was = at;
    if (want.on && want.list.kind == kind && want.list.count == count && want.list.at == at) {
        at = want.to;
    }
    want.on = 0;
    if (kind == LABELS && seen.last_list.kind == ROWS) {
        return at; /* columns, one for each: left and right move among them */
    }
    seen.last_list.kind = kind;
    seen.last_list.count = count;
    seen.last_list.at = at;
    seen.last_list.moved = at != was;
    return at;
}

int port_touch_row(int count, int at) {
    return cursor(ROWS, count, at);
}

int port_touch_label(int mask, int at) {
    return cursor(LABELS, mask, at);
}

void port_touch_last_hand(int *x, int *y) {
    *x = last_hand.x;
    *y = last_hand.y;
}

static int inside(const Window *w, int x, int y) {
    return x >= w->x && x < w->x + w->w && y >= w->y && y < w->y + w->h;
}

/* The window of the last picture at a place, or NULL. The screens draw the one on top first. */
static const Window *window_at(int x, int y) {
    int i;
    for (i = 0; i < shown.nwindows; i++) {
        if (inside(&shown.windows[i], x, y)) {
            return &shown.windows[i];
        }
    }
    return NULL;
}

static const Window *window_of(Place hand) {
    return window_at(hand.x + 2, hand.y + ROW_MIDDLE);
}

/* The memory card's lists have a window for each row, all of one size and one above the other. The screen tells how far. */
static int rows_of_one_list(const Window *a, const Window *b) {
    return shown.row && a && b && a != b && a->x == b->x && a->w == b->w && a->h == b->h;
}

/* Whether the stylus is in the window a hand points into, or in that of another row of the list. */
static int in_window_of(Place hand) {
    const Window *w = window_of(hand);
    if (!w) {
        return goal.x >= hand.x - HAND_W && goal.x < hand.x + 180;
    }
    return inside(w, goal.x, goal.y) || (goal.x >= hand.x - HAND_W && inside(w, goal.x + HAND_W, goal.y)) ||
           rows_of_one_list(w, window_at(goal.x, goal.y));
}

/* How far down from the middle of the hand's row the stylus is, or the row that it is in when each has a window. */
static int below_hand(void) {
    const Window *w = window_of(seen.hand), *at = window_at(goal.x, goal.y);
    int i;
    if (rows_of_one_list(w, at)) {
        return at->y - w->y;
    }
    for (i = 0; w == at && i < shown.nwindows; i++) {
        if (rows_of_one_list(w, &shown.windows[i])) {
            return 0;
        }
    }
    return goal.y - seen.hand.y - ROW_MIDDLE;
}

/* The buttons that turn the pages of a list with some, at the arrows in the lower corners of its window or, for the
 * memory card's blocks, beside them. */
static int page_arrow(int x, int y) {
    const Window *w = window_at(x, y);
    if (shown.side_arrows && !w) {
        return x < SIDE_ARROW_W ? LEFT : x >= PICTURE_W - SIDE_ARROW_W ? RIGHT : 0;
    }
    if (!w || !w->pages || y < w->y + w->h - ARROW_H) {
        return 0;
    }
    return x < w->x + ARROW_W ? LEFT : x >= w->x + w->w - ARROW_W ? RIGHT : 0;
}

static int same(Place a, Place b) {
    return a.x == b.x && a.y == b.y;
}

static void move_to(int to) {
    if (!goal.moved) {
        goal.first = seen.list.at;
        goal.moved = 1;
    }
    want.on = 1;
    want.to = to;
    want.list = seen.list;
}

/* There is nothing at the stylus: the cursor goes back to where it was. */
static void miss(void) {
    if (goal.moved && seen.list.kind != NO_LIST && goal.first != seen.list.at) {
        move_to(goal.first);
    }
    goal.on = 0;
}

/* Each of these returns whether the hand is at the stylus, and brings it nearer when it isn't. */
static int at_label(void) {
    int i, x = seen.hand.x - LABEL_LEFT;
    if (seen.list.kind == NO_LIST) { /* only the first can be chosen, or the screen is about to begin */
        if (still < 2) {
            return 0;
        }
        seen.list.at = 0;
        seen.list.count = 1;
    } else if (seen.list.at >= seen.nlabels) {
        return 0; /* the screen hasn't said yet where they are */
    }
    x -= seen.label_x[seen.list.at];
    for (i = 0; i < seen.nlabels; i++) {
        if (goal.x >= x + seen.label_x[i] && goal.x < x + seen.label_x[i + 1]) {
            if (i == seen.list.at) {
                return 1;
            }
            if (seen.list.count >> i & 1) {
                move_to(i);
                return 0;
            }
        }
    }
    miss();
    return 0;
}

/* The choice nearest to the left of the stylus in its line. */
static int at_place(void) {
    int i, found = -1;
    for (i = 0; i < seen.nplaces; i++) {
        const Place *p = &seen.places[i];
        if (goal.x >= p->x - HAND_W && goal.x < p->x + PLACE_W && goal.y >= p->y - 2 && goal.y < p->y + USUAL_PITCH + 1 &&
            (found < 0 || p->x > seen.places[found].x)) {
            found = i;
        }
    }
    if (found == seen.list.at) {
        return 1;
    }
    if (found < 0) {
        miss();
    } else {
        move_to(found);
    }
    return 0;
}

static int rows_away(int pitch) {
    int away = below_hand() + pitch / 2;
    return away >= 0 ? away / pitch : -((pitch - 1 - away) / pitch);
}

static void learn_rows(void) {
    if (seen.list.kind != rows.list.kind || seen.list.count != rows.list.count || seen.hand.x != rows.hand.x) {
        rows.known = 0;
        rows.pitch = USUAL_PITCH;
    } else if (seen.list.kind == ROWS && seen.list.at != rows.list.at) {
        int pitch = (seen.hand.y - rows.hand.y) / (seen.list.at - rows.list.at);
        if (pitch > 0) {
            rows.pitch = pitch;
            rows.known = 1;
        }
    }
    if (seen.row) {
        rows.known = 1;
        rows.pitch = seen.row;
    }
    rows.list = seen.list;
    rows.hand = seen.hand;
}

static int at_row(void) {
    int to = seen.list.at + rows_away(rows.pitch);
    if (to == seen.list.at) {
        return 1;
    }
    if (to < 0 || to >= seen.list.count) {
        if (rows.known || seen.list.count < 2) {
            miss();
            return 0;
        }
        to = to < 0 ? 0 : seen.list.count - 1;
        if (to == seen.list.at) {
            to += to ? -1 : 1; /* one row further, to learn their distance */
        }
    }
    move_to(to);
    return 0;
}

static int press(int button) {
    if (goal.pressed) {
        if (same(goal.pressed_at, seen.hand)) {
            if (++goal.waited > 3) {
                goal.on = 0; /* the button doesn't move this hand */
            }
            return 0;
        }
        if (goal.pressed & (UP | DOWN)) {
            int step = goal.pressed == DOWN ? seen.hand.y - goal.pressed_at.y : goal.pressed_at.y - seen.hand.y;
            if (step < 0) { /* past the last row, and around to the first */
                goal.on = 0;
                return 0;
            }
        }
    }
    goal.pressed = button;
    goal.pressed_at = seen.hand;
    goal.waited = 0;
    return button;
}

static int without_list(void) {
    int pitch = seen.row ? seen.row : USUAL_PITCH;
    if (!seen.row && goal.pressed & (UP | DOWN) && seen.hand.y != goal.pressed_at.y) {
        pitch = seen.hand.y - goal.pressed_at.y;
        pitch = pitch < 0 ? -pitch : pitch;
    }
    return rows_away(pitch);
}

/* The row under the hand has a value that left and right change, like a volume, and the stylus is at one of them. */
static int set_value(void) {
    const int first = seen.hand.x + seen.first_value, last = seen.hand.x + seen.last_value, steps = seen.values - 1;
    int to = ((goal.x - first) * steps * 2 + (last - first)) / ((last - first) * 2);
    to = goal.x < first || to < 0 ? 0 : to > steps ? steps : to;
    if (goal.set && goal.value == seen.value) {
        if (++goal.waited > 3) {
            goal.on = 0;
        }
        return 0;
    }
    if (to != seen.value) {
        goal.set = 1;
        goal.value = seen.value;
        goal.waited = 0;
        return to > seen.value ? RIGHT : LEFT;
    }
    if (goal.confirm) {
        goal.on = 0;
        return goal.set ? 0 : CROSS;
    }
    return 0;
}

/* The button to press for this picture. */
static int follow(void) {
    int away, arrived;
    if (seen.list.moved) {
        return 0; /* some screens draw the hand where it was in this picture, and at the new row in the next */
    }
    if (!seen.hands) {
        if (goal.confirm && !goal.went_back && without_hand >= NO_HAND) {
            goal.on = 0;
            return CROSS;
        }
        return 0;
    }
    if (!in_window_of(seen.hand)) {
        int i;
        if (goal.went_back && ++goal.went_back < BACK_FRAMES) {
            return 0;
        }
        if (goal.confirm && goal.backs < MAX_BACK) {
            for (i = 0; i < seen.nparked; i++) {
                if (window_of(seen.parked[i]) && in_window_of(seen.parked[i])) {
                    goal.went_back = 1;
                    goal.backs++;
                    return TRIANGLE;
                }
            }
        }
        if (!seen.column) {
            goal.on = 0;
            return 0;
        }
    }
    if (seen.hands > 1) { /* at all of them */
        arrived = 1;
    } else if (seen.list.kind == LABELS && seen.nplaces) {
        arrived = at_place();
    } else if (seen.list.kind == LABELS || (seen.list.kind == NO_LIST && seen.nlabels)) {
        arrived = at_label();
    } else {
        if (seen.column) {
            int left = seen.hand.x - HAND_W / 2;
            if (goal.x < left) {
                return press(LEFT);
            }
            if (goal.x >= left + seen.column) {
                return press(RIGHT);
            }
        }
        if (seen.list.kind == ROWS) {
            arrived = at_row();
        } else {
            away = without_list();
            if (away) {
                return press(away > 0 ? DOWN : UP);
            }
            arrived = still >= 2;
        }
    }
    if (arrived && seen.values && goal.x >= seen.hand.x + seen.first_value - VALUE_LEFT) {
        return set_value();
    }
    if (arrived && goal.confirm) {
        goal.on = 0;
        return CROSS;
    }
    return 0;
}

/* What a swipe that begins there turns. */
enum { NO_SWIPE, PAGES, MEMBERS };
static int swipe_turns(int x, int y) {
    const Window *w = window_at(x, y);
    if (w && w->pages && shown.members && shown.hands && window_of(shown.hand) != w) {
        w = NULL; /* that list only shows what there is */
    }
    if ((w && w->pages) || shown.side_arrows) {
        return PAGES;
    }
    if (shown.members) { /* but a drag along a row's values sets them */
        return shown.values && x >= shown.hand.x + shown.first_value - VALUE_LEFT ? NO_SWIPE : MEMBERS;
    }
    /* Without a hand it is a page to read, which has others beside it. */
    return shown.column || (!shown.hands && !shown.claimed && !shown.number) ? PAGES : NO_SWIPE;
}

int port_touch_can_swipe(int x, int y) {
    return swipe_turns(x, y) != NO_SWIPE;
}

/* A number changes with the d-pad: left and right by 1, up and down by 10. Dragging does the same, and a tap on its
 * window confirms. */
static int choose_number(int touch, int x, int y) {
    static int dragging, dragged, from_x, from_y;
    int i = 0, across, down;
    if (touch == PORT_TOUCH_TAP) {
        const int tap = dragging && !dragged;
        dragging = 0;
        while (i < shown.nwindows && shown.windows[i].h <= HELP_H) {
            i++; /* the lines at the top. The number's window is on top of all the others */
        }
        return tap && i < shown.nwindows && inside(&shown.windows[i], x, y) ? CROSS : 0;
    }
    if (touch == PORT_TOUCH_NONE || !dragging) {
        dragging = touch == PORT_TOUCH_HELD;
        dragged = 0;
        from_x = x;
        from_y = y;
        return 0;
    }
    across = x - from_x;
    down = y - from_y;
    if (abs(across) >= NUMBER_ACROSS && abs(across) >= abs(down)) {
        dragged = 1;
        from_x += across > 0 ? NUMBER_ACROSS : -NUMBER_ACROSS;
        from_y = y;
        return across > 0 ? RIGHT : LEFT;
    }
    if (abs(down) >= NUMBER_DOWN) {
        dragged = 1;
        from_y += down > 0 ? NUMBER_DOWN : -NUMBER_DOWN;
        from_x = x;
        return down > 0 ? DOWN : UP;
    }
    return 0;
}

static int decide(int buttons) {
    int x, y, touch, way = port_touch_swipe(&x, &y);
    if (way) {
        goal.on = 0;
        if (swipe_turns(x, y) == MEMBERS) {
            return way < 0 ? R1 : L1;
        }
        return way < 0 ? RIGHT : LEFT; /* the pages follow the stylus */
    }
    touch = port_touch_picture(&x, &y);
    if (shown.number) {
        goal.on = 0;
        return choose_number(touch, x, y);
    }
    if (touch == PORT_TOUCH_HELD && refused && abs(x - refused_x) < 4 && abs(y - refused_y) < 4) {
        return 0;
    }
    if (touch != PORT_TOUCH_NONE && find_area(x, y) >= 0) {
        area_hit = shown.areas[find_area(x, y)].number;
        area_touch = touch;
        goal.on = 0;
        return 0;
    }
    way = touch != PORT_TOUCH_NONE ? page_arrow(x, y) : 0;
    if (way) {
        goal.on = 0;
        return touch == PORT_TOUCH_TAP ? way : 0;
    }
    if (touch != PORT_TOUCH_NONE) {
        if (!goal.on || goal.confirm) {
            memset(&goal, 0, sizeof goal);
            goal.on = 1;
        }
        goal.confirm = touch == PORT_TOUCH_TAP;
        goal.age = 0;
        goal.x = x;
        goal.y = y;
    } else if (!goal.confirm) {
        goal.on = 0;
    }
    if (buttons || ++goal.age > GOAL_FRAMES) {
        goal.on = 0;
    }
    way = goal.on ? follow() : 0;
    refused = touch == PORT_TOUCH_HELD && !goal.on;
    refused_x = x;
    refused_y = y;
    return way;
}

int port_touch_went_back(void) {
    return went_back;
}

void port_touch_menu_frame(unsigned short *repeat, unsigned short *fresh) {
    int press = port_touch_back();
    port_upper_frame();
    went_back = press;
    without_sides = seen.sides ? 0 : without_sides + 1;
    port_bottom.sides = without_sides < SIDES_FRAMES && /* those two buttons have a place of their own */
                        (!seen.square || seen.square == PORT_SQUARE_SETS || seen.square == PORT_SQUARE_EXTRAS);
    port_touch_square_shows(seen.square);
    area_touch = PORT_TOUCH_NONE;
    square = port_touch_square_pressed();
    press |= port_touch_side_pressed();
    shown = seen;
    want.on = 0;
    if (seen.list.kind == NO_LIST && seen.last_list.kind != NO_LIST) { /* the hand is drawn before the cursor moves */
        seen.list = seen.last_list;
    }
    if (seen.hands) {
        still = same(last_hand, seen.hand) ? still + 1 : 0;
        last_hand = seen.hand;
        without_hand = 0;
        if (!seen.list.moved) {
            learn_rows();
        }
    } else {
        without_hand++;
    }
    if (press || seen.claimed) {
        goal.on = 0;
    } else {
        press = decide(*fresh);
    }
    memset(&seen, 0, sizeof seen);
    *repeat |= press;
    *fresh |= press;
}
