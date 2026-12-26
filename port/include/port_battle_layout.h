/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * A layout for a battle's windows that fills the lower screen, in the game's own windows, letters and colours. The build
 * includes this in port_touch_battle.h, which says what can be touched and what the stylus does: here is where each thing
 * is, and how it looks. The party is across the top, a row each. Below are four lines, large enough for a thumb, of one
 * column or two: the commands, a list, or the names of the targets.
 *
 * It only reads the game's memory. It makes the layer again only when something in it is new.
 */
#ifndef PORT_BATTLE_LAYOUT_H
#define PORT_BATTLE_LAYOUT_H

#define PORT_LAYOUT_STAYS 12 /* what was there stays for so many vblanks, until the next window is open */

#define PORT_LAYOUT_NAME_END 118 /* where the names in the party's rows end, next to the HP */
#define PORT_LAYOUT_BAR_X 182
#define PORT_LAYOUT_BAR_W 124
#define PORT_LAYOUT_BAR_H 5

u8 *func_800D3708(s32 a0);
extern u32 D_800EC9BC[], D_800EC9CC[], D_800EC9DC[], D_800EC9EC[]; /* the gauges' colours, by the member's state */

/* What the two layers show: the windows with what is written there, and what moves, which are the gauges and the hands.
 * There are only words and pairs of halves in these, so that all of it can be compared. */
typedef struct {
    s32 there, active, name, digits, clut, gf;
    s32 most, status; /* or 0: in place of the gauge, the highest HP, or the name of a state the member is in */
} PortLayoutMember;

typedef struct {
    s32 brightness, kind, count;
    PortLayoutMember members[3];
    PortBattleArea areas[PORT_BATTLE_AREAS];
    PortBattleLabel labels[PORT_BATTLE_AREAS];
} PortLayoutShown;

typedef struct {
    s32 there, bar; /* there is 2 while the member's row shows something else in its place */
    u32 colour[2];
} PortLayoutBar;

typedef struct {
    s32 brightness;
    PortLayoutBar bars[3];
    s32 hands[PORT_BATTLE_AREAS];
} PortLayoutMoves;

static u32 *port_layout_ot; /* two entries, windows and what is in them, and then the packets */
static TSPRT *port_layout_at;

static void port_layout_list(void) {
    port_layout_ot = port_battle_list;
    ClearOTag(port_layout_ot, 2);
    port_layout_at = (TSPRT *)&port_layout_ot[2];
}

static void port_layout_flush(void) {
    port_layer_draw(port_layout_ot);
    port_layout_list();
}

static void port_layout_window(s32 x, s32 y, s32 w, s32 h, u32 colour) {
    RECT r;
    setRECT(&r, x, y, w, h);
    port_layout_at = (TSPRT *)func_8002B898(port_layout_ot, (DR_AREA *)port_layout_at, &r, colour);
    for (; h > 0; h -= 32) { /* in slices, as in port_field_map.h */
        r.h = h < 32 ? h : 32;
        port_layout_at = (TSPRT *)func_8002B8BC(port_layout_ot, (DR_AREA *)port_layout_at, &r, colour, 8);
        r.y += 32;
    }
}

static void port_layout_icon(s32 x, s32 y, s32 icon, u32 colour, s32 clut) {
    port_layout_at = drawIconClut(&port_layout_ot[1], port_layout_at, icon, x, y, colour, clut);
}

static void port_layout_tile(s32 x, s32 y, s32 w, s32 h, u32 colour) {
    TILE *t = (TILE *)port_layout_at;
    setTile(t);
    *(u32 *)&t->r0 = 0x60 << 24 | colour;
    setXY0(t, x, y);
    setWH(t, w, h);
    addPrim(&port_layout_ot[1], t);
    port_layout_at = (TSPRT *)(t + 1);
}

