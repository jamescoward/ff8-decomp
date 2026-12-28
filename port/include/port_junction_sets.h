/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Junction sets: a member's Guardian Forces, the spell on each stat, the commands and the abilities, kept under a number and put on
 * anyone later (docs/port-plan.md, "junction slots"). Square opens the list at the top of the junction menu. The build includes this in its copy of
 * src/menu/menujnc2/menujnc2.c (port/config/patches.txt).
 *
 * Everything is done by the functions that the junction menu and the magic menu use themselves, in an order in which a player could do it
 * by hand: Guardian Forces off and on, spells handed from one member to another, spells on stats, then commands and abilities. What a set
 * would do is found out by doing it, comparing, and putting everything back as it was. So what is shown is what happens, and until the
 * player says yes nothing has.
 *
 * The sets are the port's own (port/runtime/junction_sets.c), and nothing of them goes into a save.
 */
#ifndef PORT_JUNCTION_SETS_H
#define PORT_JUNCTION_SETS_H

#include "port_junction.h"

#define PORT_SETS_NOBODY 0xFF

/* Whose spells may be taken for those that the member lacks. */
enum { PORT_SETS_UNUSED, PORT_SETS_ANY, PORT_SETS_OWN, PORT_SETS_WAYS };

enum { PORT_SETS_CLOSED, PORT_SETS_LIST, PORT_SETS_ONE, PORT_SETS_ASK };
/* The lines of a set's own page: one for each of PORT_SETS_WAYS that makes a difference, and these. */
enum { PORT_SETS_KEEP = PORT_SETS_WAYS, PORT_SETS_CLEAR, PORT_SETS_LINES };

#define PORT_SETS_TEXT 48
#define PORT_SETS_NOTES 160
#define PORT_SETS_NO_NUMBER -1

/* What the menu and the game have, to go back to. */
typedef struct {
    CharacterData members[CHARACTER_COUNT];
    JunctionMenuEntry entries[CHARACTER_COUNT];
    JunctionGfEntry gfs[GF_COUNT];
    BattleCharData preview;
    u8 backup[JUNCTION_SLOT_SIZE];
} PortSetsState;

/* A line about what a set has or would do. */
typedef struct {
    s16 icon; /* or 0 */
    s16 number;
    u8 colour; /* the game's: 7 white, 3 red, 2 yellow, 1 grey */
    u8 head;   /* it is about those that follow */
    u8 text[PORT_SETS_TEXT];
} PortSetsNote;

typedef struct {
    u8 spell, from, to, count;
} PortSetsMove;

static struct {
    s32 state;
    s32 there;          /* a bit for each member who can take part: func_80036EC0's when the menu opened. In this menu nobody is in the party */
    s32 row;            /* of the list */
    s32 line, lines;    /* of a set's page */
    u8 what[PORT_SETS_LINES];
    s32 page, pages;    /* of the notes, which are so many lines high */
    s32 high;
    s32 answer;
    s32 told_row, told_line; /* what the notes and the upper screen are about, or -1 */
    s32 count;
    PortSetsNote notes[PORT_SETS_NOTES];
    u8 help[PORT_SETS_TEXT], question[PORT_SETS_TEXT];
    PortSetsState opened, before; /* as the menu was, and once it had put its own changes into the game */
    s32 stats[CHARACTER_COUNT][PORT_JNC_STATS];
} port_sets;

/* What the last port_sets_apply did, for the notes. */
static struct {
    PortSetsMove moves[JUNCTION_COUNT * 4];
    s32 nmoves;
    u8 lacks[JUNCTION_COUNT];
} port_sets_did;
enum { PORT_SETS_FINE, PORT_SETS_SHUT, PORT_SETS_NONE, PORT_SETS_ROOM, PORT_SETS_FEWER };

/* --- doing it --------------------------------------------------------------------------------------- */

static void port_sets_save(PortSetsState *to) {
    s32 i;
    for (i = 0; i < CHARACTER_COUNT; i++) {
        to->members[i] = g_gameState.chars[i];
        to->entries[i] = g_junctionChars[i];
    }
    for (i = 0; i < GF_COUNT; i++) {
        to->gfs[i] = g_junctionGfTable[i];
    }
    for (i = 0; i < JUNCTION_SLOT_SIZE; i++) {
        to->backup[i] = g_junctionBackup[i];
    }
    to->preview = g_junctionPreview;
}

static void port_sets_restore(const PortSetsState *from) {
    s32 i;
    for (i = 0; i < CHARACTER_COUNT; i++) {
        g_gameState.chars[i] = from->members[i];
        func_801F1B4C(i); /* which spells are junctioned, that the menu notes for itself */
        g_gameState.chars[i] = from->members[i];
        g_junctionChars[i] = from->entries[i];
    }
    for (i = 0; i < GF_COUNT; i++) {
        g_junctionGfTable[i] = from->gfs[i];
    }
    for (i = 0; i < JUNCTION_SLOT_SIZE; i++) {
        g_junctionBackup[i] = from->backup[i];
    }
    g_junctionPreview = from->preview;
}

static s32 port_sets_stock(s32 who, s32 spell) {
    const MagicSlot *m = g_gameState.chars[who].magic;
    s32 i;
    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        if (m[i].magicId == spell && m[i].quantity) {
            return m[i].quantity;
        }
    }
    return 0;
}

static s32 port_sets_uses(s32 who, s32 spell) {
    s32 i;
    for (i = 0; i < JUNCTION_COUNT; i++) {
        if (g_gameState.chars[who].junctions[i] == spell) {
            return 1;
        }
    }
    return 0;
}

