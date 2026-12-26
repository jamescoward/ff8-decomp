/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * A battle's own windows on the lower screen, and the stylus on them. The build includes this in its copy of
 * src/battle/bc_object18.c (port/config/patches.txt), which has the nine slots that the windows are in (D_80102E78).
 *
 * The battle draws its windows over the picture of the fight at each vblank, but only those that need it: the others are
 * still in the picture from before. So this keeps what each slot has drawn last, takes all of it out of the battle's own
 * list, and draws it into a layer of the lower screen (port_layer_begin, port_mem.h) whenever something in it is new.
 * The two hands go into the other layer, unless one points at a target in the fight. Slot 6, which has the timed moves,
 * and slot 8, the pause, stay on the upper screen.
 *
 * As in the menus, the stylus moves the game's own cursors, and lifting it adds the button that confirms, so the game
 * decides what happens. But a fight goes on meanwhile: a window can close under the stylus, or turn to another member of
 * the party. So the battle's state says what can be chosen, just before the one function runs that would do it, and only
 * that function gets the button. A touch counts only when what can be chosen was the same for STEADY vblanks before it
 * began, and until it ends.
 *
 * With the stylus away, nothing here changes the game's memory.
 */
#ifndef PORT_TOUCH_BATTLE_H
#define PORT_TOUCH_BATTLE_H

#include "port_battle.h"
#include "ui/icon.h"

#define PORT_BATTLE_STEADY 12 /* a fifth of a second: nobody sees a new window and touches it in less */
#define PORT_BATTLE_ROW 13
#define PORT_BATTLE_SWIPE 48 /* so many pixels to one side, and at most half as many up or down, turn a page */
#define PORT_BATTLE_GOAL 180 /* vblanks to get to another member's commands */

/* The battle's scratchpad, as far as this needs it. */
typedef struct {
    /** 0x00 */ u32 colour;
    /** 0x04 */ u16 x, y; /* of the display buffer */
    /** 0x08 */ u8 pad08[8];
    /** 0x10 */ u16 held, repeated, pressed;
    /** 0x16 */ u8 pad16[8];
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u8 unk20, unk21, unk22, unk23;
    /** 0x24 */ u8 pad24[4];
    /** 0x28 */ u8 unk28, unk29, unk2A;
    /** 0x2B */ s8 unk2B;
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ s8 unk2D; /* the slot that gets the buttons */
    /** 0x2E */ u8 pad2E[6];
    /** 0x34 */ RECT unk34, unk3C;
    /** 0x44 */ u16 unk44, unk46;
} PortBattlePad;

typedef struct {
    /** 0x00 */ void (*update)(void);
    /** 0x04 */ u8 pad04[4];
    /** 0x08 */ void *draw;
    /** 0x0C */ u8 pad0C[8];
} PortBattleSlot;

/* D_801032A0 while the window for Draw is open (func_800D71DC_arg0 in bc_object19.c). */
typedef struct {
    /** 0x00 */ s32 step;
    /** 0x04 */ u8 pad04[4];
    /** 0x08 */ u8 spell, what; /* the two cursors */
    /** 0x0A */ u8 pad0A[6];
    /** 0x10 */ u8 spells_x, spells_y, spells_h, spells_w;
    /** 0x14 */ u8 what_x, what_y, what_w, what_h;
    /** 0x18 */ u8 counts;
    /** 0x19 */ u8 pad19[11];
    /** 0x24 */ func_800D85B4_arg2 *spells;
    /** 0x28 */ BattleCommand *whats;
} PortBattleDraw;

/* The name of a possible target, and where a hand points at it: in the fight, and in the window with the names. */
typedef struct {
    /** 0x00 */ u8 *name;
    /** 0x04 */ s16 unk04, unk06, unk08, unk0A;
    /** 0x0C */ u8 unk0C, unk0D, unk0E, pad0F;
} PortBattleName;

/* How far the windows cover the party's rows (func_800D2ED4 writes it for each window that is drawn). */
typedef struct {
    s32 words[3];
} PortBattleEdges;

extern PortBattleEdges D_801032F8;
extern PortBattleName D_801030F0[];
extern u16 D_80103162;

void func_800E0BB0(void);
TSPRT *func_800E0214(u32 *arg0, TSPRT *arg1);
s32 func_800D1334(void);

#define PORT_BATTLE_PAD ((PortBattlePad *)getScratchAddr(0xE4))

/* --- what can be touched ---------------------------------------------------------------------------- */

enum { PORT_NOTHING, PORT_COMMANDS, PORT_CASTS, PORT_LIST, PORT_SPELLS, PORT_STOCK, PORT_SLOTS, PORT_TARGETS, PORT_NOTICE };
enum {
    PORT_ROW,
    PORT_LIMIT,
    PORT_PAGE_LEFT,
    PORT_PAGE_RIGHT,
    PORT_MEMBER,
    PORT_ANYWHERE,
    PORT_SHOWN,     /* only to look at */
    PORT_SHOWN_HERE /* and the cursor is, or was, there */
};

typedef struct {
    s16 what, which, x, y, w, h;
} PortBattleArea;

/* What port_battle_layout.h writes there. */
typedef struct {
    const u8 *name;
    s16 number; /* or -1 */
    u8 colour, mark;
} PortBattleLabel;

#define PORT_BATTLE_AREAS 16
typedef struct {
    s32 kind, slot, count, pages;
    u32 mark;   /* made of everything that says what a row stands for */
    u32 cursor; /* the rows that the game's cursor is at, a bit for each */
    s32 own;    /* the places are those of port_battle_layout.h */
    s32 column, columns;
    PortBattleArea areas[PORT_BATTLE_AREAS];
    PortBattleLabel labels[PORT_BATTLE_AREAS];
} PortBattleSight;