/* A colour made darker, of 0x80 as it is. */
static u32 port_layout_shade(u32 colour, s32 of) {
    u32 out = 0;
    s32 i;
    for (i = 0; i < 24; i += 8) {
        out |= (u32)CLAMP((s32)(colour >> i & 0xFF) * of / 0x80, 0, 0xFF) << i;
    }
    return out;
}

/* A colour of the game's gauges as it looks over a dark part of a fight: half of it, or all, over a dark grey. */
static u32 port_layout_mixed(u32 colour, s32 full) {
    u32 out = 0;
    s32 i;
    for (i = 0; i < 24; i += 8) {
        const u32 c = colour >> i & 0xFF, mixed = full ? c + PORT_BATTLE_GREY : (c + PORT_BATTLE_GREY) / 2;
        out |= (mixed > 0xFF ? 0xFF : mixed) << i;
    }
    return out;
}

static void port_layout_draw_bar(const PortLayoutBar *m, s32 y, u32 brightness) {
    const u32 grey = PORT_BATTLE_GREY << 16 | PORT_BATTLE_GREY << 8 | PORT_BATTLE_GREY;
    const u32 dark = port_layout_shade(0x382C28, brightness & 0xFF), light = port_layout_shade(0x707070, brightness & 0xFF);
    const s32 x = PORT_LAYOUT_BAR_X;
    POLY_G4 *p;
    port_layout_tile(x - 1, y - 1, PORT_LAYOUT_BAR_W + 2, 1, dark); /* the edge, dark above and light below */
    port_layout_tile(x - 1, y, 1, PORT_LAYOUT_BAR_H + 1, dark);
    port_layout_tile(x, y + PORT_LAYOUT_BAR_H, PORT_LAYOUT_BAR_W + 1, 1, light);
    port_layout_tile(x + PORT_LAYOUT_BAR_W, y, 1, PORT_LAYOUT_BAR_H, light);
    if (m->bar) {
        p = (POLY_G4 *)port_layout_at;
        setPolyG4(p);
        *(u32 *)&p->r0 = *(u32 *)&p->r2 = 0x38 << 24 | port_layout_shade(m->colour[0], brightness & 0xFF);
        *(u32 *)&p->r1 = *(u32 *)&p->r3 = 0x38 << 24 | port_layout_shade(m->colour[1], brightness & 0xFF);
        setXYWH(p, x, y, m->bar, PORT_LAYOUT_BAR_H);
        addPrim(&port_layout_ot[1], p);
        port_layout_at = (TSPRT *)(p + 1);
    }
    if (m->bar < PORT_LAYOUT_BAR_W) {
        port_layout_tile(x + m->bar, y, PORT_LAYOUT_BAR_W - m->bar, PORT_LAYOUT_BAR_H, port_layout_shade(grey, brightness & 0xFF));
    }
}

