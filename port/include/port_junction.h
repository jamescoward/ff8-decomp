/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What the upper screen shows while the junction menu is on the lower one: every stat of the character with the spell on it, the
 * elements and the statuses, now and with what the hand points at. The build includes this in its copy of
 * src/menu/menujnc2/menujnc2.c (port/config/patches.txt).
 *
 * The numbers are the game's. It always keeps two sets of them for its own arrows: g_junctionPreview has the character as they are,
 * and g_battleChars as previewJunctionChange would make them. Here they are only read, turned into what the menu shows by the menu's own
 * functions, and drawn with its windows, letters and colours. The layer is drawn again only when something in it is new.
 */
#ifndef PORT_JUNCTION_H
#define PORT_JUNCTION_H

#include "port_map_side.h"

#define PORT_JNC_STATS 9
#define PORT_JNC_SLOTS 10 /* the spells against and for elements and statuses */
#define PORT_JNC_ELEMENTS 8
#define PORT_JNC_STATUSES 13
#define PORT_JNC_NO_ATTACK 10 /* the status that no attack brings: renderStatTableA leaves it out */
#define PORT_JNC_KINDS (PORT_JNC_ELEMENTS + PORT_JNC_STATUSES)

enum { PORT_JNC_CLOSED, PORT_JNC_OPENS, PORT_JNC_OPEN = 7 }; /* checkJunctionCompat's: the last is with the pointed Guardian Force */

/* There are only words in these, so that all of it can be compared. */
typedef struct {
    s32 open, spell, next, count; /* the spell now and then, and how many there are of that */
} PortJncSpell;

typedef struct {
    s32 now, then;
} PortJncPair;

typedef struct {
    s32 brightness, character, level, hp;
    PortJncSpell spells[PORT_JNC_STATS + PORT_JNC_SLOTS];
    PortJncPair stats[PORT_JNC_STATS];
    PortJncPair attack[PORT_JNC_KINDS], defence[PORT_JNC_KINDS];
} PortJunctionShown;

/* The junctions that g_battleChars was worked out with. */
static struct {
    s32 character;
    u8 junctions[JUNCTION_COUNT], counts[JUNCTION_COUNT]; /* and how many there were of each spell */
} port_jnc_then = {-1};
static const JunctionGfEntry *port_jnc_with; /* what the Guardian Forces of a set open, while one is tried (port_junction_sets.h) */

/* Where the sets of junctions are (port_junction_sets.h), for tests: PORT_SETS_LIST and so on, the row, the line, how many lines there are, the
 * page, how many pages, how many notes, and what each line does. */
static s32 port_jnc_sets[12];

/* previewJunctionChange and snapshotJunctionPreview have just worked the numbers out, with what is junctioned at this moment. */
static void port_junction_worked_out(s32 character) {
    const CharacterData *c = &g_gameState.chars[character];
    s32 i, j;
    port_jnc_then.character = character;
    for (i = 0; i < JUNCTION_COUNT; i++) {
        port_jnc_then.junctions[i] = c->junctions[i];
        port_jnc_then.counts[i] = 0;
        for (j = 0; j < MAGIC_SLOT_COUNT; j++) {
            if (c->junctions[i] && c->magic[j].magicId == c->junctions[i]) {
                port_jnc_then.counts[i] = c->magic[j].quantity;
            }
        }
    }
}

/* One of the stats, as the menu shows it. */
static s32 port_junction_stat(const BattleCharData *c, s32 i) {
    const u8 *at = (const u8 *)c + D_801EEAD4[i].statOffset;
    const s32 value = i ? *at : *(const u16 *)at;
    return D_801EEAD4[i].flags & 0x40 ? func_801F7BAC(value) : value;
}

static void port_junction_spell(PortJncSpell *out, s32 character, s32 slot, s32 open) {
    out->open = open;
    out->spell = open == PORT_JNC_OPEN ? g_gameState.chars[character].junctions[slot] : 0;
    out->next = port_jnc_then.character == character ? port_jnc_then.junctions[slot] : out->spell;
    out->count = port_jnc_then.counts[slot];
}

/* What the menu shows, and what its own functions do for it: renderJunctionSlotDetail, renderElemJunctionPanel,
 * renderStatusJunctionPanel, and renderStatTableA to renderStatTableD. */