/* Who has a Guardian Force: also somebody who can't be asked for it now, whom the junction menu doesn't look at. */
static s32 port_sets_owner(s32 gf) {
    s32 i;
    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (g_gameState.chars[i].exists & CHAR_FLAG_PRESENT && g_gameState.chars[i].junctedGfs >> gf & 1) {
            return i;
        }
    }
    return PORT_SETS_NOBODY;
}

static s32 port_sets_full(s32 who) {
    s32 i;
    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        if (g_gameState.chars[who].magic[i].magicId == 0) {
            return 0;
        }
    }
    return 1;
}

static void port_sets_moved(s32 spell, s32 from, s32 to, s32 count) {
    PortSetsMove *m = &port_sets_did.moves[port_sets_did.nmoves];
    m->spell = spell;
    m->from = from;
    m->to = to;
    m->count = count;
    port_sets_did.nmoves += port_sets_did.nmoves < JUNCTION_COUNT * 4 - 1;
}

/* The member has 32 other spells: the two change a whole place of their magic for another, as in the magic menu (func_801E626C). The one that
 * goes isn't in the set, the other hasn't got it, and the member has the fewest of it. */
static void port_sets_swap(const PortJunctionSet *set, s32 who, s32 from, s32 spell) {
    MagicSlot *own = g_gameState.chars[who].magic, *other = g_gameState.chars[from].magic, had;
    s32 i, j, gives = -1, takes = 0, stat = -1;
    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        s32 wanted = port_sets_stock(from, own[i].magicId);
        for (j = 0; j < JUNCTION_COUNT; j++) {
            wanted |= set->spells[j] == own[i].magicId;
        }
        if (!wanted && (gives < 0 || own[i].quantity < own[gives].quantity)) {
            gives = i;
        }
        takes = other[i].magicId == spell ? i : takes;
    }
    if (gives < 0) {
        return;
    }
    for (i = JUNCTION_COUNT - 1; i >= 0; i--) {
        stat = g_gameState.chars[from].junctions[i] == spell ? i : stat;
    }
    port_sets_moved(spell, from, who, other[takes].quantity);
    port_sets_moved(own[gives].magicId, who, from, own[gives].quantity);
    func_801F78D8(from, spell);
    func_801F78D8(who, own[gives].magicId);
    had = own[gives];
    own[gives] = other[takes];
    other[takes] = had;
    if (stat >= 0) {
        func_801F784C(from, had.magicId, stat); /* it takes the place of the other on the stat, where it can go there */
    }
}

/* Hand over what the member lacks of a spell, from those who don't use it first. */
static void port_sets_fetch(const PortJunctionSet *set, s32 who, s32 spell, s32 wanted, s32 way) {
    const s32 there = port_sets.there & ~(1 << who);
    s32 used, from;
    for (used = 0; used <= (way == PORT_SETS_ANY); used++) {
        for (from = 0; from < CHARACTER_COUNT; from++) {
            const s32 lacks = wanted - port_sets_stock(who, spell);
            s32 count = there >> from & 1 && port_sets_uses(from, spell) == used ? port_sets_stock(from, spell) : 0;
            count = count < lacks ? count : lacks;
            if (count > 0 && port_sets_full(who) && port_sets_stock(who, spell) == 0) {
                port_sets_swap(set, who, from, spell);
            } else if (count > 0) {
                count = func_801F7454(who, spell, count);
                func_801F75EC(from, spell, count);
                port_sets_moved(spell, from, who, count);
            }
        }
    }
}

static s32 port_sets_somebody_has(s32 spell) {
    s32 i;
    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (port_sets.there >> i & 1 && port_sets_stock(i, spell)) {
            return 1;
        }
    }
    return 0;
}

/* Put a set on the member, for good. */
static void port_sets_apply(const JunctionMenuCtx *ctx, const PortJunctionSet *set, s32 way) {
    const s32 who = ctx->charIdx, mask = port_sets.there;
    CharacterData *c = &g_gameState.chars[who];
    u16 hp[CHARACTER_COUNT];
    s32 i, open;
    port_sets_did.nmoves = 0;
    for (i = 0; i < CHARACTER_COUNT; i++) {
        hp[i] = g_gameState.chars[i].currentHp;
    }
    hp[who] = g_junctionChars[who].currentHp; /* as when they were chosen, as long as the menu is about them */
    for (i = 0; i < GF_COUNT; i++) {
        if (!(set->gfs >> i & 1)) {
            unjunctionGfAndRefresh(who, i);
        }
    }
    applyJunctedGfs(who);
    for (i = 0; i < GF_COUNT; i++) {
        const s32 owner = port_sets_owner(i);
        if (!(set->gfs >> i & 1) || !(ctx->discId >> i & 1) || owner == who || (owner != PORT_SETS_NOBODY && !(mask >> owner & 1))) {
            continue;
        }
        if (owner != PORT_SETS_NOBODY) {
            unjunctionGfAndRefresh(owner, i);
            applyJunctedGfs(owner);
        }
        junctionGfToChar(who, i);
        applyJunctedGfs(who);
    }

    for (i = 0; i < JUNCTION_COUNT; i++) {
        c->junctions[i] = 0;
    }
    open = func_801F7C20(g_junctionChars[who].availFlags);
    for (i = 0; i < JUNCTION_COUNT; i++) {
        const s32 spell = set->spells[i];
        port_sets_did.lacks[i] = PORT_SETS_FINE;
        if (spell == 0) {
            continue;
        }
        if (!(open >> i & 1) || !func_801F776C(spell, i)) {
            port_sets_did.lacks[i] = PORT_SETS_SHUT;
            continue;
        }
        if (way != PORT_SETS_OWN) {
            port_sets_fetch(set, who, spell, set->counts[i], way);
        }
        if (port_sets_stock(who, spell) == 0) {
            const s32 full = way != PORT_SETS_OWN && port_sets_full(who) && port_sets_somebody_has(spell);
            port_sets_did.lacks[i] = full ? PORT_SETS_ROOM : PORT_SETS_NONE;
            continue;
        }
        port_sets_did.lacks[i] = port_sets_stock(who, spell) < set->counts[i] ? PORT_SETS_FEWER : PORT_SETS_FINE;
        func_801F78D8(who, spell);
        c->junctions[i] = spell;
    }

    for (i = 0; i < CHAR_COMMAND_SLOT_COUNT - 1; i++) { /* the last isn't used */
        c->commands[i] = set->commands[i];
    }
    for (i = 0; i < CHAR_ABILITY_SLOT_COUNT; i++) {
        c->abilities[i] = set->abilities[i];
    }
    refreshJunctionState(who); /* takes away what no Guardian Force of theirs has learned, and what there is no slot for */

    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (mask >> i & 1 && i != who) {
            g_gameState.chars[i].currentHp = hp[i];
            func_801F1B4C(i);
            func_801F5190(i); /* no more HP than they can have now */
        }
    }
    c->currentHp = hp[who];
    func_801F1B4C(who);
    func_801F5190(who);
    port_junction_worked_out(who);
}