/* What there is to say of a member: as func_800D1A20 and what draws the game's own row have it. */
static void port_layout_member(PortLayoutMember *out, PortLayoutBar *bar, s32 i) {
    const D_80103420_Struct *m = &D_80103420[i];
    const BattleCharData *c = &g_battleChars.chars[m->unk48];
    const func_800D1940_view *hp;
    s32 full, now, most;
    if (m->unk49 != 1 || m->unk50 == 0) {
        return;
    }
    out->there = bar->there = 1;
    out->gf = (m->unk3E & 1) != 0 && D_80103240.unk2 <= 0; /* a target is the member, not their Guardian Force */
    out->active = func_800D4110() == m->unk48;
    out->name = out->gf ? (s32)m->unk4 : m->unk48;
    hp = &m->unk14[out->gf];
    out->digits = hp->unk10[0] | hp->unk10[1] << 8 | hp->unk10[2] << 16 | hp->unk10[3] << 24;
    out->clut = hp->unk4 >> 12 == 0 ? 0xC0 : (hp->unkA < hp->unk8 >> 2) << 8;
    if (D_80103240.unk2 > 0) { /* func_800D3A00: the window that the original has over the gauges just then */
        const s32 bit = m->unk52, states = bit >= 32 ? m->unk10 : m->unkC;
        const u8 *digits = m->unk14[0].unkC;
        bar->there = 2;
        if (D_80103240.unk6 == 0) {
            out->most = digits[0] | digits[1] << 8 | digits[2] << 16 | digits[3] << 24;
        } else if (states >> bit % 32 & 1) {
            out->status = (s32)func_800D3708(bit);
        }
    }
    now = out->gf ? c->summoningTimeLeft : c->currentAtb;
    most = out->gf ? c->summoningTime : c->maxAtb;
    bar->bar = most > 0 ? CLAMP(now / (most / 256 + 1) * PORT_LAYOUT_BAR_W / (most / (most / 256 + 1)), 0, PORT_LAYOUT_BAR_W) : 0;
    if (m->unk40 >= 48 && !out->gf) {
        bar->bar = PORT_LAYOUT_BAR_W;
    }
    full = bar->bar == PORT_LAYOUT_BAR_W && !out->gf;
    bar->colour[0] = out->gf ? 0xFF0000 : port_layout_mixed(func_800D261C(full ? D_800EC9DC : D_800EC9BC, m->unk10, 0x80) & 0xFFFFFF, full);
    bar->colour[1] = out->gf ? 0xEEF1F2 : port_layout_mixed(func_800D261C(full ? D_800EC9EC : D_800EC9CC, m->unk10, 0x80) & 0xFFFFFF, full);
}

static void port_layout_draw_member(const PortLayoutMember *m, s32 row, u32 colour) {
    const s32 y = row * PORT_LAYOUT_PARTY;
    s32 i;
    port_layout_window(0, y, PORT_LAYOUT_W, PORT_LAYOUT_PARTY, port_layout_shade(colour, m->active ? 0xB0 : 0x68));
    if (m->gf) {
        const s32 x = PORT_LAYOUT_NAME_END - (getTextSize((u8 *)m->name) & 0xFFFF); /* the width, in the low half */
        port_layout_at = func_800CEE34(&port_layout_ot[1], port_layout_at, x, y + 5, (u8 *)m->name, 7);
    } else {
        port_layout_icon(PORT_LAYOUT_NAME_END - 96, y + 3, ICON_PARTY_NAME_0 + m->name, colour, m->clut == 0xC0 ? 320 : 0);
    }
    for (i = 0; i < 4; i++) {
        const s32 digit = m->digits >> i * 8 & 0xFF;
        if (digit < 0x6A) {
            port_layout_icon(128 + i * 8, y + 3, digit, colour, m->clut);
        }
    }
    if (m->most) {
        port_layout_icon(161, y + 3, 0x6B, colour, 0); /* the stroke between the two */
        for (i = 0; i < 4; i++) {
            const s32 digit = m->most >> i * 8 & 0xFF;
            if (digit < 0x6A) {
                port_layout_icon(171 + i * 8, y + 3, digit, colour, m->clut == 0xC0 ? 0xC0 : 0);
            }
        }
    } else if (m->status) {
        port_layout_at = func_800CEE34(&port_layout_ot[1], port_layout_at, PORT_LAYOUT_BAR_X, y + 5, (u8 *)m->status, 7);
    }
}

static void port_layout_draw_area(const PortLayoutShown *shown, s32 i) {
    const PortBattleArea *a = &shown->areas[i];
    const PortBattleLabel *l = &shown->labels[i];
    const u32 colour = shown->brightness;
    const s32 y = a->y + (a->h - 12) / 2;
    if (a->what != PORT_LIMIT && l->name == NULL) {
        return; /* a member's row, which is there already */
    }
    port_layout_window(a->x, a->y, a->w, a->h, port_layout_shade(colour, a->what >= PORT_SHOWN ? 0x68 : 0x80));
    if (a->what == PORT_LIMIT) {
        port_layout_icon(a->x + a->w / 2 - 4, y, 6, colour, 0);
        return;
    }
    port_layout_at = func_800CEE34(&port_layout_ot[1], port_layout_at, a->x + 30, y, (u8 *)l->name, l->colour);
    if (l->mark) {
        port_layout_icon(a->x + a->w - 46, y, 0xC0, colour, 0);
    }
    if (l->number >= 0) {
        port_layout_at = (TSPRT *)drawNumber((P_TAG *)&port_layout_ot[1], (SPRT *)port_layout_at, y << 16 | (a->x + a->w - 14), l->number, colour, l->colour);
    }
}

