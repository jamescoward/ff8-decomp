#ifndef STAGE_STAGE_CODE_DECL_H
#define STAGE_STAGE_CODE_DECL_H

/**
 * What the code in stage_code.h declares, for a stage that has its own C for func_8013E000. That comes first in
 * the overlay, so its source file includes this, then defines the function, then includes stage_code.h.
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object17.h"
#include "item.h"
#include "psxsdk/libgte.h"
#include "stage/stage.h"
#include "stage/stage_006.h"

#define FUNC_8013E2E0_ROTATING_PART 3

/** The stage's texture up to its CLUT, with the TIM's headers as one. Tim's nested sections don't match. */
typedef struct {
    /** 0x00 */ u8 pad0[0x14];
    /** 0x14 */ u16 clut[1];
} func_8013E000_tim;

static void func_8013E0BC(func_8013E0BC_arg0 *arg0);
static void func_8013E270(u8 *arg0);
static void func_8013E2BC(func_8013E0BC_arg0 *arg0);
static void func_8013E2E0(void);
#ifdef STAGE_FUNC_8013E53C
STAGE_FUNC_8013E53C func_8013E53C(s32 arg0);
#endif
static s32 func_8013E540(func_8013E540_arg0 *arg0);
#ifdef STAGE_HAS_FUNC_8013E620
static s32 func_8013E620(func_8013E540_arg0 *arg0);
#endif

extern CVECTOR D_8013E58C;
extern CVECTOR D_8013E590;
extern D_8013E594_entry D_8013E594[STAGE_PART_COUNT];
extern s32 D_8013E5B4;
extern func_8013E540_arg0 D_8013E5B8;
extern func_800B2A38_arg0 D_8013E5C8;
extern u8 D_8013E5D8[];
extern func_8013E0BC_arg0 D_8013F37C;
extern u16 *D_800EF7EC;
extern s16 D_800EF7F0;
#ifdef STAGE_HAS_D_8013E9A0
extern u16 *D_8013E9A0;
#endif

#endif