static void port_junction_now(PortJunctionShown *out, const JunctionMenuCtx *ctx) {
    const u8 *now = (const u8 *)&g_junctionPreview, *then = (const u8 *)&g_battleChars;
    const BattleCharData *next = &g_battleChars.chars[0];
    const s32 who = ctx->charIdx, pointed = ctx->unk42 == 4 && ctx->statScale > 0 && ctx->statSlot >= 0 && ctx->statSlot < ctx->discCount;
    const JunctionGfEntry *gf = port_jnc_with ? port_jnc_with : pointed ? &g_junctionGfTable[D_801EEDE0[ctx->statSlot]] : &D_801EEDD0;
    const JunctionMenuEntry *has = &g_junctionChars[who];
    const s32 elements = has->availFlags & 0x6800 ? has->abilityCount[1] : 0, statuses = has->availFlags & 0x19000 ? has->abilityCount[0] : 0;
    const s32 gf_elements = gf->abilityFlags & 0x6800 ? gf->ablSlotCount : 0, gf_statuses = gf->abilityFlags & 0x19000 ? gf->cmdSlotCount : 0;
    PortJncSpell *spell = out->spells;
    s32 i, flags, flags_next;
    out->character = g_gameState.chars[who].characterId;
    out->level = g_junctionPreview.currentLevel;
    out->hp = has->currentHp;
    for (i = 0; i < PORT_JNC_STATS; i++) {
        out->stats[i].now = port_junction_stat(&g_junctionPreview, i);
        out->stats[i].then = port_junction_stat(next, i);
        port_junction_spell(spell++, who, D_801EEAD4[i].junctionSlot, checkJunctionCompat(has->availFlags, gf->abilityFlags, 1 << i));
    }
    port_junction_spell(spell++, who, JUNCTION_ATK_ELEM, checkJunctionCompat(has->availFlags, gf->abilityFlags, JNC_AVAIL_ELEM_ATK));
    for (i = 0; i < 4; i++) {
        port_junction_spell(spell++, who, JUNCTION_DEF_ELEM_0 + i, checkJunctionCompat(i < elements, i < gf_elements, 1));
    }
    port_junction_spell(spell++, who, JUNCTION_ATK_STATUS, checkJunctionCompat(has->availFlags, gf->abilityFlags, JNC_AVAIL_STATUS_ATK));
    for (i = 0; i < 4; i++) {
        port_junction_spell(spell++, who, JUNCTION_DEF_STATUS_0 + i, checkJunctionCompat(i < statuses, i < gf_statuses, 1));
    }
    for (i = 0; i < PORT_JNC_ELEMENTS; i++) {
        const s32 offset = D_801EEC10[i].statOffset;
        out->attack[i].now = g_junctionPreview.atkElements >> i & 1 ? g_junctionPreview.atkElementPercent : 0;
        out->attack[i].then = next->atkElements >> i & 1 ? next->atkElementPercent : 0;
        out->defence[i].now = *(const u16 *)&now[offset];
        out->defence[i].then = *(const u16 *)&then[offset];
    }
    flags = encodeBattleAbilityFlags(&g_junctionPreview);
    flags_next = encodeBattleAbilityFlags((BattleCharData *)next);
    for (i = 0; i < PORT_JNC_STATUSES; i++) {
        const s32 offset = D_801EEB40[i].statOffset, at = PORT_JNC_ELEMENTS + i;
        if (i != PORT_JNC_NO_ATTACK) {
            out->attack[at].now = flags >> i & 1 ? g_junctionPreview.atkStatusHitChance - 100 : 0;
            out->attack[at].then = flags_next >> i & 1 ? next->atkStatusHitChance - 100 : 0;
        }
        out->defence[at].now = func_801F5104(now[offset]);
        out->defence[at].then = func_801F5104(then[offset]);
    }
}

/* Where everything is: the stats and the spells on the left, what the character looks like and the percentages on the right. */
#define PORT_JNC_LEFT 222
#define PORT_JNC_STATS_H 144
#define PORT_JNC_SLOTS_H (PORT_UPPER_H - PORT_JNC_STATS_H)
#define PORT_JNC_LINE 15
#define PORT_JNC_SLOT_LINE 14
#define PORT_JNC_SLOT_W 109
#define PORT_JNC_KIND_W 89
#define PORT_JNC_NAME_H (PORT_UPPER_H - 8 * PORT_JNC_LINE - PORT_JNC_HEAD)
#define PORT_JNC_HEAD 23 /* the line with what the columns below it are */