/* The layout of port_battle_layout.h: the party's three rows, and below them four lines, of one column or two. */
#define PORT_LAYOUT_W 320
#define PORT_LAYOUT_PARTY 22 /* the height of a member's row */
#define PORT_LAYOUT_TOP (3 * PORT_LAYOUT_PARTY + 1)
#define PORT_LAYOUT_LINE 37
#define PORT_LAYOUT_LIMIT 84 /* the width of the arrow that brings a limit break in */

/* 1 for the layout of port_battle_layout.h, 0 for the game's own windows, where they are in the original. */
static s32 port_battle_own;
static s32 port_battle_latched; /* the stylus has pushed the limit break into the commands' window */

static void port_battle_area(PortBattleSight *s, s32 what, s32 which, s32 x, s32 y, s32 w, s32 h) {
    PortBattleArea *a = &s->areas[s->count];
    if (s->count < PORT_BATTLE_AREAS) {
        a->x = x;
        a->y = y;
        a->w = w;
        a->h = h;
        a->what = what;
        a->which = which;
        s->labels[s->count].name = NULL;
        s->labels[s->count].number = -1;
        s->labels[s->count].colour = 7;
        s->labels[s->count].mark = 0;
        s->count++;
    }
}

static void port_battle_mark(PortBattleSight *s, u32 value) {
    s->mark = (s->mark ^ value) * 0x01000193 + 1;
}

/* A line of the port's own layout. */
static void port_battle_line(PortBattleSight *s, s32 what, s32 which, s32 line) {
    const s32 w = PORT_LAYOUT_W / s->columns;
    port_battle_area(s, what, which, s->column * w, PORT_LAYOUT_TOP + line * PORT_LAYOUT_LINE, w, PORT_LAYOUT_LINE);
}

/* A row that can be chosen. The first text line of a window is 7 pixels below its edge. */
static void port_battle_row(PortBattleSight *s, s32 row, s32 value, s32 x, s32 y, s32 w) {
    if (s->own) {
        port_battle_line(s, PORT_ROW, value, row);
    } else {
        port_battle_area(s, PORT_ROW, value, x, y + 6 + row * PORT_BATTLE_ROW, w, PORT_BATTLE_ROW);
    }
    port_battle_mark(s, row << 8 | value);
}

/* What is written on the area that came last. */
static void port_battle_label(PortBattleSight *s, const u8 *name, s32 number, s32 colour, s32 mark) {
    if (s->count) {
        PortBattleLabel *l = &s->labels[s->count - 1];
        l->name = name;
        l->number = number;
        l->colour = colour;
        l->mark = mark;
    }
}

/* What the game says when something can't be done, or isn't there. */
static void port_battle_notice(PortBattleSight *s, const u8 *text) {
    s->kind = PORT_NOTICE;
    if (s->own) {
        port_battle_line(s, PORT_SHOWN, 0, 1);
        port_battle_label(s, text, -1, 7, 0);
    }
}

static s32 port_battle_flags(const PortBattlePad *pad) {
    return pad->unk1E & (BATTLE_SCRATCH_UNK1E_FLAG_UNK40 | BATTLE_SCRATCH_UNK1E_FLAG_UNK800 | BATTLE_SCRATCH_UNK1E_FLAG_UNK1);
}

/* func_800D475C: the commands, or how often to use one. */
static void port_battle_see_commands(PortBattleSight *s) {
    const D_80103308_Struct *c = &D_80103308;
    s32 i;
    if (func_800D135C(c->unk14) == 0 || D_80103420[c->unk14].unk49 == 0 || c->unk15 != c->unk14 || c->unk10 != ONE) {
        return;
    }
    if (c->unk2B == 7 && (c->unk1A == 0 || c->unk1A == D_80103308_UNK1A_UNK40)) {
        s->kind = PORT_COMMANDS;
        s->cursor = 1 << c->unk13;
        port_battle_mark(s, c->unk1A);
        for (i = 0; i < 4; i++) {
            if (c->unk04[i].flags & BTL_CMD_LIMIT_READY && c->unk04[i].commandId != 0) {
                if (s->own) {
                    port_battle_area(s, PORT_LIMIT, i, PORT_LAYOUT_W - PORT_LAYOUT_LIMIT, PORT_LAYOUT_TOP + i * PORT_LAYOUT_LINE,
                                     PORT_LAYOUT_LIMIT, PORT_LAYOUT_LINE);
                } else {
                    port_battle_area(s, PORT_LIMIT, i, 22 + c->unk21 - 24, 158 + i * PORT_BATTLE_ROW, 36, PORT_BATTLE_ROW);
                }
                port_battle_mark(s, c->unk08->commandId);
            }
        }
        for (i = 0; i < 4; i++) {
            const s32 limit = c->unk04[i].flags & BTL_CMD_LIMIT_READY;
            if (c->unk04[i].commandId != 0) {
                port_battle_row(s, i, i, 22, 152, c->unk21);
                s->areas[s->count - 1].w -= s->own && limit ? PORT_LAYOUT_LIMIT : 0;
                port_battle_label(s, getBattleCommandName(limit && c->unk1A ? c->unk08->commandId : c->unk04[i].commandId), -1,
                                  c->unk04[i].flags & BTL_CMD_UNAVAILABLE ? 0 : 7, 0);
                port_battle_mark(s, c->unk04[i].commandId);
            }
        }
    } else if (c->unk2B == 11) {
        s->kind = PORT_CASTS;
        s->cursor = 1 << D_80103420[c->unk14].unk54[c->unk1C];
        for (i = 0; i < c->unk1B; i++) {
            port_battle_row(s, i, i, c->unk1D, 216 - c->unk1F, c->unk1E);
            port_battle_label(s, getBattleCommandName(c->unk0C[i].commandId), -1, 7, 0);
            port_battle_mark(s, c->unk0C[i].commandId);
        }
    } else if (c->unk2B == 16 || c->unk2B == 18) {
        port_battle_notice(s, getMenuString(0x14));
    }
}

