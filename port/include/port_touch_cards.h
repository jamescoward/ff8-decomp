/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Touch in Triple Triad. The build includes this in its copy of src/tripletriad/be_object2.c
 * (port/config/patches.txt), and readPads calls port_touch_cards once for each picture, when it has read the pad. As in
 * the menus, the stylus moves the game's own cursors, and a tap adds the button that confirms, so the game decides what
 * happens. Nothing here changes while the stylus is away.
 *
 * What a tap is for is remembered (goal) until the game can take it: a card tapped while a square is being chosen
 * needs two buttons, and no button is pressed in two pictures in a row, since the game would see it once.
 *
 * Dragging a card chooses it as a tap does, and the drop is a tap on the square, or Back outside the board. The card
 * follows the stylus by the offsets that the game's own animations move it with.
 */
#ifndef PORT_TOUCH_CARDS_H
#define PORT_TOUCH_CARDS_H

#include "psxsdk/libetc.h"
#include "tripletriad/be_object3.h"
#include "ui/dialog.h"

#define PORT_CARDS_MIDDLE_X (TT_DRAW_W / 2) /* where layoutCardSlot's 0 is in the picture */
#define PORT_CARDS_MIDDLE_Y (TT_SCREEN_H / 2)
#define PORT_CARD_HALF 32
#define PORT_CARDS_BETWEEN 4 /* the pictures between two of the game's questions in the same turn, at most */
#define PORT_CARDS_GOAL_FRAMES 30 /* then a tap that the game can't take is forgotten */

/* The list of cards that a hand is chosen from, as func_800A40F0 draws it in the window D_801D49C8.view. */
#define PORT_LIST_ROWS 11
#define PORT_LIST_TOP 8
#define PORT_LIST_PITCH 13
#define PORT_LIST_ARROW_W 40

/* The text of a message, as renderDialogEntity and drawDialogContents place it. */
#define PORT_DIALOG_TEXT 8
#define PORT_DIALOG_READY 3 /* pictures after its last letter until a question takes an answer */
#define PORT_NO_CHOICE 0xFF

/* A card that was dropped is only put down: the end of the animation that a chosen card flies to the board with
 * (animateCardEffect), from its 25 pictures there. */
#define PORT_DROP_START (20 + 5 + 17)
#define PORT_DRAG_START 12 /* pixels towards the board, from where the stylus came down */
#define PORT_DRAG_NEARER 64 /* a card in the air is a little larger */
#define PORT_DRAG_SORT 5 /* in front of the other cards, and behind the hand and the messages */

enum { PORT_DRAG_NONE, PORT_DRAG_PICK, PORT_DRAG_FOLLOW, PORT_DRAG_DROP, PORT_DRAG_BACK, PORT_DRAG_LIE };

/* PORT_DRAG_LIE: with port_touch_confirm, a card that is put on a square only lies there, a little in the air, until it is
 * tapped after so many pictures, or Place or the button that confirms is pressed. */
#define PORT_LIE_FRAMES 30

static struct {
    int state, waited, seat, row;
    TripleTriadCardObject *card;
    int down, from_x, from_y; /* the stylus, and where it came down */
    int x, y;                 /* where it is or was last */
} port_drag;

enum { PORT_GOAL_NONE, PORT_GOAL_BUTTON, PORT_GOAL_HAND, PORT_GOAL_BOARD, PORT_GOAL_PRIZE, PORT_GOAL_LIST, PORT_GOAL_ANSWER, PORT_GOAL_ANYWHERE };

static struct {
    int kind, a, b, age;
} port_goal;

static void port_cards_goal(int kind, int a, int b) {
    port_goal.kind = kind;
    port_goal.a = a;
    port_goal.b = b;
    port_goal.age = 0;
}

/* Whether the game waits for the player in one of its cursors, and which. */
static int port_cards_cursor(void) {
    if (g_substatePhase != TT_SUBPHASE_ACTIVE || (g_tripleTriadInputFlags & TT_INPUT_DISABLED)) {
        return TT_SUBSTATE_NONE;
    }
    return g_activeSubstate;
}