/* The game's colours for a change, which are also the rows of the letters' palettes. */
static s32 port_junction_colour(const PortJncPair *p) {
    return p->then > p->now ? 2 : p->then < p->now ? 3 : 7;
}

static void port_junction_arrow(s32 x, s32 y, const PortJncPair *p) {
    if (p->then != p->now) {
        port_map_label(x, y, p->then > p->now ? ICON_ARROW_UP : ICON_ARROW_DOWN, port_junction_colour(p));
    }
}

/* What a slot is for, white, or grey when no Guardian Force has opened it, as in the menu. */
static void port_junction_label(s32 x, s32 y, s32 icon, s32 open) {
    port_map_at = drawIconClut(&port_map_ot[1], port_map_at, icon, x, y, g_menuTint[MENU_TINT_NORMAL], open ? 0x80 : 0x1C0);
}

static void port_junction_draw_spell(const PortJncSpell *s, s32 icon, s32 x, s32 y, s32 name_x, s32 count_x) {
    const s32 gone = s->spell && !s->next, shown = gone ? s->spell : s->next;
    u8 *name = shown ? getMagicNamePtr(shown) : renderInnerPanel(0x1A);
    const s32 colour = s->open == PORT_JNC_CLOSED ? 0 : s->open == PORT_JNC_OPENS ? 1 : gone ? 3 : s->next != s->spell ? 2 : 7;
    port_junction_label(x, y, icon, s->open != PORT_JNC_CLOSED);
    if (s->next) { /* 100 leaves room for all names but two, which begin a little more to the left */
        port_map_number(count_x, y + 2, s->count, 3, 1, colour);
        if (count_x - name_x < (s32)getFirstLineWidth(name)) {
            name_x = count_x - (s32)getFirstLineWidth(name);
        }
    }
    port_map_at = func_801F0FEC(&port_map_ot[1], port_map_at, name_x, y, name, colour);
}

static void port_junction_kinds(const PortJunctionShown *s, s32 first, s32 count, s32 x) {
    s32 i;
    port_junction_label(x + 31, 7, first ? ICON_JUNCTION_STATUS_ATTACK : ICON_JUNCTION_ELEMENTAL_ATTACK, 1);
    port_junction_label(x + 63, 7, first ? ICON_JUNCTION_STATUS_DEFENSE : ICON_JUNCTION_ELEMENTAL_DEFENSE, 1);
    for (i = 0; i < count; i++) {
        const s32 y = PORT_JNC_HEAD + i * PORT_JNC_LINE;
        s32 side;
        port_map_icon(x, y, first ? D_801EEB40[i].labelId : D_801EEC10[i].labelId);
        for (side = 0; side < 2; side++) {
            const PortJncPair *p = side ? &s->defence[first + i] : &s->attack[first + i];
            s32 value = p->then;
            if (side && !first) { /* 900 and more is what heals */
                if (func_801F5144(value)) {
                    port_map_icon(x + 14, y, ICON_GREEN_STAR);
                }
                value = func_801F510C(value);
            }
            if (!first || side || i != PORT_JNC_NO_ATTACK) {
                port_junction_arrow(x + 16 + side * 32, y + 3, p);
                port_map_number(x + 24 + side * 32, y + 3, value < 0 ? 0 : value, 3, 1, port_junction_colour(p));
            }
        }
        port_map_flush();
    }
}