/* The name of a list's entry, how many there are, and its colour, as func_800D6BAC and the others that draw one have it. */
static void port_battle_list_label(PortBattleSight *s, const BattleCommandArgument *entry, s32 what, s32 count) {
    const s32 cannot = entry->flags & BTL_CMD_ARG_UNAVAILABLE;
    if (what == 1) {
        port_battle_label(s, getMagicNamePtr(entry->id), cannot ? -1 : count, cannot ? 0 : 7, entry->flags & BTL_CMD_ARG_JUNCTIONED);
    } else if (what == 2) {
        port_battle_label(s, getItemName(entry->id), count, cannot ? 0 : 7, 0);
    } else if (what == 3) {
        const s32 low = g_battleChars.gfs[entry->id - BATTLE_GF_ID_BASE].flags & GF_STATS_LOW_HP;
        port_battle_label(s, getMagicNamePtr(entry->id), g_battleChars.gfs[entry->id - BATTLE_GF_ID_BASE].hp, cannot ? 0 : low ? 2 : 7, 0);
    } else {
        port_battle_label(s, D_801032A0.unk04.fn(entry->id), D_801032A0.unk16 < 3 ? -1 : count, cannot ? 1 : 7, 0);
    }
}

/* func_800D90B4: a list of magic, items, Guardian Forces, or what a limit break has to choose from. */
static void port_battle_see_list(PortBattleSight *s) {
    const D_801032A0_Struct *l = &D_801032A0;
    const s32 what = l->unk20.b.unk22, page = l->unk1C[l->unk24.b.unk26] / 4;
    const s32 x = l->unk2C, y = l->unk2E, w = what == 1 ? 124 : what == 2 ? 150 : l->unk20.b.unk23;
    const s32 first = s->own ? page / 2 * 8 : page * 4, rows = s->own ? 8 : l->unk15;
    s32 i;
    if (l->unk14 == 24) {
        port_battle_notice(s, getMenuString(0x14));
        return;
    }
    if (l->unk14 != 4) {
        return;
    }
    s->kind = PORT_LIST;
    s->columns = s->own ? 2 : 1;
    s->pages = s->own ? (l->unk20.b.unk21 + 1) / 2 : l->unk20.b.unk21;
    s->cursor = 1 << l->unk1C[l->unk24.b.unk26] % 32;
    port_battle_mark(s, first << 8 | l->unk24.b.unk26);
    if (s->pages >= 2 && !s->own) { /* the arrows in the lower corners, over the last row's ends */
        port_battle_area(s, PORT_PAGE_LEFT, 0, x - 18, y + 44, 29, 28);
        port_battle_area(s, PORT_PAGE_RIGHT, 0, x + w - 12, y + 44, 29, 28);
    }
    for (i = first; i < first + rows && i < l->unk24.b.unk24; i++) {
        const BattleCommandArgument *entry = &l->unk00.fn(l->unk1B)[i];
        const s32 count = entry->count - (what != 1 && what != 3 ? l->unk34[i] : 0);
        s->column = (i - first) / 4;
        if (!(entry->flags & BTL_CMD_ARG_EMPTY) && count > 0) {
            port_battle_row(s, i % 4, i, x, y, w);
            port_battle_list_label(s, entry, what, count);
            port_battle_mark(s, entry->id);
        } else if (s->own) { /* the d-pad goes there too */
            port_battle_line(s, s->cursor >> i % 32 & 1 ? PORT_SHOWN_HERE : PORT_SHOWN, i, i % 4);
            port_battle_label(s, (const u8 *)"", -1, 0, 0);
        }
    }
}

/* func_800D72C8: Draw's spells, and whether to stock or cast one. */
static void port_battle_see_draw(PortBattleSight *s) {
    const PortBattleDraw *d = (const PortBattleDraw *)&D_801032A0;
    s32 i;
    s->columns = s->own ? 2 : 1;
    if (d->step == 14 || (d->step == 23 && s->own)) {
        for (i = 0; i < (d->counts & 0xF); i++) {
            const func_800D85B4_arg2 *spell = &d->spells[i];
            if (spell->unk0 != 0) {
                if (d->step == 14) {
                    port_battle_row(s, i, i, d->spells_x, d->spells_y, d->spells_w);
                } else {
                    port_battle_line(s, i == d->spell ? PORT_SHOWN_HERE : PORT_SHOWN, i, i);
                }
                port_battle_label(s, spell->unk1 & 8 ? func_800AFFF4() : getMagicNamePtr(spell->unk0), -1, 7, spell->unk1 & 4);
                port_battle_mark(s, spell->unk0);
            }
        }
    }
    if (d->step == 14) {
        s->kind = PORT_SPELLS;
        s->cursor = 1 << d->spell;
    } else if (d->step == 23) {
        s->kind = PORT_STOCK;
        s->cursor = 1 << d->what;
        s->column = 1;
        for (i = 0; i < 2; i++) {
            if (d->whats[i].commandId != 0) {
                port_battle_row(s, i, i, d->what_x, d->what_y, d->what_w);
                port_battle_label(s, getBattleCommandName(d->whats[i].commandId), -1, d->whats[i].flags & BTL_CMD_UNAVAILABLE ? 0 : 7, 0);
                port_battle_mark(s, d->whats[i].commandId);
            }
        }
    } else if (d->step == 37 || d->step == 40) { /* as func_800D87E8 has it */
        s->columns = 1;
        port_battle_notice(s, D_801032A0.unk1A == 1 ? func_800B00A8() : D_801032A0.unk1A == 3 ? getMenuString(0x34) : func_800B00C8());
    }
}

/* The row of a member of the party, from x on. */
static void port_battle_party(PortBattleSight *s, s32 what, s32 i, s32 row, s32 x) {
    if (s->own) {
        port_battle_area(s, what, i, 0, row * PORT_LAYOUT_PARTY, PORT_LAYOUT_W, PORT_LAYOUT_PARTY);
    } else {
        port_battle_area(s, what, i, x, D_80103420[i].unkA, 316 - x, 15);
    }
}