static int port_cards_at_slot(int group, int column, int row, int x, int y) {
    u8 slot[3];
    SVECTOR at;
    slot[0] = group;
    slot[1] = column;
    slot[2] = row;
    layoutCardSlot(slot, &at);
    x -= PORT_CARDS_MIDDLE_X + at.vx - PORT_CARD_HALF;
    y -= PORT_CARDS_MIDDLE_Y + at.vy - PORT_CARD_HALF;
    return x >= 0 && x < 2 * PORT_CARD_HALF && y >= 0 && y < 2 * PORT_CARD_HALF;
}

/* The place in a hand at a place in the picture, or -1. Each card lies on the one above it. */
static int port_cards_hand_at(int seat, int x, int y) {
    int row;
    for (row = 4; row >= 0; row--) {
        if (port_cards_at_slot(seat, 0, row, x, y)) {
            return row;
        }
    }
    return -1;
}

static int port_cards_square_at(int x, int y) {
    int square;
    for (square = 0; square < 9; square++) {
        if (port_cards_at_slot(TT_GROUP_BOARD, square % 3, square / 3, x, y)) {
            return square;
        }
    }
    return -1;
}

/* Whose card cursor led to the choice of a square. */
static int port_cards_seat(void) {
    return ((SubstateMachineNode *)g_cursorList->head)->fieldD;
}

/* The card to be won at a place, or -1: setupTripleTriadCardClaim lays them out. */
static int port_cards_prize_at(int cursor, int x, int y) {
    const ActiveObj *card = &g_activeCardObjs[cursor == TT_SUBSTATE_CONFIG_A ? 0 : 5];
    int i;
    y -= PORT_CARDS_MIDDLE_Y + card->baseY - PORT_CARD_HALF;
    for (i = 0; i < 5; i++) {
        const int left = PORT_CARDS_MIDDLE_X + card[i].baseX - PORT_CARD_HALF;
        if (x >= left && x < left + 2 * PORT_CARD_HALF && y >= 0 && y < 2 * PORT_CARD_HALF) {
            return i;
        }
    }
    return -1;
}

static void port_cards_point(s16 *cursor, int at) {
    if (*cursor != at) {
        *cursor = at;
        playTriadSfx(1);
    }
}

static void port_cards_point_square(int square) {
    SubstateSlot *cursor = &D_801D3340[TT_SUBSTATE_BOARD];
    if (cursor->field0 != square % 3 || cursor->field2 != square / 3) {
        cursor->field0 = square % 3;
        cursor->field2 = square / 3;
        playTriadSfx(1);
    }
}

static int port_cards_list_open(void) {
    return (g_tripleTriadInputFlags & TT_INPUT_HAND_BUILD) && D_801D49C8.timer == 0x1000;
}

/* The place in the list of the card at a place in the picture, or -1. */
static int port_cards_list_at(int x, int y) {
    const RECT *view = &D_801D49C8.view;
    const int row = y >= view->y + PORT_LIST_TOP ? (y - view->y - PORT_LIST_TOP) / PORT_LIST_PITCH : -1;
    const int at = D_801D49C8.row * PORT_LIST_ROWS + row;
    return x >= view->x - PORT_CARD_HALF && x < view->x + view->w && row >= 0 && row < PORT_LIST_ROWS && at < D_801D4AF6 ? at : -1;
}

/* The button that turns the list's pages, below its last row, or 0. */
static int port_cards_list_arrow(int x, int y) {
    const RECT *view = &D_801D49C8.view;
    if (D_801D4AF6 <= PORT_LIST_ROWS || y < view->y + PORT_LIST_TOP + PORT_LIST_ROWS * PORT_LIST_PITCH || y >= view->y + view->h + PORT_LIST_TOP) {
        return 0;
    }
    return x >= view->x - PORT_LIST_ARROW_W / 2 && x < view->x + PORT_LIST_ARROW_W                 ? PADLleft
           : x >= view->x + view->w - PORT_LIST_ARROW_W && x < view->x + view->w + PORT_LIST_ARROW_W / 2 ? PADLright
                                                                                                     : 0;
}