static void port_junction_picture(const PortJunctionShown *s) {
    static u8 percent[] = {0, 0};
    s32 i, y;
    port_map_list();
    port_map_window(0, 0, PORT_JNC_LEFT, PORT_JNC_STATS_H);
    port_map_window(0, PORT_JNC_STATS_H, PORT_JNC_LEFT, PORT_JNC_SLOTS_H);
    port_map_flush();
    port_map_window(PORT_JNC_LEFT, 0, PORT_JNC_KIND_W, PORT_UPPER_H - PORT_JNC_NAME_H);
    port_map_window(PORT_JNC_LEFT, PORT_UPPER_H - PORT_JNC_NAME_H, PORT_JNC_KIND_W, PORT_JNC_NAME_H);
    port_map_window(PORT_JNC_LEFT + PORT_JNC_KIND_W, 0, PORT_JNC_KIND_W, PORT_UPPER_H);
    port_map_flush();
    y = PORT_UPPER_H - PORT_JNC_NAME_H;
    port_map_at = func_801F0FEC(&port_map_ot[1], port_map_at, PORT_JNC_LEFT + 8, y + 7, getCharName(s->character), 7);
    port_map_at = MenuDrawPortrait(s->character, &port_map_ot[1], port_map_at, PORT_JNC_LEFT + 8, y + 24, g_menuTint[MENU_TINT_NORMAL]);
    port_map_label(PORT_JNC_LEFT + 42, y + 24, ICON_LV_YELLOW, 7);
    port_map_number(PORT_JNC_LEFT + 57, y + 24, s->level, 3, 1, 7);
    port_map_label(PORT_JNC_LEFT + 42, y + 40, ICON_HP_YELLOW, 7);
    port_map_number(PORT_JNC_LEFT + 50, y + 54, s->hp, 4, 1, 7);
    port_map_flush();
    percent[0] = func_801F6AFC(0x14)[0];
    for (i = 0; i < PORT_JNC_STATS; i++) {
        const PortJncPair *p = &s->stats[i];
        y = 6 + i * PORT_JNC_LINE;
        port_junction_draw_spell(&s->spells[i], D_801EEAD4[i].labelId, 7, y, 34, 97);
        port_map_number(126, y + 2, p->now, 4, 1, 7);
        if (D_801EEAD4[i].flags & 0x80) {
            port_map_digits(158, y + 2, percent, 7);
        }
        if (p->then != p->now) {
            port_junction_arrow(167, y + 2, p);
            port_map_number(175, y + 2, p->then, 4, 1, port_junction_colour(p));
            if (D_801EEAD4[i].flags & 0x80) {
                port_map_digits(207, y + 2, percent, port_junction_colour(p));
            }
        }
        port_map_flush();
    }
    for (i = 0; i < PORT_JNC_SLOTS; i++) {
        static const s16 icons[4] = {ICON_JUNCTION_ELEMENTAL_ATTACK, ICON_JUNCTION_ELEMENTAL_DEFENSE,
                                     ICON_JUNCTION_STATUS_ATTACK, ICON_JUNCTION_STATUS_DEFENSE};
        const s32 x = 4 + i / 5 * PORT_JNC_SLOT_W;
        y = PORT_JNC_STATS_H + 6 + i % 5 * PORT_JNC_SLOT_LINE;
        port_junction_draw_spell(&s->spells[PORT_JNC_STATS + i], icons[i / 5 * 2 + (i % 5 != 0)], x, y, x + 17, x + 80);
        port_map_flush();
    }
    port_junction_kinds(s, 0, PORT_JNC_ELEMENTS, PORT_JNC_LEFT + 4);
    port_junction_kinds(s, PORT_JNC_ELEMENTS, PORT_JNC_STATUSES, PORT_JNC_LEFT + PORT_JNC_KIND_W + 4);
}

/* Which of the character's 32 places for magic the junction menu's list has at each of its own: the same without the extra. */
static u8 port_jnc_order[MAGIC_SLOT_COUNT];
static s32 port_jnc_ordered;

static s32 port_junction_at(s32 place) {
    return port_jnc_ordered ? port_jnc_order[place] : place;
}

/* How good what the game has just worked out is for a stat, or for all the elements or statuses that a slot is for. */
static s32 port_junction_worth(s32 type) {
    const u8 *stats = (const u8 *)&g_battleChars;
    const BattleCharData *c = &g_battleChars.chars[0];
    s32 i, flags, sum = 0;
    if (type == 0) {
        return *(const u16 *)&stats[D_801EEAD4[0].statOffset];
    }
    if (type < PORT_JNC_STATS) {
        return stats[D_801EEAD4[type].statOffset];
    }
    flags = type == JUNCTION_ATK_ELEM ? c->atkElements : encodeBattleAbilityFlags((BattleCharData *)c);
    for (i = 0; i < PORT_JNC_STATUSES; i++) {
        if (type == JUNCTION_ATK_ELEM) {
            sum += i < PORT_JNC_ELEMENTS && flags >> i & 1 ? c->atkElementPercent : 0;
        } else if (type == JUNCTION_ATK_STATUS) {
            sum += i != PORT_JNC_NO_ATTACK && flags >> i & 1 ? c->atkStatusHitChance - 100 : 0;
        } else if (type >= JUNCTION_DEF_ELEM_0 && type < JUNCTION_DEF_ELEM_0 + 4) {
            sum += i < PORT_JNC_ELEMENTS ? *(const u16 *)&stats[D_801EEC10[i].statOffset] : 0;
        } else {
            sum += func_801F5104(stats[D_801EEB40[i].statOffset]);
        }
    }
    return sum;
}

