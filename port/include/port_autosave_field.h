/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Autosaves in the field (port/runtime/autosave.c): what is taken at a room's door, and what a save of the game's own
 * doesn't bring back when one is loaded. The build includes this in its copy of src/field/fe_object1.c
 * (port/config/patches.txt).
 */
#ifndef PORT_AUTOSAVE_FIELD_H
#define PORT_AUTOSAVE_FIELD_H

#include "283B0.h"
#include "gamestate.h"
#include "party_stats.h"
#include "port_autosave.h"
#include "snd_init.h"

#define PORT_AUTOSAVE_GAME_OVER 75 /* FIELD_ID_GOVER in src/main.c */
#define PORT_AUTOSAVE_COUNTDOWN 120 /* with less than so many seconds left, a save would only bring the player back too late */

/* SaveFieldSnapshot (src/main.c) puts where the player stands into g_gameState when a menu opens. This is the same for a
 * door, where RestoreFieldSnapshot's variables already hold it, and into the copy. */
static void port_autosave_place(FieldStateSnapshot *to) {
    s32 i;
    to->gameMode = GAME_MODE_FIELD;
    to->fieldId = g_curFieldId;
    to->previousFieldId = g_fieldContext.previousFieldId;
    for (i = 0; i < 3; i++) {
        to->positionsX[i] = g_fieldContext.position_x;
        to->positionsY[i] = g_fieldContext.position_y;
        to->triIdxs[i] = g_fieldContext.spawnTriIdx;
        to->facingDirection[i] = g_fieldContext.facingDirection;
    }
    to->fieldRngIndex = g_fieldRngIndex;
    to->fieldRngOffset = g_fieldRngOffset;
}

/* The numbers that the list of saves shows, as BuildSaveFile (src/menu/menusav/menusav.c) fills them in. */
static void port_autosave_summary(GameState *to) {
    s32 i, leader = 0;
    for (i = 0; i < 3; i++) {
        if (to->mainData.party.partyMembers[i] != PARTY_SLOT_EMPTY) {
            leader = i;
            break;
        }
    }
    to->leaderLevel = g_battleChars.chars[leader].currentLevel;
    to->leaderHp = g_battleChars.chars[leader].currentHp;
    to->leaderMaxHp = g_battleChars.chars[leader].maxHp;
    for (i = 0; i < 3; i++) {
        const s32 id = to->mainData.party.partyMembers[i];
        to->partyCharacterIds[i] = id != PARTY_SLOT_EMPTY ? to->chars[id].characterId : id;
    }
    to->gil = to->mainData.partyLockFlag & PARTY_LOCK_LOCKED ? to->mainData.party.dreamGil : to->mainData.party.gil;
    to->playTimeSeconds = to->mainData.playTimeSeconds;
}

/* At the top of FieldMain's loop, before the room is loaded and its scripts run. */
static void port_autosave_at_door(void) {
    const s32 mode = g_previousGameMode;
    PortAutosave *save = port_autosave_door(g_curFieldId, mode == GAME_MODE_FIELD || mode == GAME_MODE_WORLD ? PORT_AUTOSAVE_THROUGH
                                                          : mode == GAME_MODE_NONE ? PORT_AUTOSAVE_STARTED : PORT_AUTOSAVE_BACK);
    GameState *game;
    if (g_curFieldId == PORT_AUTOSAVE_GAME_OVER) {
        port_autosave_defeat();
        port_autosave_not_here();
    }
    if (!save) {
        return;
    }
    game = (GameState *)save->game;
    *game = g_gameState;
    game->fieldVars.field56 = g_worldTransfer.vehicle; /* func_800BFBBC does this as the room begins */
    port_autosave_place(&game->fieldStateSnapshot);
    port_autosave_summary(game);
    save->from = g_previousGameMode;
    save->music = g_gameState.fieldVars.soundHandle0 != -1 ? g_gameState.fieldVars.audioChannel0State : -1;
    save->second = g_gameState.fieldVars.soundHandle1 != -1 ? g_gameState.fieldVars.audioChannel1State : -1;
    save->next = D_800DE8D0 ? (s8)g_gameState.fieldVars.nextSoundBank : -1;
    save->effects = g_gameState.fieldVars.audioChannel2State;
    if ((g_gameState.fieldVars.stateFlags & FIELD_STATE_COUNTDOWN) &&
        g_gameState.mainData.countdownTimer < PORT_AUTOSAVE_COUNTDOWN) {
        port_autosave_not_here();
    }
}

/* Once for each picture of the field. */
static void port_autosave_picture(void) {
    const s32 walks = g_fieldContext.unk015 == 0 && g_fieldContext.userControlOff == 0 &&
                      g_fieldContext.entityIndex[0] != 0xFF && func_800BE274() == 0;
    PortAutosave *save = port_autosave_free(walks);
    if (save) {
        GameState *game = (GameState *)save->game;
        const u16 checksum = func_800377B4(0x1350, (u8 *)game->gfs);
        game->checksum = checksum;
        *(u16 *)(game + 1) = checksum;
        game->writeMarker = 0x08FF; /* SAVE_MARKER_COMPLETE */
        game->locationId = g_gameState.locationId; /* the scripts of the room give its name */
        port_autosave_write(game->playTimeSeconds);
    }
}

static void port_autosave_music(s32 piece) {
    func_80037FB0(0, piece, g_fieldSoundBuffer);
    while (g_fieldVars->soundLoadComplete == 0) {
        UpdateCdRead();
    }
}

/* While a room begins that an autosave has brought the player to, before its scripts run: play and load what was there, as
 * func_800BF718 does after a battle. */
static void port_autosave_sound(void) {
    const PortAutosave *save = port_autosave_entering();
    if (!save) {
        return;
    }
    if (save->music != -1) {
        port_autosave_music(save->music);
        g_fieldVars->audioChannel0State = save->music;
        g_fieldVars->soundHandle0 = sndCmd1A((s32)toggleSoundBank(), 0x3C, g_fieldVars->musicVolume);
    }
    if (save->second != -1) {
        port_autosave_music(save->second);
        g_fieldVars->audioChannel1State = save->second;
        g_fieldVars->soundHandle1 = sndCmd19(g_fieldVars->soundBankSelector ? D_8005F388 : D_80063388, g_fieldVars->sfxVolume);
    }
    if (save->next != -1) {
        port_autosave_music(save->next);
        g_fieldVars->nextSoundBank = save->next;
        D_800DE8D0 = 1;
    }
    if (save->effects != -1) {
        g_fieldVars->audioChannel2State = save->effects;
        func_800B21E0();
        while (D_800DE8D5 == 0) {
            UpdateCdRead();
        }
    }
}

#endif