/* The menu as when it has just been opened for this member. */
static void port_sets_begin_menu(JunctionMenuCtx *ctx) {
    s32 i;
    initJunctionChars(ctx->parentParam);
    initJunctionGfTable();
    for (i = 0; i < CHARACTER_COUNT; i++) {
        rebuildJunctionFlags(i);
        refreshJunctionState(i);
    }
    snapshotJunctionPreview(ctx->charIdx);
    previewJunctionChange(ctx->charIdx, -1, -1, -1);
    buildMagicLookupTable(ctx->charIdx);
    initJunctionBackups(ctx->charIdx);
    ctx->unk4A = ctx->unk4E = ctx->unk50 = ctx->unk5E = ctx->unk61 = 0;
    ctx->state = 2;
    port_jnc_ordered = 0;
}

/* --- saying it -------------------------------------------------------------------------------------- */

static u8 *port_sets_add(u8 *to, const u8 *end, const u8 *text) {
    while (*text && to < end - 1) {
        *to++ = *text++;
    }
    *to = 0;
    return to;
}

/* Letters of the port's, a text of the game's, then the port's again. */
static void port_sets_join(u8 *to, const char *before, const u8 *name, const char *after, const u8 *second, const char *last) {
    const u8 *end = to + PORT_SETS_TEXT;
    u8 letters[PORT_SETS_TEXT];
    to = port_sets_add(to, end, port_letters(letters, before));
    to = port_sets_add(to, end, name);
    to = port_sets_add(to, end, port_letters(letters, after));
    to = port_sets_add(to, end, second);
    port_sets_add(to, end, port_letters(letters, last));
}

static const u8 port_sets_nothing[] = {0};

static PortSetsNote *port_sets_note(s32 colour, s32 icon, const char *before, const u8 *name, const char *after, const u8 *second, const char *last) {
    PortSetsNote *n = &port_sets.notes[port_sets.count];
    n->colour = colour;
    n->head = 0;
    n->icon = icon;
    n->number = PORT_SETS_NO_NUMBER;
    port_sets_join(n->text, before, name, after, second, last);
    port_sets.count += port_sets.count < PORT_SETS_NOTES - 1;
    return n;
}

/* A line for what follows it, which goes again when nothing does. */
static s32 port_sets_head(const u8 *name, const char *what, const u8 *other) {
    port_sets_note(7, 0, "", name, what, other, "")->head = 1;
    return port_sets.count;
}

static void port_sets_end(s32 head) {
    port_sets.count -= port_sets.count == head;
}

static u8 *port_sets_name(s32 who) {
    return getCharName(g_gameState.chars[who].characterId);
}

static s32 port_sets_icon(s32 slot) {
    return slot < PORT_JNC_STATS             ? D_801EEAD4[slot].labelId
           : slot == JUNCTION_ATK_ELEM       ? ICON_JUNCTION_ELEMENTAL_ATTACK
           : slot == JUNCTION_ATK_STATUS     ? ICON_JUNCTION_STATUS_ATTACK
           : slot < JUNCTION_DEF_STATUS_0    ? ICON_JUNCTION_ELEMENTAL_DEFENSE
                                             : ICON_JUNCTION_STATUS_DEFENSE;
}

static void port_sets_measure(s32 *stats) {
    s32 i;
    for (i = 0; i < PORT_JNC_STATS; i++) {
        stats[i] = port_junction_stat(&g_battleChars.chars[0], i);
    }
}

static void port_sets_numbers(s32 icon, s32 was, s32 is) {
    static u8 texts[2][8];
    char digits[8];
    s32 i, n, value;
    for (i = 0; i < 2; i++) {
        value = i ? is : was;
        for (n = value >= 1000 ? 4 : value >= 100 ? 3 : value >= 10 ? 2 : 1, digits[n] = 0; n > 0; value /= 10) {
            digits[--n] = '0' + value % 10;
        }
        port_letters(texts[i], digits);
    }
    port_sets_note(is > was ? 2 : is < was ? 3 : 7, icon, "", texts[0], is != was ? " to " : "", is != was ? texts[1] : port_sets_nothing, "");
}