/* func_800DB280: the names of those that can be the target. */
static void port_battle_see_targets(PortBattleSight *s) {
    const D_80103248_entry *t = &D_80103248[0];
    const s32 sides = (t->unk04 & 0xC) >> 2;
    const s32 group = sides == 1 ? 0x7F : t->unk0E & 0x78 ? 0x78 : 7;
    s32 i, row = 0, can = t->unk02 & group;
    if (D_80103238 != 0 || t->unk04 & 0x80 || t->unk00 != 5) {
        return;
    }
    if (sides >= 2 && (t->unk04 & 0x30) == 0x10) {
        can &= t->unk0C; /* only one can be it */
    }
    s->kind = PORT_TARGETS;
    s->columns = s->own ? 2 : 1;
    s->cursor = (t->unk04 & 0x30) == 0x10 ? t->unk0C : t->unk02 & (t->unk04 & 0x20 ? 0x7F : t->unk0E);
    port_battle_mark(s, t->unk02);
    for (i = 3; i < 7; i++) {
        if (t->unk02 >> i & 1) {
            if (can >> i & 1) {
                port_battle_row(s, row, i, 18, t->unk14 + 2, t->unk10);
                port_battle_label(s, D_801030F0[i].name, -1, 7, 0);
            }
            row++;
        }
    }
    for (i = 0, row = 0; i < 3; i++) {
        if (D_80103420[i].unk49 == 1) {
            if (can >> i & 1) {
                s->column = s->own;
                port_battle_row(s, row, i, t->unk18, t->unk1A + 2, 92);
                port_battle_label(s, D_801030F0[i].name, -1, 7, 0);
                port_battle_party(s, PORT_ROW, i, row, 218); /* by the HP too, beside the names */
            }
            row++;
        }
    }
}

static void port_battle_see(PortBattleSight *s) {
    const PortBattlePad *pad = PORT_BATTLE_PAD;
    const PortBattleSlot *slot = &((const PortBattleSlot *)D_80102E78)[2];
    const s32 step = ((const PortBattleDraw *)&D_801032A0)->step; /* which some of them have there */
    s32 i, row;
    s->kind = PORT_NOTHING;
    s->own = port_battle_own;
    s->count = s->pages = s->cursor = s->column = 0;
    s->columns = 1;
    s->mark = D_80103308.unk14;
    s->slot = pad->unk2D == 2 ? 2 : 4;
    if (port_battle_flags(pad) != BATTLE_SCRATCH_UNK1E_FLAG_UNK40 || func_800DD238() != 0 || func_8009A2E0() != 0) {
        return;
    }
    if (pad->unk2D == 4) {
        port_battle_see_commands(s);
    } else if (pad->unk2D == 2 && slot->update != NULL && func_800D40EC() >= 0) {
        if (slot->update == func_800E0BB0) { /* Slot */
            if (D_801032A0.unk08.bytes.unk0B == 2) {
                s->kind = PORT_SLOTS;
                s->cursor = 1 << D_801032A0.unk08.bytes.unk08;
                if (s->own) {
                    port_battle_line(s, PORT_SHOWN, 0, 0);
                    port_battle_label(s, getMagicNamePtr(D_801032A0.unk0C.unk0[0]), D_801032A0.unk0C.unk0[1], 7, 0);
                }
                for (i = 0; i < 2; i++) {
                    port_battle_row(s, i + s->own, i, 32, 178, 134); /* below the spell */
                    port_battle_label(s, func_800E073C(D_801032A0.unk00.ptr[i + 1].id), -1, 7, 0);
                }
                port_battle_mark(s, D_801032A0.unk0C.unk0[0] << 8 | D_801032A0.unk0C.unk0[1]);
            }
        } else if (slot->update == func_800D636C) { /* a target and nothing else */
            if (step == 1) {
                port_battle_see_targets(s);
            }
        } else if (slot->update == func_800D90B4 || slot->draw == (void *)func_800E0214) {
            if (D_801032A0.unk14 == 9) {
                port_battle_see_targets(s);
            } else {
                port_battle_see_list(s);
            }
        } else if (step == 3 || step == 28) {
            port_battle_see_targets(s);
        } else {
            port_battle_see_draw(s);
        }
    }
    if (s->kind != PORT_NOTHING && s->kind != PORT_TARGETS && s->kind != PORT_NOTICE) {
        for (i = row = 0; i < 3; i++) { /* another member who is ready, which changes nothing for a touch on a row */
            if (D_80103420[i].unk49 == 1) {
                if (i != D_80103308.unk14 && func_800D135C(i)) {
                    port_battle_party(s, PORT_MEMBER, i, row, 122);
                }
                row++;
            }
        }
    }
    port_battle_mark(s, s->kind);
}

static const PortBattleArea *port_battle_find(const PortBattleSight *s, s32 x, s32 y) {
    static const PortBattleArea anywhere = {PORT_ANYWHERE, 0, 0, 0, 320, 216};
    s32 i;
    if (s->kind == PORT_NOTICE) {
        return &anywhere;
    }
    for (i = 0; i < s->count; i++) {
        const PortBattleArea *a = &s->areas[i];
        if (a->what < PORT_SHOWN && x >= a->x && x < a->x + a->w && y >= a->y && y < a->y + a->h) {
            return a;
        }
    }
    return NULL;
}

/* --- what the stylus does --------------------------------------------------------------------------- */