/* The menu has just asked which spells go on the stat that the hand is at. The best come first, then those that don't go there, and the
 * empty places. The game tries each one out as it does for the one under the hand, but only when something has changed. */
static void port_junction_sort(const JunctionMenuCtx *ctx) {
    static struct {
        s32 stat, who, gfs, mask;
        u8 junctions[JUNCTION_COUNT];
    } was;
    const s32 who = ctx->charIdx, type = D_801EEAC0[ctx->unk58], mask = ctx->dataPtr2;
    const CharacterData *c = &g_gameState.chars[who];
    s32 worth[MAGIC_SLOT_COUNT], i, j;
    s32 same = port_jnc_ordered && was.stat == type && was.who == who && was.gfs == g_junctionChars[who].junctedGfs && was.mask == mask;
    port_jnc_ordered = port_junction_sorted && !g_junctionMenuActive; /* a lesson plays buttons that were recorded with the original's list */
    if (!port_jnc_ordered) {
        return;
    }
    for (i = 0; i < JUNCTION_COUNT; i++) {
        same &= was.junctions[i] == c->junctions[i];
        was.junctions[i] = c->junctions[i];
    }
    if (same) {
        return;
    }
    was.stat = type;
    was.who = who;
    was.gfs = g_junctionChars[who].junctedGfs;
    was.mask = mask;
    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        const s32 spell = c->magic[i].quantity ? c->magic[i].magicId : 0;
        if (mask >> i & 1) {
            previewJunctionChange(who, -1, type, spell);
            worth[i] = port_junction_worth(type) + 1;
        } else {
            worth[i] = spell ? 0 : -1;
        }
        for (j = i; j > 0 && worth[port_jnc_order[j - 1]] < worth[i]; j--) { /* those as good stay in their order */
            port_jnc_order[j] = port_jnc_order[j - 1];
        }
        port_jnc_order[j] = i;
    }
    previewJunctionChange(who, -1, -1, -1);
}

/* The slots for spells, as the game counts them: 5 for each column, of which the first two are for statuses and for elements, and the others
 * for the stats. Those two show together. The names above and the icons beside the stats bring the others in. */
#define PORT_JNC_ROWS 5
#define PORT_JNC_PAGES 100 /* the numbers of the areas for a column as a whole */
#define PORT_JNC_COLUMN_W 160
#define PORT_JNC_SLOT_X 24
#define PORT_JNC_TABLE_X 136
#define PORT_JNC_SLOT_Y 148
#define PORT_JNC_SLOT_ROW 13

#define PORT_JNC_LIST 200 /* and for a row of the list beside the slots */
#define PORT_JNC_ABILITIES 11
#define PORT_JNC_COMMANDS 3 /* the slots that aren't for abilities */

static struct {
    s32 at, confirm, age; /* the area that the stylus was on, or -1, and whether it was lifted there */
    s32 abilities;        /* that was at the abilities, not at the spells */
} port_jnc_goal = {-1};

static void port_junction_areas(const JunctionMenuCtx *ctx) {
    static const u8 names[3][2] = {{1, 2}, {0, 2}, {0, 1}}; /* renderJunctionHeader's */
    const s32 page = ctx->unk58 / PORT_JNC_ROWS, left = page > 2 ? 2 : page;
    s32 column, row;
    for (column = left; column < (left == 2 ? 4 : left + 1); column++) { /* the percentages cover the second one while the first is one of those */
        for (row = column == 3; row < getJunctionSlotCount(ctx->charIdx, column); row++) {
            port_touch_area(column * PORT_JNC_ROWS + row, PORT_JNC_SLOT_X + (column - left) * PORT_JNC_COLUMN_W,
                            PORT_JNC_SLOT_Y + row * PORT_JNC_SLOT_ROW - 1,
                            left == 2 ? PORT_JNC_COLUMN_W : PORT_JNC_TABLE_X - PORT_JNC_SLOT_X, PORT_JNC_SLOT_ROW);
        }
    }
    if (left == 2) {
        port_touch_area(PORT_JNC_PAGES, 276, PORT_JNC_SLOT_Y - 4, 36, 17);
        port_touch_area(PORT_JNC_PAGES + 1, 312, PORT_JNC_SLOT_Y - 4, 36, 17);
    }
    port_touch_area(PORT_JNC_PAGES + names[left][0], 24, 121, 64, 22);
    port_touch_area(PORT_JNC_PAGES + names[left][1], 88, 121, left == 2 ? 110 : PORT_JNC_TABLE_X - 88, 22);
}