static s32 port_layout_differs(const void *a, const void *b, s32 size) {
    s32 i;
    for (i = 0; i < size / 4; i++) {
        if (((const u32 *)a)[i] != ((const u32 *)b)[i]) {
            return 1;
        }
    }
    return 0;
}

/* Once for each vblank of the battle's list. Again is for a layer that may not show what it did. */
static void port_layout_draw(s32 again) {
    static const PortLayoutShown nothing;
    static const PortLayoutMoves nothing_moves;
    static PortLayoutShown was;
    static PortLayoutMoves was_moves;
    static s32 gone;
    const PortBattlePad *pad = PORT_BATTLE_PAD;
    const PortBattleSight *sight = &port_battle.now;
    PortLayoutShown now = nothing;
    PortLayoutMoves moves = nothing_moves;
    s32 i, row, windows;
    if (port_battle_flags(pad) == BATTLE_SCRATCH_UNK1E_FLAG_UNK40) {
        now.brightness = moves.brightness = pad->colour;
        for (i = row = 0; i < 3; i++) {
            port_layout_member(&now.members[i], &moves.bars[i], i);
        }
        gone = sight->kind == PORT_NOTHING ? gone + 1 : 0;
        if (gone == 0) {
            now.kind = sight->kind;
            now.count = sight->count;
            for (i = 0; i < sight->count; i++) {
                const PortBattleArea *a = &sight->areas[i];
                now.areas[i] = *a;
                now.labels[i] = sight->labels[i];
                if ((a->what == PORT_ROW && sight->labels[i].name && sight->cursor >> a->which % 32 & 1) || a->what == PORT_SHOWN_HERE) {
                    moves.hands[i] = (a->y + a->h / 2 - 8) << 16 | (a->x + 6);
                }
            }
        } else if (gone <= PORT_LAYOUT_STAYS) {
            now.kind = was.kind;
            now.count = was.count;
            for (i = 0; i < was.count; i++) {
                now.areas[i] = was.areas[i];
                now.labels[i] = was.labels[i];
            }
        }
    }
    windows = again || port_layout_differs(&now, &was, sizeof now);
    if (windows && port_layer_begin(PORT_LAYER_STILL, NULL, NULL) == 0) {
        was = now;
        port_layout_list();
        for (i = row = 0; i < 3; i++) {
            if (now.members[i].there) {
                port_layout_draw_member(&now.members[i], row++, now.brightness);
                port_layout_flush();
            }
        }
        for (i = 0; i < now.count; i++) {
            port_layout_draw_area(&now, i);
            port_layout_flush();
        }
        port_layer_end();
    }
    if ((again || port_layout_differs(&moves, &was_moves, sizeof moves)) && port_layer_begin(PORT_LAYER_MOVING, NULL, NULL) == 0) {
        was_moves = moves;
        port_layout_list();
        for (i = row = 0; i < 3; i++) {
            if (moves.bars[i].there == 1) {
                port_layout_draw_bar(&moves.bars[i], row * PORT_LAYOUT_PARTY + 9, moves.brightness);
            }
            row += moves.bars[i].there != 0;
        }
        for (i = 0; i < PORT_BATTLE_AREAS; i++) {
            if (moves.hands[i]) {
                port_layout_icon(moves.hands[i] & 0xFFFF, moves.hands[i] >> 16, 0, moves.brightness, 0);
            }
        }
        port_layout_flush();
        port_layer_end();
    }
}

#endif
