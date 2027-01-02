/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What the upper screen shows while the Guardian Forces' menu is on the lower one: on the page with all of them, which junctions each
 * has and what it learns, and for a single one all that it has learned, with the painting from its card. The build includes this in its
 * copy of src/menu/menugf/menugf.c (port/config/patches.txt).
 *
 * Everything is read from the game's own data, g_gameState and g_kernel, and drawn with its windows, letters and icons. The layer is
 * drawn again only when something in it is new.
 */
#ifndef PORT_GF_H
#define PORT_GF_H

#include "ability.h"
#include "imgtoc.h"
#include "kernel.h"
#include "port_map_side.h"

extern u32 g_mngrpFileTable[][2]; /* src/overlay.c has it to itself */

#define PORT_GF_STATS 9 /* HP-J to Luck-J, in the order of the abilities and of the labels */
#define PORT_GF_KINDS 4 /* what attacks with and protects from elements and statuses */
#define PORT_GF_JUNCTIONS (PORT_GF_STATS + PORT_GF_KINDS)
#define PORT_GF_LINE 13
#define PORT_GF_LEFT 124 /* the window with the painting */
#define PORT_GF_LEARNS_H 42
#define PORT_GF_JUNCTIONS_H 64
#define PORT_GF_LEARNS_X 305 /* among all, the window with what each learns */
#define PORT_GF_PICTURE 116

/* There are only words in these, so that all of it can be compared. */
typedef struct {
    s32 brightness, gf, hand; /* the one on the page of its own, or -1, and the one that the hand points at among all */
    s32 learning[GF_COUNT], ap[GF_COUNT], owned;
    u32 learned[GF_COUNT][4];
    s32 level, hp, max_hp, with;
} PortGfShown;

/* The better ones first. */
static const u8 port_gf_kinds[PORT_GF_KINDS][3] = {
    {ABILITY_ELEM_ATK_J}, {ABILITY_ELEM_DEF_J4, ABILITY_ELEM_DEF_J2, ABILITY_ELEM_DEF_J},
    {ABILITY_ST_ATK_J}, {ABILITY_ST_DEF_J4, ABILITY_ST_DEF_J2, ABILITY_ST_DEF_J}};
static const s16 port_gf_icons[PORT_GF_KINDS] = {ICON_JUNCTION_ELEMENTAL_ATTACK, ICON_JUNCTION_ELEMENTAL_DEFENSE,
                                                 ICON_JUNCTION_STATUS_ATTACK, ICON_JUNCTION_STATUS_DEFENSE};

static s32 port_gf_has(const PortGfShown *s, s32 gf, s32 ability) {
    return s->learned[gf][ability / 32] >> ability % 32 & 1;
}

/* What the game's own list has for the Guardian Force: what it has learned, and what it can learn at its level and after the others. The
 * rest is left out here too. */
static u32 port_gf_listed[4];

static void port_gf_list(s32 gf) {
    static AbilityListEntry entries[128];
    s32 count = func_800369CC(gf, entries, 1);
    port_gf_listed[0] = port_gf_listed[1] = port_gf_listed[2] = port_gf_listed[3] = 0;
    while (count-- > 0) {
        port_gf_listed[entries[count].slotIndex / 32] |= 1u << entries[count].slotIndex % 32;
    }
}

static s32 port_gf_can(s32 ability) {
    return ability && port_gf_listed[ability / 32] >> ability % 32 & 1;
}

/* Where the Guardian Force has that ability among those it can learn, or -1. */
static s32 port_gf_place(s32 gf, s32 ability) {
    s32 i;
    for (i = 0; i < GF_ABILITY_SLOT_COUNT; i++) {
        if (ability && g_kernel.junctionableGfs[gf].abilities[i].abilityId == ability) {
            return i;
        }
    }
    return -1;
}

/* How much AP an ability takes, as func_801E7480 finds it. */
static s32 port_gf_cost(s32 ability) {
    const AbilityCategoryInfo *info = &D_80053C3C[getAbilityCategory(ability)];
    return ((const AbilityEntry *)((const u8 *)&g_kernel + info->dataOffset + info->stride * (ability - info->startIndex)))->cap;
}

static void port_gf_now(PortGfShown *now, const func_801E6BB8_arg0 *menu) {
    s32 i, j;
    now->brightness = menu->unk2A;
    now->gf = menu->unk30 ? menu->unk31 : -1;
    now->hand = menu->unk30 ? -1 : menu->unk35;
    now->with = -1;
    for (i = 0; i < GF_COUNT; i++) {
        const GfSaveData *gf = &g_gameState.gfs[i];
        const s32 place = port_gf_place(i, gf->learning);
        now->owned |= (gf->exists & GF_EXISTS) << i;
        now->learning[i] = gf->learning;
        now->ap[i] = place >= 0 ? gf->aps[place] : 0;
        for (j = 0; j < 4; j++) {
            now->learned[i][j] = gf->completeAbilities[j];
        }
    }
    if (now->gf >= 0) {
        now->level = g_battleChars.gfs[now->gf].level;
        now->hp = g_battleChars.gfs[now->gf].hp;
        now->max_hp = g_battleChars.gfs[now->gf].maxHp;
        for (i = 0; i < CHARACTER_COUNT; i++) {
            if (g_gameState.chars[i].junctedGfs >> now->gf & 1) {
                now->with = g_gameState.chars[i].characterId;
            }
        }
    }
}

