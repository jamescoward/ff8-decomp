#include "common.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain3.h"
#include "menucfg.h"
#include "input/gamepad.h"
#include "psxsdk/libgte.h"
#include "gamestate.h"
#include "btl_anim.h"
#include "btl_anim_packet.h"
#include "ui/text.h"
#include "ui/icon.h"
#include "ui/font.h"
#include "input/button_remap.h"
#include "memcard.h"

/** One row of the config table @c D_801E7094: an option id and its state. */
typedef struct {
    u8 id;
    u8 state;
    u8 unk02;
    u8 unk03;
    u8 unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
} CfgEntry;

/** The config screen's context block. The two trailing bytes gate whether an
    option is offered: @c flag_2D is cleared when no battle animation is running,
    @c flag_2E when the analog-axis probe reports no pad. */
typedef struct {
    /** 0x00 */ u8 unk00[0x20];
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ u8 unk28;
    /** 0x29 */ s8 unk29;
    /** 0x2A */ u8 unk2A;
    /** 0x2B */ u8 unk2B;
    /** 0x2C */ u8 unk2C;
    u8 flag_2D;
    u8 flag_2E;
} CfgContext;

/** Terminator id closing the config option table. */
#define CFG_ENTRY_END 0xFF

/** The config option table, CFG_ENTRY_END-terminated. */
extern CfgEntry D_801E7094[];

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ u32 unkC;
} D_801E6FD4Entry;

#define D_801E6FD4_END 0xFFFF

extern D_801E6FD4Entry D_801E6FD4[];
extern u16 D_801E70EC;

/* All file-local; the overlay is a single translation unit and only
   func_801E5800 is reached from outside it. */