/* What a set has in it. */
static void port_sets_tell_set(const PortJunctionSet *set) {
    s32 i;
    port_sets.count = 0;
    for (i = 0; i < GF_COUNT; i++) {
        if (set->gfs >> i & 1) {
            port_sets_note(getGfAvailabilityMask() >> i & 1 ? 7 : 1, ICON_JUNCTION_MARK, "", getMagicNamePtr(BATTLE_GF_ID_BASE + i), "", port_sets_nothing, "");
        }
    }
    for (i = 0; i < JUNCTION_COUNT; i++) {
        if (set->spells[i]) {
            port_sets_note(7, port_sets_icon(i), "", getMagicNamePtr(set->spells[i]), "", port_sets_nothing, "")->number = set->counts[i];
        }
    }
    for (i = 0; i < CHAR_COMMAND_SLOT_COUNT - 1; i++) {
        if (set->commands[i]) {
            port_sets_note(7, 0, "", getAbilityName(set->commands[i]), "", port_sets_nothing, "");
        }
    }
    for (i = 0; i < CHAR_ABILITY_SLOT_COUNT; i++) {
        if (set->abilities[i]) {
            port_sets_note(7, 0, "", getAbilityName(set->abilities[i]), "", port_sets_nothing, "");
        }
    }
}

static s32 port_sets_holds(const u8 *list, s32 count, s32 value) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (list[i] == value) {
            return 1;
        }
    }
    return 0;
}

/* The commands and the abilities that one of the two has and the other hasn't. */
static void port_sets_tell_abilities(const CharacterData *has, const CharacterData *not, s32 colour) {
    s32 i;
    for (i = 0; i < CHAR_COMMAND_SLOT_COUNT - 1; i++) {
        if (has->commands[i] && !port_sets_holds(not->commands, CHAR_COMMAND_SLOT_COUNT - 1, has->commands[i])) {
            port_sets_note(colour, 0, "", getAbilityName(has->commands[i]), "", port_sets_nothing, "");
        }
    }
    for (i = 0; i < CHAR_ABILITY_SLOT_COUNT; i++) {
        if (has->abilities[i] && !port_sets_holds(not->abilities, CHAR_ABILITY_SLOT_COUNT, has->abilities[i])) {
            port_sets_note(colour, 0, "", getAbilityName(has->abilities[i]), "", port_sets_nothing, "");
        }
    }
}

/* The Guardian Forces that one has more than the other, as far as they were with that member before, or with nobody. */
static void port_sets_tell_gfs(s32 less, s32 more, s32 from, s32 colour) {
    s32 i;
    for (i = 0; i < GF_COUNT; i++) {
        if ((more & ~less) >> i & 1 && port_sets.before.gfs[i].charIdx == from) {
            port_sets_note(colour, ICON_JUNCTION_MARK, "", getMagicNamePtr(BATTLE_GF_ID_BASE + i), "", port_sets_nothing, "");
        }
    }
}

/* The spells that one has handed to the other. */
static void port_sets_tell_moves(s32 from, s32 to, s32 colour) {
    s32 i;
    for (i = 0; i < port_sets_did.nmoves; i++) {
        const PortSetsMove *m = &port_sets_did.moves[i];
        if (m->from == from && m->to == to) {
            port_sets_note(colour, 0, "", getMagicNamePtr(m->spell), "", port_sets_nothing, "")->number = m->count;
        }
    }
}