/* White when the Guardian Force has learned it and grey when it can now. The others aren't there. */
static void port_gf_mark(s32 x, s32 y, s32 icon, s32 has) {
    port_map_at = drawIconClut(&port_map_ot[1], port_map_at, icon, x, y, g_menuTint[MENU_TINT_NORMAL], has ? 0x80 : 0x1C0);
}

/* The player can give a longer name than there is room for. */
static void port_gf_name(s32 x, s32 y, s32 gf, s32 room, s32 colour) {
    const u8 *from = getMagicNamePtr(gf + 64);
    u8 name[16];
    s32 i;
    for (i = 0; i < 15 && from[i]; i++) {
        name[i] = from[i];
    }
    do {
        name[i] = 0;
    } while ((s32)getFirstLineWidth(name) > room && --i > 0);
    port_map_at = func_801F0FEC(&port_map_ot[1], port_map_at, x, y, name, colour);
}

static void port_gf_ability(s32 x, s32 y, s32 ability, s32 colour) {
    port_map_at = func_801F0FEC(&port_map_ot[1], port_map_at, x, y, getAbilityName(ability), colour);
}

/* What can be learned is only there for the one that the hand points at, or there would be too much on the page. */
static void port_gf_all(const PortGfShown *s) {
    s32 gf, i, j, y = 9;
    port_map_icon(0, 0, ICON_GF);
    port_map_icon(PORT_GF_LEARNS_X, 0, ICON_ABILITY);
    port_map_window(0, 0, PORT_GF_LEARNS_X, PORT_UPPER_H);
    port_map_window(PORT_GF_LEARNS_X, 0, PORT_UPPER_W - PORT_GF_LEARNS_X, PORT_UPPER_H);
    port_map_flush();
    for (gf = 0; gf < GF_COUNT; gf++) {
        if (!(s->owned >> gf & 1)) {
            continue;
        }
        port_gf_list(gf);
        port_gf_name(10, y, gf, 68, gf == s->hand ? DIALOG_COLOR_YELLOW : DIALOG_COLOR_WHITE);
        for (i = 0; i < PORT_GF_STATS; i++) {
            const s32 has = port_gf_has(s, gf, ABILITY_HP_J + i);
            if (has || (gf == s->hand && port_gf_can(ABILITY_HP_J + i))) {
                port_gf_mark(80 + i * 19, y, ICON_STAT_HP_YELLOW + i, has);
            }
        }
        for (i = 0; i < PORT_GF_KINDS; i++) {
            s32 has = 0, can = 0;
            for (j = 0; j < 3; j++) {
                has |= port_gf_kinds[i][j] && port_gf_has(s, gf, port_gf_kinds[i][j]);
                can |= gf == s->hand && port_gf_can(port_gf_kinds[i][j]);
            }
            if (has || can) {
                port_gf_mark(250 + i * 13, y, port_gf_icons[i], has);
            }
        }
        if (s->learning[gf]) {
            port_gf_ability(PORT_GF_LEARNS_X + 6, y, s->learning[gf], port_gf_has(s, gf, s->learning[gf]) ? DIALOG_COLOR_GRAY : DIALOG_COLOR_WHITE);
        }
        port_map_flush();
        y += PORT_GF_LINE;
    }
}