/* The question on the screen, or NULL. Called once for each picture. */
static Dialog *port_cards_question(void) {
    static int ready;
    const int focused = getFocusedDialog();
    Dialog *d = focused >= 0 ? &g_dialogs.entries[focused] : NULL;
    if (!d || !d->state || !d->typingDone || d->firstChoice == PORT_NO_CHOICE || d->choiceMade || d->openDialogScale < ONE) {
        ready = 0;
        return NULL;
    }
    return ++ready > PORT_DIALOG_READY ? d : NULL;
}

/* The answer at a place in the picture, or -1. */
static int port_cards_answer_at(const Dialog *d, int x, int y) {
    const int top = d->rect.y + PORT_DIALOG_TEXT + d->textY;
    const int line = y >= top ? (y - top) / DIALOG_LINE_HEIGHT : -1;
    return x >= d->rect.x && x < d->rect.x + d->rect.w && line >= d->firstChoice && line <= d->lastChoice ? line : -1;
}

static void port_cards_let_go(TripleTriadCardObject *card);

/* Let the chosen card lie on that square. */
static void port_cards_lie(int square) {
    const int seat = port_cards_seat(), row = D_801D3340[seat + TT_SUBSTATE_HAND_P0].field2;
    const int entity = findCardSlot(seat, 0, row);
    if (entity < 0) {
        return;
    }
    if (port_drag.state != PORT_DRAG_NONE) {
        port_cards_let_go(port_drag.card);
    }
    port_cards_point_square(square);
    port_drag.state = PORT_DRAG_LIE;
    port_drag.waited = 0;
    port_drag.seat = seat;
    port_drag.row = row;
    port_drag.card = &g_tripleTriadCardHands[entity];
}

static int port_cards_lies_at(int square) {
    return port_drag.state == PORT_DRAG_LIE && D_801D3340[TT_SUBSTATE_BOARD].field0 == square % 3 &&
           D_801D3340[TT_SUBSTATE_BOARD].field2 == square / 3;
}

/* The stylus is at x, y: the cursor goes there, and when it is lifted that is the goal. */
static void port_cards_touch(int x, int y, int tap, Dialog *question, int anywhere) {
    const int cursor = port_cards_cursor();
    int at, seat;
    if (question) {
        at = port_cards_answer_at(question, x, y);
        if (at >= 0) {
            if (question->choiceCursor != at) {
                question->choiceCursor = at;
                playTriadSfx(1);
            }
            if (tap) {
                port_cards_goal(PORT_GOAL_ANSWER, at, 0);
            }
        }
    } else if (g_tripleTriadInputFlags & TT_INPUT_DISABLED) { /* the rules, which Back closes, or a tap on them */
        if (tap) {
            port_cards_goal(PORT_GOAL_BUTTON, PADRup, 0);
        }
    } else if (cursor == TT_SUBSTATE_HAND_P0 || cursor == TT_SUBSTATE_HAND_P1) {
        seat = cursor - TT_SUBSTATE_HAND_P0;
        at = port_cards_hand_at(seat, x, y);
        if (at >= 0 && findCardSlot(seat, 0, at) >= 0) {
            port_cards_point(&D_801D3340[cursor].field2, at);
            if (tap) {
                port_cards_goal(PORT_GOAL_HAND, seat, at);
            }
        }
    } else if (cursor == TT_SUBSTATE_BOARD) {
        seat = port_cards_seat();
        at = port_cards_square_at(x, y);
        if (at >= 0 && port_touch_confirm()) {
            if (tap && !port_cards_lies_at(at)) {
                if (findCardSlot(TT_GROUP_BOARD, at % 3, at / 3) >= 0) {
                    playTriadSfx(0x10); /* as the game does for a square that is taken */
                } else {
                    port_cards_lie(at);
                }
            } else if (tap && port_drag.waited >= PORT_LIE_FRAMES) {
                port_cards_goal(PORT_GOAL_BOARD, at, 0);
            }
        } else if (at >= 0) {
            port_cards_point_square(at);
            if (tap) {
                port_cards_goal(PORT_GOAL_BOARD, at, 0);
            }
        } else if (tap) { /* another card after all */
            at = port_cards_hand_at(seat, x, y);
            if (at >= 0 && findCardSlot(seat, 0, at) >= 0 && at != D_801D3340[seat + TT_SUBSTATE_HAND_P0].field2) {
                port_cards_goal(PORT_GOAL_HAND, seat, at);
            }
        }
    } else if (cursor == TT_SUBSTATE_CONFIG_A || cursor == TT_SUBSTATE_CONFIG_B) {
        at = port_cards_prize_at(cursor, x, y);
        if (at >= 0) {
            port_cards_point(&D_801D3340[cursor].field0, at);
            if (tap) {
                port_cards_goal(PORT_GOAL_PRIZE, cursor, at);
            }
        }
    } else if (port_cards_list_open()) {
        at = port_cards_list_at(x, y);
        if (at >= 0) {
            if (D_801D49C8.slideOffset == 0) {
                port_cards_point(&D_801D49C8.cursorPos, at);
                if (tap) {
                    port_cards_goal(PORT_GOAL_LIST, at, 0);
                }
            }
        } else if (tap) {
            at = port_cards_list_arrow(x, y);
            for (seat = 0; seat < 2 && !at; seat++) { /* the last card chosen goes back */
                if (D_801A2C70[seat] < 3 && g_handBuildCount > 0 && port_cards_at_slot(seat, 0, g_handBuildCount - 1, x, y)) {
                    at = PADRup;
                }
            }
            if (at) {
                port_cards_goal(PORT_GOAL_BUTTON, at, 0);
            }
        }
    } else if (tap && anywhere) {
        port_cards_goal(PORT_GOAL_ANYWHERE, 0, 0);
    }
}

