/**
 * @file menugf.h
 * @brief Public symbols owned by the menugf overlay (@c src/menu/menugf).
 *
 * The menugf overlay renders the GF status/detail panels: stat rows read
 * out of the overlay's own lookup table, the GF name/level header, and the
 * compatibility and ability readouts.
 *
 * @note @c func_801E6B3C is an overlay-local name — @c menumgc defines a
 *       different function at the same overlay address with a different
 *       signature. Prototypes that collide across overlays must stay in
 *       each overlay's own header, never in a shared one.
 *
 * @note @c menugf.c declares @c g_menuDisplayCfg at file scope instead of
 * including @c menu.h: that header types it as a @c MenuDisplayConfig
 * struct while this unit walks it as raw bytes
 *       (@c *(s16 *)&g_menuDisplayCfg[0]); including @c menu.h therefore
 *       requires converting those accesses to struct fields first, which is a
 *       codegen-affecting decomp change rather than a header cleanup.
 */
#ifndef MENUGF_H
#define MENUGF_H

#include "common.h"
#include "ability_list.h"

typedef struct {
    /** 0x00 */ s32 unk00;
    u8 pad04[0xC];
    /** 0x10 */ u16 unk10;
    u8 pad12[0xE];
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ u8 *unk24;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ u8 unk30;
    /** 0x31 */ u8 unk31;
    /** 0x32 */ u8 unk32;
    /** 0x33 */ u8 unk33;
    /** 0x34 */ u8 unk34;
    /** 0x35 */ u8 unk35;
    /** 0x36 */ u8 unk36;
    /** 0x37 */ u8 unk37;
    /** 0x38 */ u8 unk38;
    /** 0x39 */ s8 unk39[2];
    /** 0x3B */ u8 unk3B[2];
    /** 0x3D */ u8 unk3D[0x18];
    /** 0x55 */ u8 unk55;
    /** 0x56 */ u8 unk56;
    /** 0x57 */ u8 unk57;
} func_801E6BB8_arg0;

/* ======================================================================== */
/* Data symbols                                                             */
/* ======================================================================== */

/** @brief GF stat lookup table (8 halfwords), read by @ref func_801E58C8. */
extern s16 D_801E7DD0[];

extern AbilityListEntry D_801E7DD4[];

extern s32 D_801E7E84;

/** @brief Selected-GF index used by the panel renderers. */
extern u8 D_801E7E88;

/* ======================================================================== */
/* Functions                                                                */
/* ======================================================================== */

/** @brief Display a GF stat value from the lookup table at index @p a1. */
void func_801E58C8(s32 a0, s32 a1);

/** @brief Render a GF name/label pair. */
void func_801E5988(s32 a0, u8 *a1);

/** @brief Render a GF detail row (menugf's own; see the file note). */
void *func_801E6B3C(func_801E6BB8_arg0 *a0, void *a1, void *a2, s32 a3, s32 arg4);

/** @brief Render the GF panel body for the selected GF. */
void * func_801E6C84(void *a0, void *a1);

/** @brief Render a GF ability/compatibility entry. */
void *func_801E6D20(void *a0, void *a1, s32 a2, s32 a3, s32 arg4,
                   volatile unsigned int arg5, s32 arg6, u16 arg7, s32 arg8);

/** @brief Refresh the cached GF availability list. */
void func_801E7C20(s32 unused);

/** @brief GF panel draw entry point. */
void func_801E7CB8(u8 *a0);

/** @brief GF panel draw entry point (secondary variant). */
void func_801E7CF4(u8 *a0);

s32 func_801E5A60(func_801E6BB8_arg0 *arg0);
void *func_801E77B4(func_801E6BB8_arg0 *, void *, void *, s32, s32, s32);
void *func_801E7988(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2);

#endif /* MENUGF_H */