/* Everything that the set has just changed, against port_sets.before. */
static void port_sets_tell_change(const JunctionMenuCtx *ctx, const PortJunctionSet *set, s32 way) {
    const s32 who = ctx->charIdx;
    const CharacterData *was = &port_sets.before.members[who], *is = &g_gameState.chars[who];
    s32 i, j, head, stats[PORT_JNC_STATS];
    port_sets.count = 0;
    if (!port_upper_shows()) { /* there they are beside this */
        port_sets_measure(stats);
        port_sets_head(port_sets_name(who), "", port_sets_nothing);
        for (i = 0; i < PORT_JNC_STATS; i++) {
            port_sets_numbers(port_sets_icon(i), port_sets.stats[who][i], stats[i]);
        }
    }

    for (j = 0; j < CHARACTER_COUNT; j++) {
        head = port_sets_head(port_sets_name(who), " gets from ", port_sets_name(j));
        port_sets_tell_gfs(was->junctedGfs, is->junctedGfs, j, 2);
        port_sets_tell_moves(j, who, 2);
        port_sets_end(head);
    }
    head = port_sets_head(port_sets_name(who), " gets", port_sets_nothing);
    port_sets_tell_gfs(was->junctedGfs, is->junctedGfs, PORT_SETS_NOBODY, 2);
    port_sets_tell_abilities(is, was, 2);
    port_sets_end(head);

    head = port_sets_head(port_sets_nothing, "Not as it was kept", port_sets_nothing);
    for (i = 0; i < GF_COUNT; i++) {
        if ((set->gfs & ~is->junctedGfs) >> i & 1) {
            const s32 owner = port_sets_owner(i);
            const s32 there = ctx->discId >> i & 1;
            port_sets_note(3, ICON_JUNCTION_MARK, "", there ? getMagicNamePtr(BATTLE_GF_ID_BASE + i) : port_sets_nothing,
                           there ? " stays with " : "A GF you do not have", there && owner != PORT_SETS_NOBODY ? port_sets_name(owner) : port_sets_nothing, "");
        }
    }
    for (i = 0; i < JUNCTION_COUNT; i++) {
        const s32 lacks = port_sets_did.lacks[i];
        if (lacks != PORT_SETS_FINE) {
            PortSetsNote *n = port_sets_note(lacks == PORT_SETS_FEWER ? 7 : 3, port_sets_icon(i), "", getMagicNamePtr(set->spells[i]),
                                             lacks == PORT_SETS_SHUT                              ? ": needs a GF"
                                             : lacks == PORT_SETS_ROOM                            ? ": no room"
                                             : lacks == PORT_SETS_FEWER                           ? ": only"
                                             : !port_sets_somebody_has(set->spells[i])            ? ": nobody has it"
                                             : way == PORT_SETS_OWN                               ? ": has none"
                                                                                                  : ": others use it",
                                             port_sets_nothing, "");
            n->number = lacks == PORT_SETS_FEWER ? port_sets_stock(who, set->spells[i]) : PORT_SETS_NO_NUMBER;
        }
    }
    for (i = 0; i < CHAR_COMMAND_SLOT_COUNT - 1; i++) {
        if (set->commands[i] && !port_sets_holds(is->commands, CHAR_COMMAND_SLOT_COUNT - 1, set->commands[i])) {
            port_sets_note(3, 0, "", getAbilityName(set->commands[i]), ": not learned", port_sets_nothing, "");
        }
    }
    for (i = 0; i < CHAR_ABILITY_SLOT_COUNT; i++) {
        if (set->abilities[i] && !port_sets_holds(is->abilities, CHAR_ABILITY_SLOT_COUNT, set->abilities[i])) {
            const s32 learned = g_availableAbilities[set->abilities[i] / 32] >> set->abilities[i] % 32 & 1;
            port_sets_note(3, 0, "", getAbilityName(set->abilities[i]), learned ? ": no slot" : ": not learned", port_sets_nothing, "");
        }
    }
    port_sets_end(head);

    head = port_sets_head(port_sets_name(who), " gives up", port_sets_nothing);
    port_sets_tell_gfs(is->junctedGfs, was->junctedGfs, who, 3);
    port_sets_tell_abilities(was, is, 3);
    port_sets_end(head);
    for (j = 0; j < CHARACTER_COUNT; j++) {
        head = port_sets_head(port_sets_name(who), " gives ", port_sets_name(j));
        port_sets_tell_moves(who, j, 3);
        port_sets_end(head);
    }

    for (j = 0; j < CHARACTER_COUNT; j++) {
        const CharacterData *had = &port_sets.before.members[j], *has = &g_gameState.chars[j];
        if (j == who || !(port_sets.there >> j & 1)) {
            continue;
        }
        head = port_sets_head(port_sets_name(j), " loses", port_sets_nothing);
        port_sets_tell_gfs(has->junctedGfs, had->junctedGfs, j, 3);
        for (i = 0; i < JUNCTION_COUNT; i++) { /* the slots against elements and statuses close up */
            const s32 spell = had->junctions[i];
            if (spell && !port_sets_uses(j, spell)) {
                port_sets_note(3, port_sets_icon(i), "", getMagicNamePtr(spell), "", port_sets_nothing, "");
            }
        }
        port_sets_tell_abilities(had, has, 3);
        func_801F5190(j);
        port_sets_measure(stats);
        for (i = 0; i < PORT_JNC_STATS; i++) {
            if (stats[i] != port_sets.stats[j][i]) {
                port_sets_numbers(port_sets_icon(i), port_sets.stats[j][i], stats[i]);
            }
        }
        port_sets_end(head);
    }
    func_801F5190(who); /* the upper screen has their numbers */
}

/* --- the screen ------------------------------------------------------------------------------------- */

#define PORT_SETS_X 24
#define PORT_SETS_Y 56
#define PORT_SETS_W 336
#define PORT_SETS_ROW 13
#define PORT_SETS_LIST_W 128
#define PORT_SETS_BOTTOM 214
#define PORT_SETS_HAND 14 /* from a window's edge */

static const PortJunctionSet *port_sets_chosen(void) {
    return &port_sets_kept()[port_sets.row];
}

/* The junctions of the member, to keep. Returns 0 when there are none. */
static s32 port_sets_take(PortJunctionSet *set, s32 who) {
    const CharacterData *c = &g_gameState.chars[who];
    s32 i, any = c->junctedGfs != 0;
    port_set_clear(set);
    set->used = 1;
    set->character = c->characterId;
    set->gfs = c->junctedGfs;
    for (i = 0; i < JUNCTION_COUNT; i++) {
        set->spells[i] = c->junctions[i];
        set->counts[i] = c->junctions[i] ? port_sets_stock(who, c->junctions[i]) : 0;
    }
    for (i = 0; i < CHAR_COMMAND_SLOT_COUNT - 1; i++) {
        set->commands[i] = c->commands[i];
    }
    for (i = 0; i < CHAR_ABILITY_SLOT_COUNT; i++) {
        set->abilities[i] = c->abilities[i];
    }
    return any;
}

static s32 port_sets_same_members(const CharacterData *a) {
    s32 i;
    for (i = 0; i < CHARACTER_COUNT; i++) {
        const u32 *x = (const u32 *)&a[i], *y = (const u32 *)&g_gameState.chars[i];
        if (!port_map_same((const s32 *)x, (const s32 *)y, sizeof *a / 4)) {
            return 0;
        }
    }
    return 1;
}

/* As the menu was when the list was opened, but with the numbers of now for the upper screen. */
static void port_sets_show_now(const JunctionMenuCtx *ctx) {
    port_sets_restore(&port_sets.before);
    func_801F5190(ctx->charIdx);
    port_junction_worked_out(ctx->charIdx);
    port_sets_restore(&port_sets.before);
    port_jnc_with = NULL;
}