/* Put the game's cursor on a row. */
static void port_battle_point(const PortBattleSight *s, s32 which) {
    D_80103308_Struct *c = &D_80103308;
    D_80103420_Struct *member = &D_80103420[c->unk14];
    PortBattleDraw *d = (PortBattleDraw *)&D_801032A0;
    D_80103248_entry *t = &D_80103248[0];
    u8 *cursor = NULL;
    switch (s->kind) {
    case PORT_COMMANDS:
        cursor = &c->unk13;
        break;
    case PORT_CASTS:
        cursor = &member->unk54[c->unk1C];
        break;
    case PORT_LIST:
        cursor = &D_801032A0.unk1C[D_801032A0.unk24.b.unk26];
        break;
    case PORT_SPELLS:
        cursor = &d->spell;
        break;
    case PORT_STOCK:
        cursor = &d->what;
        member->unk54[5] = which; /* where the next Draw finds it, as with the d-pad */
        break;
    case PORT_SLOTS:
        cursor = (u8 *)&D_801032A0.unk08.bytes.unk08;
        break;
    case PORT_TARGETS:
        if ((t->unk04 & 0xC) >> 2 < 2 && !(t->unk0C >> which & 1)) {
            const s32 enemy = which >= 3;
            if (((t->unk0E & 0x78) != 0) != enemy) { /* to the other side, as func_800DB280 does it */
                if (enemy) {
                    t->unk22 = t->unk0C;
                    t->unk0E = 0x78;
                } else {
                    t->unk20 = t->unk0C;
                    t->unk0E = 7;
                }
            }
            t->unk0C = 1 << which;
            func_800D11D4(1);
        }
        break;
    }
    if (cursor != NULL && *cursor != which) {
        *cursor = which;
        func_800D11D4(1);
    }
}

static struct {
    PortBattleSight now;
    s32 steady;    /* for so many vblanks the same can be chosen */
    s32 seen;      /* in this vblank already */
    s32 down;      /* the stylus is there */
    s32 armed;     /* and lifting it does something */
    s32 turns;     /* and drawing it to one side turns a page, from an empty place too */
    s32 what;      /* which began at one of PORT_ROW and so on */
    s32 from_x, from_y, x, y;
    s32 goal, goal_age; /* the member of the party to go to, or -1 */
    u16 held, repeated, pressed; /* the slot's buttons without these */
    s32 pressing;
} port_battle = {.goal = -1};

/* Turn a list's page: to the left or the right as the d-pad does it, or two of the game's pages at once where two of them
 * are side by side. */
static u32 port_battle_page(const PortBattleSight *s, s32 by) {
    PortBattlePad *pad = PORT_BATTLE_PAD;
    u8 *cursor = &D_801032A0.unk1C[D_801032A0.unk24.b.unk26];
    if (!s->own) {
        return by < 0 ? PADLleft : PADLright;
    }
    if (s->kind == PORT_LIST && s->pages >= 2) {
        const s32 value = (*cursor / 8 + by + s->pages) % s->pages * 8 + *cursor % 8;
        *cursor = value / 4 < D_801032A0.unk20.b.unk21 ? value : value - 4;
        pad->unk28 = pad->unk29 = *cursor / 4;
        func_800D11D4(6);
    }
    return 0;
}

/* The buttons that the stylus presses for the slot that is about to be updated: in the low half as a new press, in the
 * high half held. */
static u32 port_battle_follow(void) {
    PortBattleSight *s = &port_battle.now;
    const PortBattlePad *pad = PORT_BATTLE_PAD;
    const u32 before = s->mark;
    const s32 button = port_battle_button(), was_down = port_battle.down;
    const PortBattleArea *a;
    s32 x, y, able;
    port_battle_see(s);
    port_battle.steady = s->kind != PORT_NOTHING && s->mark == before ? port_battle.steady + 1 : 0;
    port_battle.down = port_battle_stylus(&x, &y);
    able = s->kind != PORT_NOTHING;
    port_battle_sight(s->kind, port_battle.steady, s->count, &s->areas[0].what);

    if (s->kind != PORT_COMMANDS && !(pad->unk2D == 4 && D_80103308.unk2B == 7)) {
        port_battle_latched = 0;
    }
    if (pad->held || (port_battle_latched && !(D_80103308.unk04[D_80103308.unk13].flags & BTL_CMD_LIMIT_READY))) {
        port_battle_latched = 0;
        port_battle.goal = pad->held ? -1 : port_battle.goal;
    }
    port_battle_can((pad->unk2D == 2 && able) || s->kind == PORT_CASTS || port_battle_latched,
                    !s->own && able && s->kind != PORT_NOTICE && func_800D1334() >= 2,
                    s->own && s->kind == PORT_LIST && s->pages >= 2, port_battle_flags(pad) == BATTLE_SCRATCH_UNK1E_FLAG_UNK40);

    if (port_battle.down) {
        if (!was_down) {
            a = port_battle.steady >= PORT_BATTLE_STEADY ? port_battle_find(s, x, y) : NULL;
            port_battle.armed = a != NULL;
            port_battle.turns = port_battle.steady >= PORT_BATTLE_STEADY && s->pages >= 2;
            port_battle.what = a ? a->what : 0;
            port_battle.from_x = x;
            port_battle.from_y = y;
            port_battle.goal = -1;
        }
        port_battle.x = x;
        port_battle.y = y;
    }
    if (port_battle.steady == 0) {
        port_battle.armed = port_battle.turns = 0; /* something else is there now, or nothing */
    }
    if (button && able) {
        port_battle.armed = port_battle.turns = 0;
        port_battle.goal = -1;
        if (button == PADRup && port_battle_latched) {
            port_battle_latched = 0;
            func_800D11D4(3);
            return 0;
        }
        if (button & (PADLleft | PADLright)) {
            return port_battle_page(s, button == PADLleft ? -1 : 1);
        }
        return button;
    }
    if (port_battle.turns && port_battle.down) {
        const s32 across = x - port_battle.from_x, along = y - port_battle.from_y;
        if (abs(across) >= PORT_BATTLE_SWIPE && abs(along) <= abs(across) / 2) {
            port_battle.armed = port_battle.turns = 0;
            return port_battle_page(s, across > 0 ? -1 : 1);
        }
    }
    if (port_battle.armed && port_battle.down) {
        a = port_battle_find(s, x, y);
        if (a && a->what == PORT_ROW && port_battle.what == PORT_ROW) {
            if (s->kind == PORT_COMMANDS && port_battle_latched && a->which != D_80103308.unk13) {
                port_battle_latched = 0;
            }
            port_battle_point(s, a->which);
        }
    } else if (port_battle.armed && was_down) {
        port_battle.armed = 0;
        a = port_battle_find(s, port_battle.x, port_battle.y);
        if (a && a->what == port_battle.what) {
            switch (a->what) {
            case PORT_ROW:
                port_battle_point(s, a->which);
                return PADRdown;
            case PORT_ANYWHERE:
                return PADRdown;
            case PORT_PAGE_LEFT:
                return PADLleft;
            case PORT_PAGE_RIGHT:
                return PADLright;
            case PORT_LIMIT:
                port_battle_point(s, a->which);
                port_battle_latched = !port_battle_latched;
                break;
            case PORT_MEMBER:
                port_battle.goal = a->which;
                port_battle.goal_age = 0;
                break;
            }
        }
    }
    if (port_battle.goal >= 0) {
        if (port_battle.goal == D_80103308.unk14 || func_800D135C(port_battle.goal) == 0 || ++port_battle.goal_age > PORT_BATTLE_GOAL) {
            port_battle.goal = -1;
        } else if (able && s->kind != PORT_NOTICE && port_battle.steady > 0) {
            return PADRright;
        }
    }
    return port_battle_latched && s->slot == 4 ? (u32)PADLright << 16 : 0;
}

