/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The autosaves in the title menu: a third line under NEW GAME and Continue, and behind it a list like that of a memory
 * card, with the newest at the top. The build includes this in its copy of src/menu/menusav/menusav.c
 * (port/config/patches.txt). The runtime reads the files (port/runtime/autosave.c). Without autosaves the title is the
 * PS1's.
 */
#ifndef PORT_AUTOSAVE_MENU_H
#define PORT_AUTOSAVE_MENU_H

#include "port_autosave.h"

#define PORT_AUTOSAVE_ROW 2 /* in the title menu */
/* States of the save menu beside those in SaveMenuState. */
enum { PORT_AUTOSAVE_OPEN = 0x60, PORT_AUTOSAVE_INPUT };

/* Mostly "Autosave", in the game's code for letters. */
static u8 port_autosave_label[] = {0x45, 0x73, 0x72, 0x6D, 0x71, 0x5F, 0x74, 0x63, 0};

static s32 port_autosaves;      /* how many there are */
static s32 port_autosave_left;  /* back from their list */

/* Where the hand starts in the title menu, and how many lines it has. */
static s32 port_autosave_title(void) {
    s32 row;
    port_autosaves = port_scenario_waiting() ? 0 : port_autosave_list();
    if (port_scenario_waiting()) {
        return 0;
    }
    row = port_autosaves && (port_autosave_left || port_autosave_after_defeat() || (port_extras_there() && port_autosave_newer())) ? PORT_AUTOSAVE_ROW : 1;
    port_autosave_left = 0;
    port_autosave_show(0);
    port_autosave_title_came();
    return row;
}

static s32 port_autosave_rows(void) {
    return port_autosaves ? 3 : 2;
}

static s32 port_autosave_row_y(s32 row) {
    return (port_autosaves ? 151 : 163) + row * 24;
}

static void *port_autosave_draw_title(void *ot, void *prim, s32 x) {
    return port_autosaves ? func_801F0FEC(ot, prim, x, port_autosave_row_y(PORT_AUTOSAVE_ROW), port_autosave_label, DIALOG_COLOR_WHITE)
                          : prim;
}

/* The list is on the screen, and has no other pages. */
static s32 port_autosave_shows(const SaveMenuCtx *ctx) {
    return ctx->titleCursor == PORT_AUTOSAVE_ROW && ctx->isLoading == 1;
}

/* The colour of the portraits: a memory card's list never fades, so the game draws its portraits as bright as always. */
static u32 port_autosave_tint(void) {
    const u32 tint = 0x64808080; /* DrawPortraitNormalTint's */
    const s32 brightness = g_menuBrightness < ONE ? g_menuBrightness : ONE;
    u32 faded = tint & COLOUR_WORD_CODE;
    s32 shift;
    for (shift = 0; shift < 24; shift += 8) {
        faded |= ((tint >> shift & 0xFF) * brightness / ONE) << shift;
    }
    return faded;
}

/* The two states. Returns the next one. */
static s32 port_autosave_update(SaveMenuCtx *ctx, s32 state, s32 repeat, s32 fresh) {
    s32 i;
    if (state == PORT_AUTOSAVE_OPEN) {
        for (i = 0; i < MEMORY_CARD_NUM_BLOCKS; i++) {
            g_memoryCardBlockStatus[i] = i < port_autosaves ? BLOCK_FF8_SAVE : BLOCK_NO_CARD;
        }
        port_autosave_show(1);
        ctx->selectedBlock = 0;
        ctx->pageSlide = 0;
        ctx->showProgress = 0;
        ctx->infoMsg = port_autosave_label;
        ctx->helpMsg = GetSaveMenuLabel(SAVE_TEXT_CHOOSE_BLOCK_TO_LOAD);
        ctx->layout = SAVE_MENU_LAYOUT_LIST;
        state = PORT_AUTOSAVE_INPUT;
    } else {
        ctx->selectedBlock = func_801F6768(repeat, port_autosaves, ctx->selectedBlock);
        if (fresh & PADRup) {
            sendSpuCommand(3);
            ctx->selectedBlock = 0xFF;
            port_autosave_left = 1;
            return SAVE_MENU_TITLE_INIT;
        }
        if (fresh & PADRdown) {
            const PortAutosave *save = port_autosave_listed(ctx->selectedBlock);
            sendSpuCommand(2);
            ClearSaveMenuBuffer();
            CopyBytes((u8 *)save->game, PSX_RAM(u8, MENU_SUBOVERLAY_ADDR), sizeof(SaveData));
            port_autosave_load(ctx->selectedBlock);
            state = SAVE_MENU_LOAD_VERIFY;
        }
    }
    port_touch_cells(0, 53);
    func_801F0994(0, 34, ctx->selectedBlock * 53 + 60);
    return state;
}

#endif