/* Try the chosen set in one of the ways, for the notes and the upper screen, and put everything back. */
static void port_sets_try(const JunctionMenuCtx *ctx, s32 way) {
    static JunctionGfEntry with;
    const JunctionMenuEntry *has = &g_junctionChars[ctx->charIdx];
    port_sets_restore(&port_sets.before);
    port_sets_apply(ctx, port_sets_chosen(), way);
    port_sets_tell_change(ctx, port_sets_chosen(), way);
    port_junction_worked_out(ctx->charIdx);
    with.abilityFlags = has->availFlags;
    with.cmdSlotCount = has->abilityCount[0];
    with.ablSlotCount = has->abilityCount[1];
    port_jnc_with = &with;
    port_sets_restore(&port_sets.before);
}

/* Which lines a set's page has: a way to put it on only when it does something else than those before it. One way for each picture. */
static s32 port_sets_add_way(const JunctionMenuCtx *ctx) {
    static CharacterData ends[PORT_SETS_WAYS][CHARACTER_COUNT];
    static s32 tried, nends;
    s32 i, known = 0;
    if (port_sets.lines == 0) {
        tried = nends = 0;
    }
    port_sets_restore(&port_sets.before);
    port_sets_apply(ctx, port_sets_chosen(), tried);
    for (i = 0; i < nends; i++) {
        known |= port_sets_same_members(ends[i]);
    }
    if (!known) {
        for (i = 0; i < CHARACTER_COUNT; i++) {
            ends[nends][i] = g_gameState.chars[i];
        }
        nends++;
        port_sets.what[port_sets.lines++] = tried;
    }
    port_sets_restore(&port_sets.before);
    if (++tried < PORT_SETS_WAYS) {
        return 0;
    }
    port_sets.what[port_sets.lines++] = PORT_SETS_KEEP;
    port_sets.what[port_sets.lines++] = PORT_SETS_CLEAR;
    return 1;
}

static void port_sets_go(s32 state) {
    port_sets.state = state;
    port_sets.told_row = port_sets.told_line = -1;
    port_sets.page = 0;
}

static void port_sets_ask(const char *before, const u8 *name, const char *after) {
    port_sets_join(port_sets.question, before, name, after, port_sets_nothing, "");
    func_801F7148(port_sets.question, NULL, NULL, PORT_SETS_Y);
    port_sets.answer = 1; /* No, as the game's own questions have it */
    port_sets.state = PORT_SETS_ASK;
}

static void port_sets_open(JunctionMenuCtx *ctx) {
    const s32 who = ctx->charIdx;
    s32 i;
    sendSpuCommand(2);
    port_sets.there = ctx->parentParam;
    port_sets_save(&port_sets.opened);
    restoreCommandAbilityBackup(who, 1); /* what the menu does when it goes to another member */
    syncCharacterHp(who);
    applyJunctedGfs(who);
    snapshotJunctionPreview(who);
    port_sets_save(&port_sets.before);
    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (g_gameState.chars[i].exists & CHAR_FLAG_PRESENT) {
            func_801F5190(i);
            port_sets_measure(port_sets.stats[i]);
        }
    }
    port_sets_show_now(ctx);
    port_sets_go(PORT_SETS_LIST);
}

/* Back to the menu, which goes on where it was. */
static void port_sets_leave(JunctionMenuCtx *ctx) {
    port_sets_show_now(ctx);
    port_sets_restore(&port_sets.opened);
    snapshotJunctionPreview(ctx->charIdx);
    port_sets_restore(&port_sets.opened);
    port_sets.state = PORT_SETS_CLOSED;
}

static void port_sets_put_on(JunctionMenuCtx *ctx, s32 way) {
    playSoundEffect(0x11);
    port_sets_restore(&port_sets.before);
    port_sets_apply(ctx, port_sets_chosen(), way);
    port_jnc_with = NULL;
    port_sets_begin_menu(ctx);
    port_sets.state = PORT_SETS_CLOSED;
}

static void port_sets_store(const PortJunctionSet *set) {
    playSoundEffect(0x11);
    port_sets_kept()[port_sets.row] = *set;
    port_sets_write();
    port_sets_go(PORT_SETS_LIST);
}

static void port_sets_say_where(void) {
    s32 i;
    port_jnc_sets[0] = port_sets.state;
    port_jnc_sets[1] = port_sets.row;
    port_jnc_sets[2] = port_sets.line;
    port_jnc_sets[3] = port_sets.told_line < 0 ? 0 : port_sets.lines;
    port_jnc_sets[4] = port_sets.page;
    port_jnc_sets[5] = port_sets.pages;
    port_jnc_sets[6] = port_sets.count;
    for (i = 0; i < PORT_SETS_LINES; i++) {
        port_jnc_sets[7 + i] = i < port_sets.lines ? port_sets.what[i] : -1;
    }
}