static void port_junction_forget(void) {
    port_jnc_goal.at = -1;
    port_jnc_goal.confirm = 0;
}

/* What the stylus wants among the areas, or -1. The buttons come first, and a tap is given a second to get there. */
static s32 port_junction_wants(s32 abilities, s32 buttons) {
    s32 touch;
    const s32 hit = port_touch_area_hit(&touch);
    if (hit >= 0 && !port_jnc_goal.confirm) {
        port_jnc_goal.at = hit;
        port_jnc_goal.confirm = touch == PORT_TOUCH_TAP;
        port_jnc_goal.age = 0;
    }
    if (buttons || ++port_jnc_goal.age > 60 || (hit < 0 && port_jnc_goal.abilities != abilities)) {
        port_junction_forget();
    }
    port_jnc_goal.abilities = abilities;
    return port_jnc_goal.at;
}

/* The same steps for spells and abilities: with the hand in the list, back to the slots, or to the row that was tapped before the hand
 * was there. Returns 0 when the hand is among the slots, and there is more to do. */
static s32 port_junction_from_list(s32 in_list, s8 *place, s32 rows, u16 *pressed) {
    const s32 row = port_jnc_goal.at - PORT_JNC_LIST;
    if (!in_list) {
        if (row >= 0) {
            if (port_jnc_goal.confirm) {
                *pressed |= PADRdown;
            } else {
                port_junction_forget();
            }
        }
        return row >= 0;
    }
    if (row < 0) {
        if (port_jnc_goal.confirm) {
            *pressed |= PADRup;
        } else {
            port_junction_forget();
        }
    } else if (*place % rows != row) {
        sendSpuCommand(1);
        *place += row - *place % rows;
    } else {
        *pressed |= PADRdown;
        port_junction_forget();
    }
    return 1;
}

/* The stylus on a slot for a spell. Adds the buttons that take the menu to it. */
static void port_junction_touch(JunctionMenuCtx *ctx, u16 *repeat, u16 *pressed) {
    const s32 page = ctx->unk58 / PORT_JNC_ROWS, in_list = ctx->state == 0x3B;
    s32 at, to, row;
    at = port_junction_wants(0, *repeat | *pressed);
    port_junction_areas(ctx);
    for (row = 0; !in_list && row < 4 && getJunctionSlotFlags(ctx->charIdx, ctx->unk58); row++) {
        port_touch_area(PORT_JNC_LIST + row, 78, 62 + row * PORT_JNC_SLOT_ROW, 120, row < 3 ? PORT_JNC_SLOT_ROW : 9); /* renderMagicListPanel's */
    }
    if (at < 0 || port_junction_from_list(in_list, &ctx->unk50, 4, pressed)) {
        return;
    }
    to = at >= PORT_JNC_PAGES ? at - PORT_JNC_PAGES : at / PORT_JNC_ROWS;
    if (to != page && (to < 2 || page < 2)) { /* the columns scroll. While the stylus is held, they don't */
        if (port_jnc_goal.confirm) {
            *repeat |= to < page ? PADLleft : PADLright;
            port_jnc_goal.age = 0;
        }
    } else if (at < PORT_JNC_PAGES && ctx->unk58 != at) {
        sendSpuCommand(1);
        ctx->unk58 = at;
        ctx->unk59 = getJunctionSlotCount(ctx->charIdx, to);
        ctx->statScale = 0x1000;
    } else if (port_jnc_goal.confirm) {
        *pressed |= at < PORT_JNC_PAGES ? PADRdown : 0;
        port_junction_forget();
    }
}