/* func_800D5E48 is about to update this slot. The stylus is followed once for each vblank, before the slot that gets the
 * buttons, or before the last that could. */
void port_battle_update(int slot) {
    PortBattlePad *pad = PORT_BATTLE_PAD;
    u32 buttons;
    if (slot == 0) {
        port_battle.seen = 0;
    }
    if (port_battle.seen || !(slot == 2 && pad->unk2D == 2) && slot != 4) {
        return;
    }
    port_battle.seen = 1;
    buttons = port_battle_follow();
    if (buttons && port_battle.now.slot == slot) {
        port_battle.pressing = 1;
        port_battle.held = pad->held;
        port_battle.repeated = pad->repeated;
        port_battle.pressed = pad->pressed;
        pad->held |= buttons >> 16;
        pad->repeated |= (u16)buttons;
        pad->pressed |= (u16)buttons;
    }
}

/* It has updated it: no other slot gets the button. */
void port_battle_updated(void) {
    PortBattlePad *pad = PORT_BATTLE_PAD;
    if (port_battle.pressing) {
        port_battle.pressing = 0;
        pad->held = port_battle.held;
        pad->repeated = port_battle.repeated;
        pad->pressed = port_battle.pressed;
    }
}

/* --- the pictures ----------------------------------------------------------------------------------- */

/* What a slot has drawn last: its packets, in the order in which they are drawn. A word before each has the entry of the
 * battle's list that it was in, and its length. */
#define PORT_BATTLE_SLOTS 9
#define PORT_BATTLE_HAND PORT_BATTLE_SLOTS
#define PORT_BATTLE_BLINKS (PORT_BATTLE_HAND + 2) /* the second hand, when it isn't wanted */
#define PORT_BATTLE_BACKS (PORT_BATTLE_HAND + 3) /* what is behind the gauges */
#define PORT_BATTLE_ALL (PORT_BATTLE_HAND + 4)
#define PORT_BATTLE_WORDS 0x800
#define PORT_BATTLE_ENTRIES 11
#define PORT_BATTLE_TAKEN 0x600
#define PORT_BATTLE_LIST_SIZE 0x1000
#define PORT_BATTLE_NAMES 0x1000

typedef struct {
    s32 used;
    u32 words[PORT_BATTLE_WORDS];
} PortBattleKept;

static struct {
    void *from, *to;
} port_battle_ranges[PORT_BATTLE_ALL]; /* of the slots and the two hands, in this vblank */
static PortBattleKept port_battle_kept[PORT_BATTLE_ALL], port_battle_new;
static struct {
    u32 *at, tag;
} port_battle_taken[PORT_BATTLE_TAKEN];
static s32 port_battle_ntaken, port_battle_scene, port_battle_scene_next;
static u32 *port_battle_list;
static s32 port_battle_list_used;
static s32 port_battle_forgotten; /* the layers don't show what is kept */

/* What is see-through in a gauge mixes with the fight behind it, and with black it would be much darker. So there is a
 * dark grey behind each, like a dark part of the fight. */
#define PORT_BATTLE_GREY 0x40

#include "port_battle_layout.h"

/* The pause, the timed moves and what isn't a window stay above. */
static s32 port_battle_goes_below(s32 slot) {
    return slot != 6 && slot != 8;
}

void port_battle_slot(int slot, void *from, void *to) {
    port_battle_ranges[slot].from = from;
    port_battle_ranges[slot].to = port_battle_goes_below(slot) ? to : from;
}

void port_battle_hand(int hand, void *at) {
    if (hand < 2) {
        port_battle_ranges[PORT_BATTLE_HAND + hand].from = port_battle_ranges[PORT_BATTLE_HAND + hand].to = at;
    }
    if (hand > 0 && port_battle_ranges[PORT_BATTLE_HAND + hand - 1].from != NULL && !(hand == 1 && port_battle_scene)) {
        port_battle_ranges[PORT_BATTLE_HAND + hand - 1].to = at;
    }
}

void port_battle_hand_scene(void) {
    port_battle_scene_next = 1;
}

void port_battle_hand_put(int hand) {
    if (hand == 0) {
        port_battle_scene = port_battle_scene_next;
    }
    port_battle_scene_next = 0;
}

static u32 *port_battle_next(const u32 *tag) {
    return (u32 *)((u32)psx_ram | (*tag & 0xFFFFFF));
}

/* A packet that copies from one place in the video memory to another: those only put back what a window has covered. */
static s32 port_battle_moves(const u32 *packet) {
    const u32 code = packet[1] >> 24;
    return code == 1 || (code & 0xE0) == 0x80;
}