/* The button that brings the goal nearer in this picture. */
static int port_cards_follow(Dialog *question, int anywhere) {
    const int a = port_goal.a, b = port_goal.b, cursor = port_cards_cursor();
    int button = 0;
    if (++port_goal.age > PORT_CARDS_GOAL_FRAMES) {
        port_goal.kind = PORT_GOAL_NONE;
    }
    switch (port_goal.kind) {
    case PORT_GOAL_NONE:
        return 0;
    case PORT_GOAL_BUTTON:
        button = a;
        break;
    case PORT_GOAL_HAND:
        if (cursor == TT_SUBSTATE_BOARD) {
            return PADRup; /* the card before goes back first */
        }
        if (cursor == TT_SUBSTATE_HAND_P0 + a) {
            D_801D3340[cursor].field2 = b;
            button = PADRdown;
        }
        break;
    case PORT_GOAL_BOARD:
        if (cursor == TT_SUBSTATE_BOARD) {
            port_cards_point_square(a);
            button = PADRdown;
        }
        break;
    case PORT_GOAL_PRIZE:
        if (cursor == a) {
            D_801D3340[cursor].field0 = b;
            button = PADRdown;
        }
        break;
    case PORT_GOAL_LIST: /* the game takes the card that it showed in the picture before */
        if (port_cards_list_open() && D_801D49C8.cursorPos == a && g_cardDisplaySlot == D_801D4A88[a]) {
            button = PADRdown;
        }
        break;
    case PORT_GOAL_ANSWER:
        if (question) {
            question->choiceCursor = a;
            button = PADRdown;
        }
        break;
    case PORT_GOAL_ANYWHERE:
        button = anywhere ? PADRdown : 0;
        break;
    }
    if (button) {
        port_goal.kind = PORT_GOAL_NONE;
    }
    return button;
}

static void port_cards_let_go(TripleTriadCardObject *card) {
    card->offX = card->offY = card->offZ = card->offSort = 0;
}

/* The card is at that place in the picture, a little nearer. updateCardObject adds the offsets to its place in the hand, from which a chosen card
 * already stands out a little. */
static void port_cards_carry(int x, int y) {
    TripleTriadCardObject *card = port_drag.card;
    const int out = (rsin(card->angle / 4) * 12) >> 12, nearer = TT_PROJ_DIST - PORT_DRAG_NEARER;
    SVECTOR at;
    layoutCardSlot(&card->groupId, &at);
    card->offX = (x - PORT_CARDS_MIDDLE_X) * nearer / TT_PROJ_DIST - at.vx + (card->groupId == TT_GROUP_CPU_HAND ? -out : out);
    card->offY = (y - PORT_CARDS_MIDDLE_Y) * nearer / TT_PROJ_DIST - at.vy;
    card->offZ = -PORT_DRAG_NEARER;
    card->offSort = PORT_DRAG_SORT - at.pad;
}