/* The same for the slots for commands and abilities, which are in two windows, one below the other. */
static void port_junction_touch_ability(JunctionMenuCtx *ctx, u16 *repeat, u16 *pressed) {
    const s32 in_list = ctx->state == 0x1C;
    s32 at, row;
    at = port_junction_wants(1, *repeat | *pressed);
    for (row = 0; row < ctx->unk5F; row++) { /* renderStatColumnEntry's */
        const s32 y = row < PORT_JNC_COMMANDS ? 93 + row * PORT_JNC_SLOT_ROW : 152 + (row - PORT_JNC_COMMANDS) * PORT_JNC_SLOT_ROW;
        port_touch_area(row, 24, y, 174, PORT_JNC_SLOT_ROW);
    }
    for (row = 0; !in_list && row < PORT_JNC_ABILITIES; row++) {
        port_touch_area(PORT_JNC_LIST + row, 198, 65 + row * PORT_JNC_SLOT_ROW, 162, row < PORT_JNC_ABILITIES - 1 ? PORT_JNC_SLOT_ROW : 9);
    }
    if (at < 0 || port_junction_from_list(in_list, &ctx->statByte[ctx->unk56], PORT_JNC_ABILITIES, pressed)) {
        return;
    }
    if (ctx->unk5E != at) {
        sendSpuCommand(1);
        ctx->unk5E = at;
    } else if (port_jnc_goal.confirm) {
        *pressed |= PADRdown;
        port_junction_forget();
    }
}

/* A window over the whole menu, which goes with a tap anywhere: Cross, when nothing is pressed. */
static s32 port_junction_tapped(s32 buttons) {
    s32 touch;
    const s32 hit = port_touch_area_hit(&touch);
    port_touch_area(0, 0, 0, 384, 216);
    return !buttons && hit >= 0 && touch == PORT_TOUCH_TAP ? PADRdown : 0;
}

/* The strip's button for Square, where it does something. They return the buttons that are pressed, with that one. */
static s32 port_junction_remove_ability(const JunctionMenuCtx *ctx, s32 pressed) {
    const s32 row = ctx->unk5E;
    return pressed | port_touch_square(g_gameState.chars[ctx->charIdx].commands[row < 3 ? row : row + 1] ? PORT_SQUARE_REMOVE : PORT_SQUARE_NOTHING);
}

static s32 port_junction_remove_spell(const JunctionMenuCtx *ctx, s32 pressed) {
    const s32 there = getJunctionSlotFlags(ctx->charIdx, ctx->unk58) && g_gameState.chars[ctx->charIdx].junctions[D_801EEAC0[ctx->unk58]];
    return pressed | port_touch_square(there ? PORT_SQUARE_REMOVE : PORT_SQUARE_NOTHING);
}

static s32 port_junction_info(const JunctionMenuCtx *ctx, s32 pressed) {
    return pressed | port_touch_square(ctx->statSlot < ctx->discCount ? PORT_SQUARE_INFO : PORT_SQUARE_NOTHING);
}

/* Once for each picture of the menu. */
static void port_junction_draw(const JunctionMenuCtx *ctx) {
    static const PortJunctionShown nothing;
    static struct {
        PortJunctionShown shown;
        s32 state, stat, spell, gf, page, order[MAGIC_SLOT_COUNT], sets[12]; /* where the hand is, for tests */
    } told;
    PortJunctionShown now = nothing;
    s32 i;
    if (!port_upper_shows()) {
        return;
    }
    now.brightness = ctx->unk3A;
    port_junction_now(&now, ctx);
    told.state = ctx->state;
    told.stat = ctx->unk58;
    told.spell = ctx->unk50;
    told.gf = ctx->statSlot;
    told.page = ctx->unk44;
    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        told.order[i] = port_junction_at(i);
    }
    for (i = 0; i < 12; i++) {
        told.sets[i] = port_jnc_sets[i];
    }
    port_upper_tell((const int *)&told, sizeof told / 4);
    if (!port_upper_show()) {
        port_layer_again(PORT_LAYER_UPPER); /* the letters may have changed since the menu was open last */
    } else if (port_map_same((const s32 *)&now, (const s32 *)&told.shown, sizeof now / 4)) {
        return;
    }
    told.shown = now;
    if (port_layer_begin(PORT_LAYER_UPPER, NULL, NULL) == 0) {
        port_junction_picture(&now);
        port_layer_end();
    }
}

#endif