/* Keep port_battle_new in this place. Returns 1 when it isn't what was there. */
static s32 port_battle_keep(PortBattleKept *kept) {
    const PortBattleKept *fresh = &port_battle_new;
    s32 i;
    if (fresh->used == kept->used) {
        for (i = 0; i < kept->used && kept->words[i] == fresh->words[i]; i++) {
        }
        if (i == kept->used) {
            return 0;
        }
    }
    kept->used = fresh->used;
    for (i = 0; i < fresh->used; i++) {
        kept->words[i] = fresh->words[i];
    }
    return 1;
}

/* Keep what is in the battle's list from one of the ranges, and take it out of the list. Returns 1 when it isn't the same
 * as before. */
static s32 port_battle_take(s32 which, const u32 *ot) {
    const u32 from = (u32)port_battle_ranges[which].from, to = (u32)port_battle_ranges[which].to;
    const PortBattlePad *pad = PORT_BATTLE_PAD;
    const u32 corner = pad->y << 10 | pad->x;
    PortBattleKept *fresh = &port_battle_new;
    s32 entry, i;
    fresh->used = 0;
    for (entry = 0; from != to && entry < PORT_BATTLE_ENTRIES; entry++) {
        const u32 *end = entry < PORT_BATTLE_ENTRIES - 1 ? &ot[entry + 1] : NULL;
        u32 *p = port_battle_next(&ot[entry]);
        u32 link = ot[entry] & 0xFFFFFF;
        for (; link != 0xFFFFFF && p != end; link = *p & 0xFFFFFF, p = port_battle_next(p)) {
            const s32 length = *p >> 24;
            if ((u32)p >= from && (u32)p < to && length && port_battle_ntaken < PORT_BATTLE_TAKEN) {
                if (!port_battle_moves(p) && fresh->used + length + 1 <= PORT_BATTLE_WORDS) {
                    u32 *w = &fresh->words[fresh->used];
                    w[0] = entry << 8 | length;
                    for (i = 1; i <= length; i++) {
                        w[i] = p[i];
                    }
                    if (w[1] >> 24 == 0xE3 && length == 2) { /* a drawing area counts from the buffer's corner */
                        w[1] -= corner;
                        w[2] -= corner;
                    }
                    fresh->used += length + 1;
                }
                port_battle_taken[port_battle_ntaken].at = p;
                port_battle_taken[port_battle_ntaken++].tag = *p;
                *p &= 0xFFFFFF;
            }
        }
    }
    return port_battle_keep(&port_battle_kept[which]);
}

static s32 port_battle_backs(void) {
    const u32 grey = PORT_BATTLE_GREY * (PORT_BATTLE_PAD->colour & 0xFF) / 128;
    u32 *w = port_battle_new.words;
    s32 i;
    for (i = 0; i < 3 && port_battle_kept[7].used; i++) {
        const D_80103420_Struct *member = &D_80103420[i];
        if (member->unk49 == 1 && member->unk50 != 0) {
            *w++ = 3;
            *w++ = 0x60 << 24 | grey << 16 | grey << 8 | grey; /* a TILE */
            *w++ = (member->unkA + 7) << 16 | (member->unk8 + 135);
            *w++ = 3 << 16 | 48;
        }
    }
    port_battle_new.used = w - port_battle_new.words;
    return port_battle_keep(&port_battle_kept[PORT_BATTLE_BACKS]);
}

/* The list for the layers: packets one after the other, which goes off when it is full. */
static void port_battle_flush(void) {
    if (port_battle_list_used) {
        port_battle_list[port_battle_list_used] = 0xFFFFFF; /* the end */
        port_layer_draw(port_battle_list);
        port_battle_list_used = 0;
    }
}

static void port_battle_draw_kept(const PortBattleKept *kept, s32 entry) {
    s32 at, i, length;
    for (at = 0; at < kept->used; at += length + 1) {
        const u32 *w = &kept->words[at];
        u32 *p;
        length = w[0] & 0xFF;
        if (w[0] >> 8 != entry) {
            continue;
        }
        if (port_battle_list_used + length + 2 > PORT_BATTLE_LIST_SIZE / 4) {
            port_battle_flush();
        }
        p = &port_battle_list[port_battle_list_used];
        port_battle_list_used += length + 1;
        p[0] = length << 24 | ((u32)&port_battle_list[port_battle_list_used] & 0xFFFFFF);
        for (i = 1; i <= length; i++) {
            p[i] = w[i];
        }
    }
}

/* While a target is chosen in the fight and not by its name, the battle doesn't show the windows with the names. On the
 * lower screen they are what can be touched, so have them drawn into a list of this file's own. They stay out of the
 * battle's memory. */
static s32 port_battle_names(PortBattleKept *kept, u32 *ot) {
    PortBattlePad *pad = PORT_BATTLE_PAD;
    D_80103248_entry *t = &D_80103248[0];
    const PortBattlePad pad_before = *pad;
    const D_80103248_entry before = *t;
    const PortBattleEdges state = D_801032F8;
    s16 edges[3];
    PortBattleSight s;
    s32 i;
    u32 *end;
    port_battle_see(&s);
    ClearOTag(ot, PORT_BATTLE_ENTRIES);
    end = &ot[PORT_BATTLE_ENTRIES];
    if (s.kind == PORT_TARGETS && t->unk27 == 0) {
        for (i = 0; i < 3; i++) {
            edges[i] = D_80103420[i].unk46;
        }
        pad->unk21 = 0;
        pad->unk2B = 1;
        t->unk25 = t->unk26 = 1;
        t->unk2A = ONE;
        end = (u32 *)func_800DBCBC(ot, (TSPRT *)end);
        *pad = pad_before;
        *t = before;
        D_801032F8 = state;
        for (i = 0; i < 3; i++) {
            D_80103420[i].unk46 = edges[i];
        }
    }
    port_battle_ranges[0].from = &ot[PORT_BATTLE_ENTRIES];
    port_battle_ranges[0].to = end;
    return end != &ot[PORT_BATTLE_ENTRIES];
}

