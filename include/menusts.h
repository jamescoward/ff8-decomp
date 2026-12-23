/**
 * @file menusts.h
 * @brief Symbols and types owned by the menusts overlay unit.
 *
 * The menusts overlay draws the party status screen: the per-character
 * status/condition rows, the stat readouts and the junction summary.
 *
 * Cross-overlay shared types live in @c include/menu.h. Calls into
 * menumain at fixed addresses keep their own file-local prototypes
 * (overlay-conflict rule), as in the other menu sub-overlays.
 */
#ifndef MENUSTS_H
#define MENUSTS_H

#include "common.h"
#include "battle.h"
#include "menu.h"

/* ======================================================================== */
/* Public typedefs/structs                                                  */
/* ======================================================================== */

/** @brief Status display table entry (used by func_801E72D8). */
typedef struct {
    u16 statusId;     /**< Status text ID (terminator: 0xFF). */
    u8 unk2;
    u8 unk3;
} StatusEntry;

/** @brief Status table entry (8-byte stride) used by func_801E582C/48/6C. */
typedef struct {
    u16 xOff; /**< Offset into D_801E99AC for x-position. */
    u16 yOff; /**< Offset into D_801E99AC for y-position. */
    u8  type; /**< Status display type byte. */
    u8  pad;
    u16 unk6;
} MenustsStatusEntry;

typedef struct {
    u8 unk0;
    u8 unk1;
} MenustsTableEntry;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u8 pad04[0xC];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0xE];
    /** 0x20 */ MenuParentCtx *unk20;
    /** 0x24 */ u8 *unk24;
    /** 0x28 */ u8 pad28[2];
    /** 0x2A */ u16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ u16 unk2E[4];
    /** 0x36 */ u8 unk36;
    /** 0x37 */ u8 unk37;
    /** 0x38 */ u8 pad38;
    /** 0x39 */ u8 unk39;
    /** 0x3A */ s8 unk3A;
    /** 0x3B */ s8 unk3B;
    /** 0x3C */ s8 unk3C;
    /** 0x3D */ u8 pad3D[4];
    /** 0x41 */ u8 unk41[8];
} func_801E6254_arg0;

/* ======================================================================== */
/* Data owned by this unit                                                  */
/* ======================================================================== */

extern char D_801E9528[];
extern char D_801E9534[];
extern char D_801E9540[];
extern s32 D_801E961C[];
extern u8 D_801E9648[];
extern MenustsTableEntry D_801E9604[];
extern StatusEntry D_801E95A8[];
extern StatusEntry D_801E95CC[];
extern BattleCharData D_801E9EE4;
extern BattleCharData D_801EA0B4;
extern MenustsStatusEntry D_801E9964[]; /**< Status table (8-byte entries). */
extern u8 D_801E99AC[];                 /**< Coordinate/string base data. */
extern u8 D_801EA284[];
extern u8 D_801EA28C;
extern u8 D_801EA28D;

void *func_801E7690(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
void *func_801E7B20(func_801E6254_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
void *func_801E7D04(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);
void *func_801E86F0(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5);

#endif /* MENUSTS_H */