static void port_gf_one(const PortGfShown *s) {
    static u8 slash[] = {0x2C, 0};
    const s32 gf = s->gf, x = PORT_GF_LEFT + 8, learning = s->learning[gf], others = PORT_GF_LEARNS_H + PORT_GF_JUNCTIONS_H;
    s32 i, j, y, count = 0;
    port_gf_list(gf);
    port_map_window(0, 0, PORT_GF_LEFT, PORT_UPPER_H);
    port_map_flush();
    port_map_icon(PORT_GF_LEFT, 0, ICON_ABILITY);
    port_map_window(PORT_GF_LEFT, 0, PORT_UPPER_W - PORT_GF_LEFT, PORT_GF_LEARNS_H);
    port_map_window(PORT_GF_LEFT, PORT_GF_LEARNS_H, PORT_UPPER_W - PORT_GF_LEFT, PORT_GF_JUNCTIONS_H);
    port_map_window(PORT_GF_LEFT, others, PORT_UPPER_W - PORT_GF_LEFT, PORT_UPPER_H - others);
    port_map_flush();

    y = PORT_GF_PICTURE + 18;
    port_gf_name(10, y, gf, PORT_GF_LEFT - 18, DIALOG_COLOR_WHITE);
    port_map_label(10, y + 19, ICON_LV_YELLOW, DIALOG_COLOR_WHITE);
    port_map_number(30, y + 19, s->level, 3, 1, DIALOG_COLOR_WHITE);
    port_map_label(10, y + 38, ICON_HP_YELLOW, DIALOG_COLOR_WHITE);
    port_map_number(30, y + 38, s->hp, 4, 1, DIALOG_COLOR_WHITE);
    port_map_digits(63, y + 38, slash, DIALOG_COLOR_WHITE);
    port_map_number(72, y + 38, s->max_hp, 4, 1, DIALOG_COLOR_WHITE);
    if (s->with >= 0) {
        port_map_icon(10, y + 57, ICON_JUNCTION_MARK);
        port_map_at = func_801F0FEC(&port_map_ot[1], port_map_at, 26, y + 57, getCharName(s->with), DIALOG_COLOR_WHITE);
    }
    port_map_flush();

    if (learning) {
        const s32 cost = port_gf_cost(learning);
        port_map_icon(x, 13, ICON_ABILITY_JUNCTION + getAbilityCategory(learning));
        port_gf_ability(x + 16, 15, learning, DIALOG_COLOR_WHITE);
        if (port_gf_has(s, gf, learning)) {
            port_map_icon(PORT_UPPER_W - 76, 15, ICON_COMPLETE);
        } else {
            port_map_number(PORT_UPPER_W - 76, 16, s->ap[gf], 3, 1, DIALOG_COLOR_WHITE);
            port_map_digits(PORT_UPPER_W - 50, 16, slash, DIALOG_COLOR_WHITE);
            port_map_number(PORT_UPPER_W - 42, 16, cost, 3, 1, DIALOG_COLOR_WHITE);
        }
        port_map_flush();
    }

    for (i = 0; i < PORT_GF_JUNCTIONS; i++) { /* five in a line, and the four kinds on one of their own */
        const s32 kind = i - PORT_GF_STATS;
        s32 ability = kind < 0 ? ABILITY_HP_J + i : 0, has = kind < 0 && port_gf_has(s, gf, ability);
        for (j = 0; kind >= 0 && j < 3 && !has; j++) {
            const s32 one = port_gf_kinds[kind][j];
            if (one && (port_gf_has(s, gf, one) || port_gf_can(one))) {
                ability = one;
                has = port_gf_has(s, gf, one);
            }
        }
        if (has || port_gf_can(ability)) {
            const s32 across = kind < 0 ? x + i % 5 * 52 : x + kind % 2 * 130;
            y = PORT_GF_LEARNS_H + 6 + (kind < 0 ? i / 5 : 2 + kind / 2) * PORT_GF_LINE;
            port_gf_ability(across, y, ability, has ? DIALOG_COLOR_WHITE : DIALOG_COLOR_GRAY);
        }
    }
    port_map_flush();

    for (i = ABILITY_ST_DEF_J4 + 1; i < 128; i++) {
        if (port_gf_has(s, gf, i) && count < 24) {
            port_gf_ability(x + count % 3 * 88, others + 9 + count / 3 * PORT_GF_LINE, i, DIALOG_COLOR_WHITE);
            count++;
            port_map_flush();
        }
    }
}

/* Once for each picture of the menu. */
static void port_gf_draw(const func_801E6BB8_arg0 *menu) {
    static const PortGfShown nothing;
    static PortGfShown shown;
    PortGfShown now = nothing;
    if (!port_upper_shows()) {
        return;
    }
    port_gf_now(&now, menu);
    if (now.gf >= 0) {
        port_painting_show(now.gf, g_menuFileDescs[DISC_FILE_MNGRP * 2], g_mngrpFileTable[0], (PORT_GF_LEFT - PORT_GF_PICTURE) / 2,
                           (PORT_GF_LEFT - PORT_GF_PICTURE) / 2, now.brightness);
    }
    port_upper_tell((const int *)&shown, sizeof shown / 4);
    if (!port_upper_show()) {
        port_layer_again(PORT_LAYER_UPPER); /* the letters may have changed since the menu was open last */
    } else if (port_map_same((const s32 *)&now, (const s32 *)&shown, sizeof now / 4)) {
        return;
    }
    shown = now;
    if (port_layer_begin(PORT_LAYER_UPPER, NULL, NULL) == 0) {
        port_map_list();
        if (now.gf >= 0) {
            port_gf_one(&now);
        } else {
            port_gf_all(&now);
        }
        port_layer_end();
    }
}

#endif