static s32 port_sets_step(JunctionMenuCtx *ctx, s32 repeat, s32 pressed) {
    const s32 who = ctx->charIdx;
    PortJunctionSet *set;
    s32 what;
    if (port_sets.state == PORT_SETS_CLOSED) {
        if (!port_sets_on || g_junctionMenuActive || ctx->state != 3 ||
            !((pressed | port_touch_square(PORT_SQUARE_SETS)) & PADRleft) || pressed & (PADL1 | PADR1 | PADRdown | PADRup)) {
            return 0;
        }
        port_sets.row = CLAMP(port_sets.row, 0, PORT_SETS - 1);
        port_sets_open(ctx);
    }
    set = &port_sets_kept()[port_sets.row];
    if (port_sets.pages > 1 && port_sets.state != PORT_SETS_ASK && repeat & (PADLleft | PADLright)) {
        sendSpuCommand(1);
        port_sets.page = (port_sets.page + (repeat & PADLleft ? port_sets.pages - 1 : 1)) % port_sets.pages;
    }
    switch (port_sets.state) {
    case PORT_SETS_LIST:
        port_sets.row = func_801F6768(repeat, PORT_SETS, port_sets.row);
        set = &port_sets_kept()[port_sets.row];
        if (port_sets.told_row != port_sets.row) {
            port_sets.told_row = port_sets.row;
            port_sets.page = port_sets.count = 0;
            if (set->used) {
                port_sets_tell_set(set);
            }
            port_letters(port_sets.help, set->used ? "Put it on, keep another one here, or clear it" : "Keep the junctions of this member here");
        }
        func_801F0994(0, PORT_SETS_X + PORT_SETS_HAND, PORT_SETS_Y + 7 + port_sets.row * PORT_SETS_ROW);
        if (pressed & PADRup) {
            sendSpuCommand(3);
            port_sets_leave(ctx);
            return 1;
        }
        if (pressed & PADRdown) {
            PortJunctionSet kept;
            if (set->used) {
                sendSpuCommand(2);
                port_sets_go(PORT_SETS_ONE);
                port_sets.line = port_sets.lines = 0;
                port_sets.count = 0;
            } else if (port_sets_take(&kept, who)) {
                port_sets_store(&kept);
            } else {
                sendSpuCommand(5); /* they have nothing to keep */
            }
        }
        break;
    case PORT_SETS_ONE:
        if (port_sets.told_line < 0 && !(port_sets.lines > 0 && port_sets.what[port_sets.lines - 1] == PORT_SETS_CLEAR)) {
            port_sets_add_way(ctx);
            break;
        }
        port_sets.line = func_801F6768(repeat, port_sets.lines, port_sets.line);
        what = port_sets.what[port_sets.line];
        if (port_sets.told_line != port_sets.line) {
            port_sets.told_line = port_sets.line;
            port_sets.page = 0;
            if (what < PORT_SETS_WAYS) {
                port_sets_try(ctx, what);
                port_letters(port_sets.help, what == PORT_SETS_UNUSED ? "Spells come from those who do not use them"
                                             : what == PORT_SETS_ANY  ? "Spells come from anyone who has them"
                                                                      : "Nobody gives a spell away");
            } else {
                PortJunctionSet kept;
                port_sets_show_now(ctx);
                port_sets.count = 0;
                if (what == PORT_SETS_KEEP) {
                    port_sets_take(&kept, who);
                    port_sets_tell_set(&kept);
                }
                port_letters(port_sets.help, what == PORT_SETS_KEEP ? "What this set has now is lost" : "The set is lost, and nobody changes");
            }
        }
        func_801F0994(0, PORT_SETS_X + PORT_SETS_HAND, PORT_SETS_Y + 7 + port_sets.line * PORT_SETS_ROW);
        if (pressed & PADRup) {
            sendSpuCommand(3);
            port_sets_show_now(ctx);
            port_sets_go(PORT_SETS_LIST);
        } else if (pressed & PADRdown) {
            sendSpuCommand(2);
            if (what < PORT_SETS_WAYS) {
                port_sets_ask("Put this set on ", port_sets_name(who), "?");
            } else if (what == PORT_SETS_KEEP) {
                port_sets_ask("Keep the junctions of ", port_sets_name(who), " instead?");
            } else {
                port_sets_ask("Clear this set?", port_sets_nothing, "");
            }
        }
        break;
    case PORT_SETS_ASK:
        port_sets.answer = func_801F6768(repeat, 2, port_sets.answer);
        func_801F6F88(port_sets.answer);
        what = port_sets.what[port_sets.line];
        if (pressed & PADRup || (pressed & PADRdown && port_sets.answer)) {
            sendSpuCommand(3);
            port_sets.state = PORT_SETS_ONE;
        } else if (pressed & PADRdown) {
            PortJunctionSet kept;
            if (what < PORT_SETS_WAYS) {
                port_sets_put_on(ctx, what);
            } else if (what == PORT_SETS_CLEAR) {
                port_set_clear(&kept);
                port_sets_store(&kept);
            } else if (port_sets_take(&kept, who)) {
                port_sets_store(&kept);
            } else {
                sendSpuCommand(5);
                port_sets.state = PORT_SETS_ONE;
            }
        }
        break;
    }
    return 1;
}

/* Once for each picture of the junction menu, before it does anything itself. Returns 1 while the sets have the screen. */
static s32 port_sets_update(JunctionMenuCtx *ctx, s32 repeat, s32 pressed) {
    const s32 there = port_sets_step(ctx, repeat, pressed);
    port_sets_say_where();
    return there;
}