static s32  func_801E5820(CfgContext *arg0);
static void func_801E587C(CfgContext *cfg);
static void func_801E58EC(s32 a0, s32 a1);
static void func_801E5918(s32 a0, s32 a1, s32 a2);
static u8  *func_801E59A0(s32 a0);
static u8  *func_801E59CC(s32 a0);
static void * func_801E61A0(u8 *text, void *data, void *value, s32 x, s32 y);
static void * func_801E6438(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4);
static void * func_801E6538(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4);
static void * func_801E67A8(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4);
static void * func_801E6804(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4);
static void * func_801E68E4(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4);
// Only this file calls these. Declared static, they would warn as used but never defined.
void func_801E59F8(CfgContext *arg0);
void * func_801E698C(CfgContext *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
void * func_801E625C(void *, void *, s32, s32, s32, s32);
static s32 func_801E6D34(CfgContext *arg0, void *ot, void *prim);

/** @brief Config menu entry point — delegates to func_801F798C. */
void func_801E5800(s32 a0) {
    func_801F798C();
}

/**
 * @brief Count available config menu entries.
 *
 * Walks the @c D_801E7094 table to its @c CFG_ENTRY_END terminator, counting
 * entries that are offered: every one of them when @c flag_2E is set, otherwise
 * only those whose state is not 1.
 *
 * @param arg0 Config menu context.
 * @return Number of available config entries.
 */
static s32 func_801E5820(CfgContext *arg0)
{
    s32 count;
    s32 endId;
    CfgEntry *entry;
    s32 flag;
    s32 stateOn;
    count = 0;
    if (D_801E7094[0].id != CFG_ENTRY_END)
    {
        flag = arg0->flag_2E;
        stateOn = 1;
        endId = CFG_ENTRY_END;
        /* The cached endId/stateOn and this empty statement are load-bearing:
           spelling the loop with plain literals costs the match. */
        do { } while (0);
        entry = D_801E7094;
        do
        {
            if ((flag != 0) || (entry->state != stateOn))
            {
                count++;
            }
            entry++;
        }
        while (entry->id != endId);
    }
    return count;
}

/**
 * @brief Initialize config menu availability flags.
 *
 * Sets both availability flags, then clears whichever the hardware does not
 * support. @c GetAnalogStickAxis reads an analog axis, so a negative result means no
 * analog pad answered and @c flag_2E is cleared. @c flag_2D is cleared unless a
 * battle animation is both active and reports a nonzero field 0x0B.
 *
 * @param cfg Config menu context.
 */
static void func_801E587C(CfgContext *cfg) {
    s32 val = 1;
    cfg->flag_2E = val;
    cfg->flag_2D = val;
    if (GetAnalogStickAxis(0, PAD_AXIS_X2, 0) < 0) {
        cfg->flag_2E = 0;
    }
    if (IsFirstGamePadConnected() == 0 || GetActuatorCountForGamePad(0) == 0) {
        cfg->flag_2D = 0;
    }
}

/**
 * @brief Render a config option label at a grid position.
 *
 * Computes y-coordinate from @p a1 (row * 16 + 0x24) and renders
 * a string of width 0x30 at that position via func_801F0A34.
 *
 * @param a0 Render context pointer.
 * @param a1 Row index (0-based).
 */
static void func_801E58EC(s32 a0, s32 a1) {
    func_801F0A34(a0, 0, 0x30, a1 * 16 + 0x24);
}

/**
 * @brief Render a config option value at a computed grid position.
 *
 * Computes a horizontal offset by looking up a volume/level table entry
 * from D_801FA3C8 (indexed by a2 / 64), scaling it by 150/4096, and
 * adding 0x5A. Reads the y-offset from the D_801E7094 config entry table
 * at index a1 (byte at offset 3) and adds 0x2F. Then renders via
 * func_801F0A34.
 *
 * @param a0 Render context pointer.
 * @param a1 Config entry index.
 * @param a2 Raw value (divided by 64 to index the table).
 */
static void func_801E5918(s32 a0, s32 a1, s32 a2) {
    a2 = D_801FA3C8[a2 / 64];
    a2 = a2 * 150 / 4096;
    func_801F0A34(a0, 0, a2 + 0x5A, D_801E7094[a1].unk03 + 0x2F);
}

/** @brief Look up string @p a0 in menu text category 2. */
static u8 *func_801E59A0(s32 a0) {
    return func_801F08D4(1, 2, a0, 0);
}

/** @brief Look up string @p a0 in menu text category 2, with the last flag set. */
static u8 *func_801E59CC(s32 a0) {
    return func_801F08D4(1, 2, a0, 1);
}

INCLUDE_ASM("asm/ovl/menucfg/nonmatchings/menucfg", func_801E59F8);

/**
 * @brief Render a bordered panel at the given position.
 *
 * If @p text is set, draws it with func_801F0FEC at (x+10, y+7), which
 * advances @p value. Then configures g_menuDisplayCfg
 * with the given position (fixed size 0xF4 x 0x16, iconType=0x55,
 * iconSubType=0) and calls DrawMenuWindow to draw the panel.
 *
 * @param text Text to draw in the panel, or NULL for none.
 * @param data Passed on to the rendering functions.
 * @param value Value passed to rendering functions.
 * @param x X position of the panel.
 * @param y Y position of the panel.
 */
static void * func_801E61A0(u8 *text, void *data, void *value, s32 x, s32 y)
{
    MenuDisplayConfig *s = &g_menuDisplayCfg;
    s32 xoff = x + 10;
    s32 yoff = y + 7;

    if (text != NULL)
    {
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        value = (void *)func_801F0FEC(data, value, xoff, yoff, text, 7);
    }

    s->iconType = 0x55;
    s->iconSubType = 0;
    s->windowBackgroundRect.x = x;
    s->windowBackgroundRect.w = 244;
    s->windowBackgroundRect.y = y;
    s->windowBackgroundRect.h = 22;

    return DrawMenuWindow(data, value, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

INCLUDE_ASM("asm/ovl/menucfg/nonmatchings/menucfg", func_801E625C);

INCLUDE_ASM("asm/ovl/menucfg/nonmatchings/menucfg", func_801E6438);

#ifdef NON_MATCHING
static void * func_801E6538(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4) {
    MenuDisplayConfig *cfg;
    CfgEntry *entry;
    s32 i;
    u32 tint;
    s32 x;
    s32 y;
    s32 clut;
    s32 textId;

    tint = g_menuTint[MENU_TINT_NORMAL];
    for (i = 0, entry = D_801E7094; entry->id != CFG_ENTRY_END; i++, entry++) {
        clut = 7;
        x = a3 + 15;
        y = arg4 + D_801E7094[i].unk03;
        if (D_801E7094[i].state == 0) {
            a2 = drawIcon(a1, a2, reverseButtonRemap(entry->id) + 0x80, x, y, tint);
            x = a3 + 33;
            textId = 0x47;
        } else {
            if (g_gameState.config.flags & CONFIG_ANALOG) {
                textId = (entry->id == 9) ? 0x46 : 0x45;
            } else {
                textId = (entry->id == 9) ? 0x45 : 0x46;
            }
            if (GetAnalogStickAxis(PAD_AXIS_X2, 0, 0) < 0) {
                clut = 0;
            }
        }
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        a2 = (void *)func_801F0FEC(a1, a2, x, y, func_801E59A0(textId), clut);
        x = a3 + 95;
        if (GetGameVersion() == VERSION_GERMANY) {
            x = a3 + 111;
        }
        if (GetGameVersion() == VERSION_FRANCE) {
            x = a3 + 121;
        }
        if (GetGameVersion() == VERSION_ITALY) {
            x = a3 + 123;
        }
        if (GetGameVersion() == VERSION_SPAIN) {
            x = a3 + 121;
        }
        a2 = (void *)func_801F0FEC(a1, a2, x, y, func_801E59A0(i + a0->unk29 * 10 + 20), clut);
    }
    cfg = &g_menuDisplayCfg;
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = a3;
    cfg->windowBackgroundRect.w = 0x11C;
    cfg->windowBackgroundRect.h = 0x6F;
    cfg->windowBackgroundRect.y = arg4;
    return DrawMenuWindow(a1, a2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}
#else
INCLUDE_ASM("asm/ovl/menucfg/nonmatchings/menucfg", func_801E6538);
#endif

/**
 * @brief Configure display panel and invoke rendering callback.
 *
 * Sets up g_menuDisplayCfg with the given position, fixed size (0x11C x 0x25),
 * clears icon fields, and calls DrawMenuWindow with g_menuTint[MENU_TINT_NORMAL]
 * and a caller-supplied 0x1000 parameter.
 *
 * @param a0 Unused.
 * @param a1 First parameter passed through to DrawMenuWindow.
 * @param a2 Second parameter passed through to DrawMenuWindow.
 * @param a3 X position for the display panel.
 * @param arg4 Y position for the display panel.
 */
static void * func_801E67A8(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4) {
    s32 cfg = (s32)&g_menuDisplayCfg;

    *(u8 *)(cfg + 0x10) = 0;
    *(u8 *)(cfg + 0x11) = 0;
    *(s16 *)(cfg + 0) = a3;
    *(s16 *)(cfg + 4) = 0x11C;
    *(s16 *)(cfg + 6) = 0x25;
    *(s16 *)(cfg + 2) = arg4;
    return DrawMenuWindow(a1, a2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

INCLUDE_ASM("asm/ovl/menucfg/nonmatchings/menucfg", func_801E6804);

static void * func_801E68E4(CfgContext *a0, void *a1, void *a2, s32 a3, s32 arg4) {
    s32 y; // the compiled code only matches the original when each y position goes through this variable
    void *v;

    y = arg4 + 27;
    v = func_801E6438(a0, a1, a2, a3, y);
    y = arg4 + 47;
    v = func_801E6538(a0, a1, v, a3, y);
    y = arg4 + 158;
    v = func_801E67A8(a0, a1, v, a3, y);
    y = arg4 + 195;
    return func_801E6804(a0, a1, v, a3, y);
}

#ifdef NON_MATCHING
void * func_801E698C(CfgContext *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    D_801E6FD4Entry *entry;
    MenuDisplayConfig *cfg;
    u8 *config;
    s32 clut;
    s32 pairClut;
    s32 y;
    s32 iconY;
    s32 target;
    s32 value;

    y = arg4 + 5;
    iconY = arg4 + 8;
    for (entry = D_801E6FD4; entry->unk0 != D_801E6FD4_END; entry++) {
        clut = 7;
        switch (entry->unk6) {
        case 0:
        case 1:
        case 2:
            if (entry->unk6 == 2 && arg0->flag_2D == 0) {
                pairClut = 0;
                clut = 0;
            } else {
                pairClut = 7;
                if (g_gameState.config.flags & entry->unk8) {
                    pairClut = 1;
                }
            }
            // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
            arg2 = (void *)func_801F0FEC(arg1, arg2, arg3 + 181, y, func_801E59A0(entry->unk2), pairClut);
            if (pairClut != 0) {
                pairClut = (pairClut == 1) ? 7 : 1;
            }
            arg2 = (void *)func_801F0FEC(arg1, arg2, arg3 + 259, y, func_801E59A0(entry->unk4), pairClut);
            break;
        case 4:
            if (arg0->flag_2E == 0) {
                clut = 0;
            }
        case 3:
        case 5:
            // The table's unk8 is a byte offset into the config block.
            config = (u8 *)&g_gameState.config;
            value = (u16)entry->unkA;
            /** The config byte holds a level from 0 to 4. The slider position
                runs from ONE at level 0 down to 0 at level 4, a quarter of ONE
                per level, and each call moves it 170 closer. */
            target = (4 - config[entry->unk8]) * (ONE / 4);
            if (value < target) {
                value += 170;
                value = (value < 0) ? 0 : (value > target) ? target : value;
            }
            if (value > target) {
                value -= 170;
                value = (value < target) ? target : (value > ONE) ? ONE : value;
            }
            entry->unkA = value;
            arg2 = func_801E625C(arg1, arg2, arg3 + 185, y, value, clut);
            if (entry->unk6 != 5) {
                arg2 = drawIconClut(arg1, arg2, 320, arg3 + 161, iconY, g_menuTint[MENU_TINT_NORMAL], (clut << 6) + 2);
            } else {
                arg2 = func_8002C56C(arg1, arg2, arg3 + 161, iconY, func_801E59A0(72), clut);
            }
            if (entry->unk6 != 5) {
                arg2 = drawIconClut(arg1, arg2, 321, arg3 + 299, iconY, g_menuTint[MENU_TINT_NORMAL], (clut << 6) + 2);
            } else {
                arg2 = func_8002C56C(arg1, arg2, arg3 + 299, iconY, func_801E59A0(73), clut);
            }
            break;
        }
        iconY += 16;
        arg2 = (void *)func_801F0FEC(arg1, arg2, arg3 + 24, y, func_801E59A0(entry->unk0), clut);
        y += 16;
    }
    cfg = &g_menuDisplayCfg;
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.w = 336;
    cfg->windowBackgroundRect.h = 183;
    cfg->windowBackgroundRect.y = arg4;
    return DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}
#else
INCLUDE_ASM("asm/ovl/menucfg/nonmatchings/menucfg", func_801E698C);
#endif

static s32 func_801E6D34(CfgContext *arg0, void *ot, void *prim) {
    void *result;
    s32 pkt;
    s32 scaled;
    s32 y; // the compiled code only matches the original when each y position goes through this variable

    func_801F1AFC();
    setMenuBrightness(arg0->unk24);
    pkt = getDisplayListHead();
    if (arg0->unk26 < ONE) {
        scaled = D_801FA3C8[arg0->unk26 / 64];
        scaled = scaled * 150 / ONE;
        prim = func_801E68E4(arg0, ot, prim, scaled + 75, 0);
    }
    y = 31;
    prim = func_801E698C(arg0, ot, prim, 24, y);
    y = 6;
    result = func_801E61A0(arg0->unk20, ot, prim, 24, y);
    func_801F1B10();
    storeGpuPacket(pkt);
    // The menu task driver keeps the packet cursor in an s32.
    return (s32)result;
}

void func_801E6E58(void) {
    CfgContext *ctx;
    D_801E6FD4Entry *entry;
    s32 value;
    u8 *config;

    ctx = func_801F179C(func_801E59F8, func_801E6D34);
    D_801E70EC = 0;
    // The table's unk8 is a byte offset into the config block.
    config = (u8 *)&g_gameState.config;
    func_801F0948(0);
    while (1) {
        entry = &D_801E6FD4[D_801E70EC];
        if (entry->unk0 == D_801E6FD4_END) {
            break;
        }
        value = entry->unk6;
        if (value < 6) {
            if (value >= 3) {
                entry->unkA = (4 - config[entry->unk8]) << 10;
            }
        }
        D_801E70EC++;
    }
    if (ctx != NULL) {
        func_801E587C(ctx);
        ctx->unk24 = 0;
        ctx->unk26 = 0x1000;
        ctx->unk29 = 0;
        ctx->unk2B = func_801E5820(ctx);
        func_801E59F8(ctx);
    }
}