/* The battle's list is about to be drawn: take the windows and the hands out of it, and draw them below. */
void port_battle_layers(unsigned int *ot) {
    static void *memory;
    const PortBattlePad *pad = PORT_BATTLE_PAD;
    s32 slot, entry, changed = 0, names;
    u32 *own;
    port_battle_ntaken = 0;
    if (port_battle_own != port_battle_layout()) {
        port_battle_own = !port_battle_own;
        port_battle_forgotten = 1;
        port_battle.steady = port_battle.armed = 0;
    }
    if (!(pad->unk1E & BATTLE_SCRATCH_UNK1E_FLAG_UNK40)) { /* no windows, and func_800D5E48 isn't called */
        port_battle_can(0, 0, 0, 0);
        port_battle.steady = 0;
        port_battle_sight(PORT_NOTHING, 0, 0, NULL);
    }
    if (!port_battle_below()) {
        port_battle_forgotten = 1;
        return;
    }
    port_battle_list = port_list_memory(&memory, PORT_BATTLE_LIST_SIZE + PORT_BATTLE_NAMES);
    own = &port_battle_list[PORT_BATTLE_LIST_SIZE / 4];
    for (slot = 1; slot < PORT_BATTLE_SLOTS; slot++) {
        /* A new picture of the fight has no windows yet, so those that aren't drawn now are gone. */
        if (port_battle_ranges[slot].from != port_battle_ranges[slot].to || pad->unk21 != 0 || port_battle_forgotten) {
            changed |= port_battle_take(slot, ot);
        }
    }
    if (port_battle_own) {
        port_battle_take(PORT_BATTLE_HAND, ot);
        port_battle_take(PORT_BATTLE_HAND + 1, ot);
        port_layout_draw(port_battle_forgotten || pad->unk2C % 64 == 0);
        port_battle_forgotten = 0;
        return;
    }
    changed |= port_battle_backs();
    names = port_battle_names(&port_battle_kept[0], own);
    slot = port_battle_ntaken;
    changed |= port_battle_take(0, own); /* slot 0 is never used */
    port_battle_ntaken = slot;
    if (changed || port_battle_forgotten || (pad->unk21 != 0 && pad->unk2C % 64 == 0)) { /* now and then in any case: a texture may be new */
        if (!changed) {
            port_layer_again(PORT_LAYER_STILL);
        }
        if (port_layer_begin(PORT_LAYER_STILL, NULL, NULL) == 0) {
            port_battle_draw_kept(&port_battle_kept[PORT_BATTLE_BACKS], 0);
            for (entry = 0; entry < PORT_BATTLE_ENTRIES; entry++) {
                for (slot = PORT_BATTLE_SLOTS - 1; slot > 0; slot--) {
                    port_battle_draw_kept(&port_battle_kept[slot], entry);
                }
            }
            for (entry = 0; entry < PORT_BATTLE_ENTRIES; entry++) {
                port_battle_draw_kept(&port_battle_kept[0], entry);
            }
            port_battle_flush();
            port_layer_end();
        }
    }
    changed = port_battle_take(PORT_BATTLE_HAND, ot);
    if (!names) {
        changed |= port_battle_take(PORT_BATTLE_HAND + 1, ot);
    } else { /* and a hand at the target's name, in place of the one that blinks at the command */
        const D_80103248_entry *t = &D_80103248[0];
        const s32 all = (t->unk04 & 0x30) != 0x10;
        s32 i, count = 0, targets = all ? t->unk02 & (t->unk04 & 0x20 ? 0x7F : t->unk0E) : t->unk0C;
        u32 *end;
        port_battle_ranges[PORT_BATTLE_BLINKS] = port_battle_ranges[PORT_BATTLE_HAND + 1];
        ClearOTag(own, PORT_BATTLE_ENTRIES);
        end = &own[PORT_BATTLE_ENTRIES];
        for (i = 0; i < 7; i++) {
            if (targets >> i & 1 && D_801030F0[i].unk08 > 0 && (count++ == 0 || all)) {
                end = drawIconClut(&own[2], (TSPRT *)end, 0, D_801030F0[i].unk08 - 23, D_801030F0[i].unk0A, pad->colour, 0);
            }
        }
        port_battle_take(PORT_BATTLE_BLINKS, ot);
        port_battle_ranges[PORT_BATTLE_HAND + 1].from = &own[PORT_BATTLE_ENTRIES];
        port_battle_ranges[PORT_BATTLE_HAND + 1].to = end;
        slot = port_battle_ntaken;
        changed |= port_battle_take(PORT_BATTLE_HAND + 1, own);
        port_battle_ntaken = slot;
    }
    if ((changed || port_battle_forgotten) && port_layer_begin(PORT_LAYER_MOVING, NULL, NULL) == 0) {
        for (entry = 0; entry < PORT_BATTLE_ENTRIES; entry++) {
            port_battle_draw_kept(&port_battle_kept[PORT_BATTLE_HAND + 1], entry);
            port_battle_draw_kept(&port_battle_kept[PORT_BATTLE_HAND], entry);
        }
        port_battle_flush();
        port_layer_end();
    }
    port_battle_forgotten = 0;
}

/* A battle begins. The room's map, or another battle, may still be in the layers. */
void port_battle_begin(void) {
    s32 layer;
    port_battle_open();
    port_battle.steady = port_battle.armed = port_battle.down = 0;
    port_battle.goal = -1;
    port_battle_latched = 0;
    port_battle_forgotten = 1;
    for (layer = 0; layer < PORT_LAYER_COUNT && port_battle_below(); layer++) {
        if (port_layer_begin(layer, NULL, NULL) == 0) {
            port_layer_end();
        }
    }
}

/* It has been drawn: put back what was taken out. */
void port_battle_drawn(void) {
    s32 i;
    for (i = 0; i < port_battle_ntaken; i++) {
        *port_battle_taken[i].at = port_battle_taken[i].tag;
    }
    port_battle_ntaken = 0;
    for (i = 0; i < PORT_BATTLE_ALL; i++) {
        port_battle_ranges[i].from = port_battle_ranges[i].to = NULL;
    }
}

#endif