/* Whether the stylus has pulled a card out of the hand. */
static int port_cards_pulled(int cursor) {
    int seat, row;
    if (port_drag.state == PORT_DRAG_LIE && port_cards_lies_at(port_cards_square_at(port_drag.from_x, port_drag.from_y))) {
        const int across = port_drag.x - port_drag.from_x, down = port_drag.y - port_drag.from_y;
        return across * across + down * down >= PORT_DRAG_START * PORT_DRAG_START;
    }
    if (cursor == TT_SUBSTATE_HAND_P0 || cursor == TT_SUBSTATE_HAND_P1) {
        seat = cursor - TT_SUBSTATE_HAND_P0;
        row = D_801D3340[cursor].field2; /* it may have slid along the hand before */
    } else if (cursor == TT_SUBSTATE_BOARD) {
        seat = port_cards_seat();
        row = port_cards_hand_at(seat, port_drag.from_x, port_drag.from_y);
    } else {
        return 0;
    }
    if (port_cards_hand_at(seat, port_drag.from_x, port_drag.from_y) < 0 || row < 0 || findCardSlot(seat, 0, row) < 0 ||
        (seat ? port_drag.from_x - port_drag.x : port_drag.x - port_drag.from_x) < PORT_DRAG_START) {
        return 0;
    }
    if (port_drag.state != PORT_DRAG_NONE) {
        port_cards_let_go(port_drag.card);
    }
    port_drag.seat = seat;
    port_drag.row = row;
    port_drag.card = &g_tripleTriadCardHands[findCardSlot(seat, 0, row)];
    return 1;
}

/* Returns whether the stylus carries a card, so that it does nothing else. */
static int port_cards_drag(int began) {
    const int cursor = port_cards_cursor();
    int x, y, square;
    const int down = port_touch_down(&x, &y);
    if (down) {
        if (!port_drag.down) {
            port_drag.from_x = x;
            port_drag.from_y = y;
        }
        port_drag.x = x;
        port_drag.y = y;
    }
    port_drag.down = down;
    if (port_drag.state == PORT_DRAG_BACK) {
        TripleTriadCardObject *card = port_drag.card;
        card->offX = card->offX * 5 / 8;
        card->offY = card->offY * 5 / 8;
        card->offZ = card->offZ * 5 / 8;
        if (card->state != CARD_FX_IDLE || (!card->offX && !card->offY && !card->offZ)) {
            port_cards_let_go(card);
            port_drag.state = PORT_DRAG_NONE;
        }
    }
    if ((port_drag.state == PORT_DRAG_NONE || port_drag.state == PORT_DRAG_LIE) && down && began && port_cards_pulled(cursor)) {
        port_drag.state = PORT_DRAG_PICK;
        port_drag.waited = 0;
        if (cursor == TT_SUBSTATE_BOARD && D_801D3340[port_drag.seat + TT_SUBSTATE_HAND_P0].field2 == port_drag.row) {
            port_goal.kind = PORT_GOAL_NONE; /* a tap has chosen it already */
        } else {
            port_cards_goal(PORT_GOAL_HAND, port_drag.seat, port_drag.row);
        }
    }
    if (port_drag.state == PORT_DRAG_PICK && port_goal.kind == PORT_GOAL_NONE && cursor == TT_SUBSTATE_BOARD) {
        port_drag.state = PORT_DRAG_FOLLOW;
    } else if (port_drag.state == PORT_DRAG_PICK && ++port_drag.waited > PORT_CARDS_GOAL_FRAMES) {
        port_drag.state = PORT_DRAG_BACK;
    }
    switch (port_drag.state) {
    case PORT_DRAG_PICK:
        port_cards_carry(port_drag.x, port_drag.y);
        return 1;
    case PORT_DRAG_FOLLOW:
        if (cursor != TT_SUBSTATE_BOARD) {
            port_drag.state = PORT_DRAG_BACK;
            return 1;
        }
        port_cards_carry(port_drag.x, port_drag.y);
        square = port_cards_square_at(port_drag.x, port_drag.y);
        if (square >= 0 && findCardSlot(TT_GROUP_BOARD, square % 3, square / 3) >= 0) {
            square = -1;
        }
        if (square >= 0) {
            port_cards_point_square(square);
        }
        if (!down && square >= 0 && port_touch_confirm()) {
            port_cards_lie(square);
        } else if (!down) {
            port_drag.state = square >= 0 ? PORT_DRAG_DROP : PORT_DRAG_BACK;
            port_cards_goal(square >= 0 ? PORT_GOAL_BOARD : PORT_GOAL_BUTTON, square >= 0 ? square : PADRup, 0);
        }
        return 1;
    case PORT_DRAG_LIE: /* taps still do what they do, and the game may show the rules */
        if (cursor == TT_SUBSTATE_HAND_P0 + port_drag.seat) {
            port_drag.state = PORT_DRAG_BACK;
            return 0;
        }
        if (cursor == TT_SUBSTATE_BOARD) {
            port_drag.waited++;
        }
        port_cards_carry(PORT_CARDS_MIDDLE_X + (D_801D3340[TT_SUBSTATE_BOARD].field0 - 1) * 2 * PORT_CARD_HALF,
                         PORT_CARDS_MIDDLE_Y + (D_801D3340[TT_SUBSTATE_BOARD].field2 - 1) * 2 * PORT_CARD_HALF);
        return 0;
    case PORT_DRAG_DROP:
        if (port_goal.kind == PORT_GOAL_NONE && cursor != TT_SUBSTATE_NONE) {
            port_drag.state = PORT_DRAG_BACK; /* the game didn't take it */
        }
        return 1;
    }
    return 0;
}