static void *port_sets_window(void *ot, void *prim, s32 x, s32 y, s32 w, s32 h, s32 icon) {
    MenuDisplayConfig *window = &g_menuDisplayCfg;
    window->iconType = icon;
    window->iconSubType = 0;
    window->windowBackgroundRect.x = x;
    window->windowBackgroundRect.y = y;
    window->windowBackgroundRect.w = w;
    window->windowBackgroundRect.h = h;
    return DrawMenuWindow(ot, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *port_sets_number(void *ot, void *prim, s32 right, s32 y, s32 number, s32 colour) {
    return drawNumberMenuTint(ot, prim, y << 16 | (right & 0xFFFF), number, colour);
}

/* The notes in a window, in so many columns, with the page that shows. */
static void *port_sets_draw_notes(void *ot, void *prim, s32 x, s32 y, s32 w, s32 h, s32 columns) {
    const s32 high = (h - 14) / PORT_SETS_ROW, column_w = (w - 16) / columns, page = port_sets.page;
    s32 i, at = 0;
    for (i = 0; i < port_sets.count; i++, at++) {
        const PortSetsNote *n = &port_sets.notes[i];
        at += n->head && at % high == high - 1; /* not alone at the end of a column */
        if (at / (high * columns) == page) {
            const s32 left = x + 10 + at / high % columns * column_w, line = y + 7 + at % high * PORT_SETS_ROW;
            if (n->icon) {
                prim = n->icon == ICON_JUNCTION_MARK ? drawIcon(ot, prim, n->icon, left, line, g_menuTint[MENU_TINT_NORMAL])
                                                     : drawIconClut(ot, prim, n->icon, left, line, g_menuTint[MENU_TINT_NORMAL], 0x80);
            }
            prim = func_801F0FEC(ot, prim, left + (n->icon == ICON_JUNCTION_MARK ? 13 : n->icon ? 22 : 0), line, (u8 *)n->text, n->colour);
            if (n->number != PORT_SETS_NO_NUMBER) {
                prim = port_sets_number(ot, prim, left + column_w - 12, line, n->number, n->colour);
            }
        }
    }
    port_sets.pages = (at + high * columns - 1) / (high * columns);
    if (port_sets.pages > 1) {
        g_menuDisplayCfg.windowBackgroundRect.x = x;
        g_menuDisplayCfg.windowBackgroundRect.y = y;
        g_menuDisplayCfg.windowBackgroundRect.w = w;
        g_menuDisplayCfg.windowBackgroundRect.h = h;
        prim = func_801F5F60(ot, prim, g_menuTint[MENU_TINT_NORMAL], 3);
        port_touch_window(x, y, w, h, 1);
    }
    return port_sets_window(ot, prim, x, y, w, h, 0);
}

/* The sets in place of the junction menu. */
static void *port_sets_draw(const JunctionMenuCtx *ctx, void *ot, void *prim) {
    static const char *const ways[PORT_SETS_LINES] = {"Put it on, with spells not in use", "Put it on, with all the spells it needs",
                                                      "Put it on, with own spells only", "Keep the junctions of ", "Clear this set"};
    u8 text[PORT_SETS_TEXT];
    const PortJunctionSet *set;
    s32 i, y = PORT_SETS_Y;
    if (port_sets.state == PORT_SETS_ASK) {
        prim = func_801F6FE4(ot, prim, 0, ONE);
    }
    if (port_sets.state == PORT_SETS_LIST) {
        const s32 h = PORT_SETS * PORT_SETS_ROW + 14;
        for (i = 0; i < PORT_SETS; i++) {
            set = &port_sets_kept()[i];
            prim = port_sets_number(ot, prim, PORT_SETS_X + 22, y + 7 + i * PORT_SETS_ROW, i + 1, set->used ? 7 : 1);
            prim = func_801F0FEC(ot, prim, PORT_SETS_X + 32, y + 7 + i * PORT_SETS_ROW,
                                 set->used ? getCharName(set->character) : port_letters(text, "----"), set->used ? 7 : 1);
        }
        prim = port_sets_window(ot, prim, PORT_SETS_X, y, PORT_SETS_LIST_W, h, 0);
        prim = port_sets_draw_notes(ot, prim, PORT_SETS_X + PORT_SETS_LIST_W, y, PORT_SETS_W - PORT_SETS_LIST_W, PORT_SETS_BOTTOM - y, 1);
        port_sets_join(text, "Junction sets", port_sets_nothing, "", port_sets_nothing, "");
    } else {
        const s32 lines = port_sets.lines ? port_sets.lines : 1, h = lines * PORT_SETS_ROW + 14;
        const s32 done = port_sets.what[lines - 1] == PORT_SETS_CLEAR && port_sets.lines;
        s32 nways = 0;
        for (i = 0; i < port_sets.lines; i++) {
            nways += port_sets.what[i] < PORT_SETS_WAYS;
        }
        for (i = 0; i < port_sets.lines && done; i++) {
            const s32 what = port_sets.what[i];
            if (what < PORT_SETS_WAYS && nways == 1) {
                port_letters(text, "Put it on");
            } else {
                port_sets_join(text, ways[what], what == PORT_SETS_KEEP ? port_sets_name(ctx->charIdx) : port_sets_nothing,
                               what == PORT_SETS_KEEP ? " here instead" : "", port_sets_nothing, "");
            }
            prim = func_801F0FEC(ot, prim, PORT_SETS_X + PORT_SETS_HAND, y + 7 + i * PORT_SETS_ROW, text, 7);
        }
        prim = port_sets_window(ot, prim, PORT_SETS_X, y, PORT_SETS_W, h, 0);
        if (done) {
            prim = port_sets_draw_notes(ot, prim, PORT_SETS_X, y + h, PORT_SETS_W, PORT_SETS_BOTTOM - y - h, 2);
        }
        set = port_sets_chosen();
        {
            char number[] = {'S', 'e', 't', ' ', (char)('1' + port_sets.row), ':', ' ', 0};
            port_sets_join(text, number, getCharName(set->character), "", port_sets_nothing, "");
        }
    }
    prim = func_801F0FEC(ot, prim, PORT_SETS_X + 12, 14, text, 7);
    prim = port_sets_window(ot, prim, PORT_SETS_X, 10, 244, 18, 0);
    prim = func_801F0FEC(ot, prim, PORT_SETS_X + 16, 38, port_sets.help, 7);
    return port_sets_window(ot, prim, PORT_SETS_X + 6, 29, 324, 26, ICON_HELP);
}

#endif