/* Whether this touch began while the game was waiting for the player. One that began before, in the opponent's turn or
 * while cards moved, does nothing until the stylus is lifted. */
static int port_cards_began(int waits) {
    static int down, busy, began;
    int x, y;
    const int was = down;
    busy = waits ? 0 : busy + 1;
    down = port_touch_down(&x, &y);
    if (!was) {
        began = busy < PORT_CARDS_BETWEEN;
    }
    return began;
}

/* updateCardSelectCursor has just played this card. */
void port_touch_card_played(int entity) {
    TripleTriadCardObject *card = &g_tripleTriadCardHands[entity];
    if (port_drag.state == PORT_DRAG_NONE) {
        return;
    }
    port_cards_let_go(port_drag.card);
    if ((port_drag.state == PORT_DRAG_DROP || port_drag.state == PORT_DRAG_LIE) && port_drag.card == card) {
        card->posData[1] = 0;
        *(Tetra4 *)&card->groupId = *(Tetra4 *)&card->param0;
        card->offSort = -9;
        card->field02 = PORT_DROP_START;
        playTriadSfx(0x59);
    }
    port_drag.state = PORT_DRAG_NONE;
}

#define PORT_CARD_SCALE (PORT_UPPER_CARD / (2 * PORT_CARD_HALF))
#define PORT_CARD_LIST_SIZE 0x200

static int port_cards_large = -1; /* the card on the upper screen, and whose it is in TT_OWNER_MASK's bit above the number */

/* The card that the game's cursor is on, or that is chosen, or -1. */
static int port_cards_chosen(void) {
    const int cursor = port_cards_cursor();
    int seat, found;
    if (cursor == TT_SUBSTATE_CONFIG_A || cursor == TT_SUBSTATE_CONFIG_B) {
        const ActiveObj *card = &g_activeCardObjs[D_801D3340[cursor].field0];
        return card->cardId | (card->fieldA & TT_OWNER_MASK) << 8;
    }
    if (cursor != TT_SUBSTATE_NONE) {
        seat = cursor == TT_SUBSTATE_BOARD ? port_cards_seat() : cursor - TT_SUBSTATE_HAND_P0;
        found = findCardSlot(seat, 0, D_801D3340[seat + TT_SUBSTATE_HAND_P0].field2);
        return found < 0 ? -1 : g_tripleTriadCardHands[found].cardId | (g_tripleTriadCardHands[found].initFlags & TT_OWNER_MASK) << 8;
    }
    return port_cards_list_open() && g_cardDisplaySlot >= 0 && g_cardDisplaySlot < 0x100 ? g_cardDisplaySlot | TT_OWNER_MASK << 8 : -1;
}

/* The game draws it as it does all cards, three times as large, where the background will cover it at once. It shows one
 * picture later, since drawing and showing it together take longer than a picture has. */
void port_touch_card_picture(void) {
    static void *memory;
    static int drawn;
    unsigned short *pixels = port_upper_card();
    const int card = pixels ? port_cards_chosen() : -1;
    MATRIX m = {{{PORT_CARD_SCALE * ONE, 0, 0}, {0, PORT_CARD_SCALE * ONE, 0}, {0, 0, ONE}}, {0, 0, TT_PROJ_DIST}};
    u32 *ot;
    RECT at;
    if (drawn) {
        drawn = 0;
        port_upper_card_drawn();
        return;
    }
    if (!pixels) {
        port_cards_large = -1;
    }
    if (card < 0 || card == port_cards_large) {
        return;
    }
    port_cards_large = card;
    setRECT(&at, g_ttDrawEnvs[g_drawBufferIndex].clip.x + PORT_CARDS_MIDDLE_X - PORT_UPPER_CARD / 2, PORT_CARDS_MIDDLE_Y - PORT_UPPER_CARD / 2,
            PORT_UPPER_CARD, PORT_UPPER_CARD);
    ot = port_list_memory(&memory, PORT_CARD_LIST_SIZE);
    ClearOTag(ot, 2);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    drawTriadCard(card & 0xFF, (card >> 8) | TT_USE_STATS | TT_SHOW_ELEMENT, ot, ot + 2);
    ClearImage(&at, 0, 0, 0);
    DrawOTag(ot);
    DrawSync(0);
    StoreImage(&at, (u32 *)pixels);
    DrawSync(0);
    drawn = 1;
}

void port_touch_cards(int buttons) {
    const int anywhere = port_touch_anywhere(), last = port_touch_button(), cursor = port_cards_cursor();
    const int list_open = port_cards_list_open(), list = list_open && D_801D4AF6 > PORT_LIST_ROWS;
    Dialog *question = port_cards_question();
    const int began = port_cards_began(anywhere || question || list_open || cursor != TT_SUBSTATE_NONE);
    int x, y, touch, way = port_touch_swipe(&x, &y);
    port_touch_cards_can(list, (g_tripleTriadInputFlags & TT_INPUT_DISABLED) || cursor == TT_SUBSTATE_HAND_P0 ||
                                   cursor == TT_SUBSTATE_HAND_P1 || cursor == TT_SUBSTATE_BOARD,
                         port_drag.state == PORT_DRAG_LIE);
    if (port_touch_place_pressed() && port_drag.state == PORT_DRAG_LIE) {
        port_cards_goal(PORT_GOAL_BOARD, D_801D3340[TT_SUBSTATE_BOARD].field0 + 3 * D_801D3340[TT_SUBSTATE_BOARD].field2, 0);
    }
    if (way && list) {
        port_cards_goal(PORT_GOAL_BUTTON, way < 0 ? PADLright : PADLleft, 0);
    }
    touch = port_touch_picture(&x, &y);
    if (!port_cards_drag(began) && began && touch != PORT_TOUCH_NONE) {
        port_cards_touch(x, y, touch == PORT_TOUCH_TAP, question, anywhere);
    }
    way = port_touch_back() | port_touch_rules();
    if (way) {
        port_cards_goal(PORT_GOAL_BUTTON, way, 0);
    }
    if (buttons) {
        port_goal.kind = PORT_GOAL_NONE; /* the pad comes first */
        if (port_drag.state != PORT_DRAG_NONE &&
            !(port_drag.state == PORT_DRAG_LIE && !(buttons & ~(PADRdown | PADRleft)))) { /* those play the card that lies there */
            port_drag.state = PORT_DRAG_BACK;
        }
    }
    port_touch_press(last ? 0 : port_cards_follow(question, anywhere));
}

#endif
