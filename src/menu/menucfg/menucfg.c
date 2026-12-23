#include "common.h"
#include "gamestate.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "ui/gauge.h"
#include "ui/icon.h"
#include "ui/text.h"
#include "menumain3.h"
#include "menucfg.h"
#include "memcard_utils.h"
#include "peripherals/button_remap.h"
#include "peripherals/gamepad.h"
#include "psxsdk/libgte.h"
#include "ui/display.h"
#include "psxsdk/libetc.h"
#include "ui/font.h"
#include "render.h"
#include "snd_sfx.h"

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
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u8 unk04[0xC];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 unk12[0xE];
    /** 0x20 */ u8 *unk20;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s8 unk28;
    /** 0x29 */ s8 unk29;
    /** 0x2A */ s8 unk2A;
    /** 0x2B */ u8 unk2B;
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 flag_2D;
    /** 0x2E */ u8 flag_2E;
} CfgContext;

typedef struct {
    /** 0x00 */ u16 unk00;
    /** 0x02 */ u16 unk02;
    /** 0x04 */ u16 unk04;
    /** 0x06 */ u16 unk06;
    /** 0x08 */ u16 unk08;
    /** 0x0A */ u16 unk0A;
    /** 0x0C */ void (*unk0C)(void);
} func_801E6E58_entry;

extern func_801E6E58_entry D_801E6FD4[];
extern u16 D_801E70EC;

/** Terminator id closing the config option table. */
#define CFG_ENTRY_END 0xFF

/** The config option table, CFG_ENTRY_END-terminated. */
extern CfgEntry D_801E7094[];

#define D_801E6FD4_END 0xFFFF

#define CONFIG_BUTTON_COUNT 12

#define FUNC_801E6804_WINDOW_WIDTH 284
#define FUNC_801E6804_WINDOW_HEIGHT 20

// L2, R2, L1, R1, triangle, circle, cross and square, the buttons the remap screen assigns.
#define REMAP_BUTTONS (PADL2 | PADR2 | PADL1 | PADR1 | PADRup | PADRright | PADRdown | PADRleft)

#define FUNC_801E625C_BAR_WIDTH 96

/* All file-local; the overlay is a single translation unit and only
   func_801E5800 is reached from outside it. */
static s32  func_801E5820(CfgContext *arg0);
static void func_801E587C(CfgContext *cfg);
static void func_801E58EC(s32 a0, s32 a1);
static void func_801E5918(s32 a0, s32 a1, s32 a2);
static u8  *func_801E59A0(s32 a0);
static u8  *func_801E59CC(s32 a0);
static void *func_801E61A0(u8 *text, void *data, u8 *value, s32 x, s32 y);
static void *func_801E625C(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
static void *func_801E6438(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4);
static void *func_801E6538(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4);
static void *func_801E67A8(CfgContext *a0, void *a1, u8 *a2, s32 a3, s32 arg4);
static void *func_801E6804(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4);
static void *func_801E68E4(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4);
static void *func_801E698C(CfgContext *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);
static void *func_801E6D34(CfgContext *arg0, void *arg1, u8 *arg2);

void func_801E59F8(CfgContext *arg0);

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
 * from g_menuEasingTable (indexed by a2 / 64), scaling it by 150/4096, and
 * adding 0x5A. Reads the y-offset from the D_801E7094 config entry table
 * at index a1 (byte at offset 3) and adds 0x2F. Then renders via
 * func_801F0A34.
 *
 * @param a0 Render context pointer.
 * @param a1 Config entry index.
 * @param a2 Raw value (divided by 64 to index the table).
 */
static void func_801E5918(s32 a0, s32 a1, s32 a2) {
    a2 = g_menuEasingTable[a2 / 64];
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

void func_801E59F8(CfgContext *arg0) {
    u16 repeat;
    u16 pressed;
    s32 newButtons;
    u16 state;
    s32 masked;
    s32 isSet;
    s32 level;
    s32 i;
    s32 found;
    s32 target;
    s32 slot;
    u8 *config;
    u16 *statePtr; // writing arg0->unk10 directly doesn't match, the original keeps its address in a register

    func_801E587C(arg0);
    func_801F7A08();
    statePtr = &arg0->unk10;
    repeat = g_menuDisplayCfg.inputRepeat;
    pressed = g_menuDisplayCfg.inputNew;
    newButtons = GetNewlyPressedButtons(0, 0);
    state = arg0->unk10;
    // A while loop here lets gcc hoist the table addresses out of it, the original jumps back with a goto.
again:
    switch (state) {
    case 0:
        *statePtr = 1;
        func_801E58EC(1, arg0->unk28);
        break;
    case 1:
        arg0->unk24 += 0x100;
        if (arg0->unk24 >= 0x1000) {
            arg0->unk24 = 0x1000;
            *statePtr = 2;
        }
        func_801E58EC(1, arg0->unk28);
        break;
    case 2:
        *statePtr = 3;
    case 3:
        arg0->unk28 = func_801F6768(repeat, D_801E70EC, arg0->unk28);
        func_801E58EC(1, arg0->unk28);
        arg0->unk20 = func_801E59CC(D_801E6FD4[arg0->unk28].unk00);
        switch (D_801E6FD4[arg0->unk28].unk06) {
        case 2:
            if (arg0->flag_2D == 0) {
                arg0->unk20 = func_801E59A0(0x44);
                if (repeat & (PADLleft | PADLright)) {
                    sendSpuCommand(5);
                    func_801F0948(arg0->unk24);
                    return;
                }
            }
            // Shares the on/off toggle with cases 0 and 1 without running case 1's check.
            goto toggle;
        case 1:
            masked = g_gameState.config.flags & D_801E6FD4[arg0->unk28].unk08;
            if ((pressed & (PADstart | PADRdown)) && masked) {
                sendSpuCommand(2);
                *statePtr = 4;
                func_801F0948(arg0->unk24);
                return;
            }
        case 0:
        toggle:
            isSet = g_gameState.config.flags & D_801E6FD4[arg0->unk28].unk08;
            if ((repeat & PADLleft) && isSet) {
                sendSpuCommand(2);
                g_gameState.config.flags &= ~D_801E6FD4[arg0->unk28].unk08;
                if (D_801E6FD4[arg0->unk28].unk0C != NULL) {
                    D_801E6FD4[arg0->unk28].unk0C();
                }
            }
            if ((repeat & PADLright) && !isSet) {
                sendSpuCommand(2);
                g_gameState.config.flags |= D_801E6FD4[arg0->unk28].unk08;
                if (D_801E6FD4[arg0->unk28].unk0C != NULL) {
                    D_801E6FD4[arg0->unk28].unk0C();
                }
            }
            break;
        case 4:
            if (arg0->flag_2E == 0) {
                arg0->unk20 = func_801E59A0(0x43);
                if (repeat & (PADLleft | PADLright)) {
                    sendSpuCommand(5);
                }
                break;
            }
        case 3:
        case 5:
            // The table's unk8 is a byte offset into the config block.
            config = (u8 *)&g_gameState.config;
            level = config[D_801E6FD4[arg0->unk28].unk08];
            if ((repeat & PADLright) && level != 0) {
                sendSpuCommand(1);
                level--;
            }
            if ((repeat & PADLleft) && level < 4) {
                sendSpuCommand(1);
                level++;
            }
            config[D_801E6FD4[arg0->unk28].unk08] = level;
            break;
        }
        if (pressed & PADRup) {
            sendSpuCommand(3);
            *statePtr = 12;
        }
        break;
    case 4:
        arg0->unk2A = 0;
        *statePtr = 5;
    case 5:
        arg0->unk26 -= 0xCC;
        if (arg0->unk26 <= 0) {
            arg0->unk26 = 0;
            *statePtr = 6;
        }
        func_801E58EC(0, arg0->unk28);
        func_801E5918(1, arg0->unk2A, arg0->unk26);
        break;
    case 6:
        func_801E58EC(0, arg0->unk28);
        func_801E5918(1, arg0->unk2A, arg0->unk26);
        *statePtr = 7;
        break;
    case 7:
        arg0->unk2B = func_801E5820(arg0);
        if (arg0->unk2A >= arg0->unk2B) {
            arg0->unk2A = arg0->unk2B - 1;
        }
        arg0->unk2A = func_801F6768(repeat, arg0->unk2B, arg0->unk2A);
        arg0->unk20 = func_801E59A0(D_801E7094[arg0->unk2A].unk04);
        func_801E58EC(0, arg0->unk28);
        func_801E5918(1, arg0->unk2A, arg0->unk26);
        switch (D_801E7094[arg0->unk2A].state) {
        case 0:
            if (newButtons & REMAP_BUTTONS) {
                arg0->unk2C = findNthSetBit(newButtons & REMAP_BUTTONS, 0);
                state = 8;
                goto again;
            }
            break;
        case 1:
            if (pressed & PADRdown) {
                state = 9;
                goto again;
            }
            break;
        }
        if (pressed & PADselect) {
            sendSpuCommand(2);
            for (i = 0; i < CONFIG_BUTTON_COUNT; i++) {
                g_gameState.config.buttons[i] = i + 1;
            }
            g_gameState.config.flags &= ~CONFIG_ANALOG;
            func_801F798C();
        }
        if (pressed & PADstart) {
            sendSpuCommand(2);
            state = 10;
            goto again;
        }
        if (pressed & PADLleft) {
            sendSpuCommand(1);
            arg0->unk29--;
            if (arg0->unk29 < 0) {
                arg0->unk29 = 2;
            }
        }
        if (pressed & PADLright) {
            sendSpuCommand(1);
            arg0->unk29++;
            if (arg0->unk29 >= 3) {
                arg0->unk29 = 0;
            }
        }
        break;
    case 8:
        found = -1;
        slot = arg0->unk2C;
        target = D_801E7094[arg0->unk2A].id + 1;
        for (i = 0; i < CONFIG_BUTTON_COUNT; i++) {
            if (g_gameState.config.buttons[i] == target) {
                found = i;
                break;
            }
        }
        if (found < 0) {
            // The original skips the func_801F0948 call on this path.
            sendSpuCommand(5);
            return;
        }
        g_gameState.config.buttons[found] = g_gameState.config.buttons[slot];
        g_gameState.config.buttons[slot] = target;
        sendSpuCommand(2);
        break;
    case 9:
        if (arg0->unk2A != 0) {
            if (!(g_gameState.config.flags & CONFIG_ANALOG)) {
                g_gameState.config.flags |= CONFIG_ANALOG;
            } else {
                g_gameState.config.flags &= ~CONFIG_ANALOG;
            }
        }
        func_801F798C();
        sendSpuCommand(2);
        break;
    case 10:
        *statePtr = 11;
    case 11:
        arg0->unk26 += 0xCC;
        if (arg0->unk26 >= 0x1000) {
            arg0->unk26 = 0x1000;
            *statePtr = 3;
        }
        func_801E58EC(0, arg0->unk28);
        func_801E5918(1, arg0->unk2A, arg0->unk26);
        break;
    case 12:
        *statePtr = 13;
    case 13:
        arg0->unk24 -= 0x100;
        if (arg0->unk24 <= 0) {
            arg0->unk24 = 0;
            func_801F18FC(&arg0->unk00);
            func_801F0BB0();
        }
        func_801E58EC(1, arg0->unk28);
        break;
    }
    func_801F0948(arg0->unk24);
}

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
static void *func_801E61A0(u8 *text, void *data, u8 *value, s32 x, s32 y)
{
    MenuDisplayConfig *s = &g_menuDisplayCfg;
    s32 xoff = x + 10;
    s32 yoff = y + 7;

    if (text != NULL)
    {
        value = func_801F0FEC(data, value, xoff, yoff, text, 7);
    }

    s->iconType = ICON_HELP;
    s->iconSubType = 0;
    s->windowBackgroundRect.x = x;
    s->windowBackgroundRect.w = 244;
    s->windowBackgroundRect.y = y;
    s->windowBackgroundRect.h = 22;

    return DrawMenuWindow(data, value, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E625C(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 color;
    u32 half;
    s32 clutRow;
    s32 width;
    DR_TWIN *texWindow;
    ModeSprt *fill;
    ModeSprt *track;

    color = g_menuTint[MENU_TINT_NORMAL];
    clutRow = 8;
    if (arg5 == 0) {
        clutRow = 2;
        half = color >> 1;
        half &= 0x7F7F7F;
        color = half | (color & COLOUR_WORD_CODE);
    }
    width = arg4 * 96 / ONE;
    if (width == 0) {
        width = 1;
    }

    arg1 = drawIcon(arg0, arg1, ICON_BAR_FRAME, arg2, arg3, color);
    texWindow = arg1;
    setTexWindowOff(texWindow);
    addPrimFast(arg0, texWindow);

    arg1 = texWindow + 1;
    fill = arg1;
    setSprtRGBC(fill, color);
    setSprtMode(fill, 1, 0, getTPage(0, 0, ICON_TPAGE_X, ICON_TPAGE_Y), getTexWindow(0, 16, 8, 8));
    setSprtCode(fill);
    setXY0(fill, arg2 + 8, arg3 + 3);
    setWH(fill, width, 8);
    setSprtUVClut(fill, 0, 0, getClut(ICON_CLUT_X, ICON_CLUT_Y) + clutRow * 64);
    addPrimFast(arg0, fill);

    arg1 = fill + 1;
    track = arg1;
    setSprtRGBC(track, color);
    setSprtMode(track, 1, 0, getTPage(0, 0, ICON_TPAGE_X, ICON_TPAGE_Y), getTexWindow(184, 240, 8, 16));
    setSprtCode(track);
    setXY0(track, arg2 + 8, arg3);
    setWH(track, 96, 16);
    setSprtUVClut(track, 0, 0, getClut(ICON_CLUT_X, GAUGE_TRACK_CLUT_Y));
    addPrimFast(arg0, track);
    return track + 1;
}

static void *func_801E6438(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    u8 *text;
    s32 width;
    s32 x;
    s32 y;
    MenuDisplayConfig *config;

    y = arg4 + 5;
    text = func_801E59A0(arg0->unk29 + 50);
    width = getFirstLineWidth(text);
    x = arg3 + (284 - width) / 2;
    arg2 = func_801F0FEC(arg1, arg2, x, y, text, 7);
    config = &g_menuDisplayCfg;
    config->iconType = ICON_NONE;
    config->iconSubType = 0;
    config->windowBackgroundRect.x = arg3;
    config->windowBackgroundRect.y = arg4;
    config->windowBackgroundRect.w = 284;
    config->windowBackgroundRect.h = 20;
    arg2 = func_801F5F60(arg1, arg2, g_menuTint[MENU_TINT_NORMAL], 3);
    return DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E6538(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    u32 tint;
    s32 i;
    u32 color;
    s32 x;
    s32 y;
    s32 textId;
    MenuDisplayConfig *config;
    const CfgEntry *entry;

    config = &g_menuDisplayCfg;
    tint = g_menuTint[MENU_TINT_NORMAL];
    i = 0;
    entry = D_801E7094;
    while (1) {
        if (entry->id == CFG_ENTRY_END) {
            break;
        }
        color = DIALOG_COLOR_WHITE;
        x = arg3 + 15;
        y = arg4 + entry->unk03;
        if (entry->state == 0) {
            arg2 = drawIcon(arg1, arg2, reverseButtonRemap(entry->id) + ICON_BUTTON_L2, x, y, tint);
            x = arg3 + 33;
            arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E59A0(71), color);
        } else {
            textId = entry->id;
            if (g_gameState.config.flags & CONFIG_ANALOG) {
                if (textId == 9) {
                    textId = 70;
                } else {
                    textId = 69;
                }
            } else {
                if (textId == 9) {
                    textId = 69;
                } else {
                    textId = 70;
                }
            }
            if (GetAnalogStickAxis(0, PAD_AXIS_X2, 0) < 0) {
                color = 0;
            }
            arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E59A0(textId), color);
        }

        x = arg3 + 95;
        if (GetGameVersion() == VERSION_GERMANY) {
            x = arg3 + 111;
        }
        if (GetGameVersion() == VERSION_FRANCE) {
            x = arg3 + 121;
        }
        if (GetGameVersion() == VERSION_ITALY) {
            x = arg3 + 123;
        }
        if (GetGameVersion() == VERSION_SPAIN) {
            x = arg3 + 121;
        }
        arg2 = func_801F0FEC(arg1, arg2, x, y, func_801E59A0(i + 20 + arg0->unk29 * 10), color);
        i++;
        entry++;
    }
    config->iconType = ICON_NONE;
    config->iconSubType = 0;
    config->windowBackgroundRect.x = arg3;
    config->windowBackgroundRect.y = arg4;
    config->windowBackgroundRect.w = 284;
    config->windowBackgroundRect.h = 111;
    return DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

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
static void *func_801E67A8(CfgContext *a0, void *a1, u8 *a2, s32 a3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    cfg->iconType = ICON_NONE;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = a3;
    cfg->windowBackgroundRect.w = 284;
    cfg->windowBackgroundRect.h = 37;
    cfg->windowBackgroundRect.y = arg4;
    return DrawMenuWindow(a1, a2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E6804(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    u8 *text;
    s32 offset;
    MenuDisplayConfig *config;

    text = func_801E59A0(64);
    offset = getTextSize(text) & 0xFFFF;
    offset = 284 - offset;
    arg2 = func_801F0FEC(arg1, arg2, arg3 + offset / 2, arg4 + 5, text, 7);
    config = &g_menuDisplayCfg;
    config->iconType = ICON_NONE;
    config->iconSubType = 0;
    config->windowBackgroundRect.x = arg3;
    config->windowBackgroundRect.y = arg4;
    config->windowBackgroundRect.w = 284;
    config->windowBackgroundRect.h = 20;
    return DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E68E4(CfgContext *arg0, void *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    s32 y;

    y = arg4 + 27;
    arg2 = func_801E6438(arg0, arg1, arg2, arg3, y);
    y = arg4 + 47;
    arg2 = func_801E6538(arg0, arg1, arg2, arg3, y);
    y = arg4 + 158;
    arg2 = func_801E67A8(arg0, arg1, arg2, arg3, y);
    y = arg4 + 195;
    return func_801E6804(arg0, arg1, arg2, arg3, y);
}

static void *func_801E698C(CfgContext *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    func_801E6E58_entry *entry;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    GameState *state = &g_gameState;
    u8 *bytes; // the config block, then each string: the match needs one variable for both
    s32 clut;
    s32 pairClut;
    s32 x;
    s32 y;
    s32 iconY;
    s32 target;
    s32 value;
    s32 limit;

    entry = D_801E6FD4;
    y = arg4 + 5;
    // The match needs a label inside this block: with a normal loop the compiler splits entry into two pointers.
    do {
        iconY = arg4 + 8;
    top:
        if (entry->unk00 == D_801E6FD4_END) {
            break;
        }
        clut = 7;
        switch (entry->unk06) {
        case 2:
            if (arg0->flag_2D == 0) {
                pairClut = 0;
                clut = 0;
                goto drawPair;
            }
            // fallthrough
        case 0:
        case 1:
            pairClut = 7;
            if (state->config.flags & entry->unk08) {
                pairClut = 1;
            }
        drawPair:
            // Here and below, the match needs x set before the func_801E59A0 call.
            x = arg3 + 181;
            bytes = func_801E59A0(entry->unk02);
            arg2 = func_801F0FEC(arg1, arg2, x, y, bytes, pairClut);
            x = arg3 + 259;
            if (pairClut != 0) {
                pairClut = (pairClut == 1) ? 7 : 1;
            }
            bytes = func_801E59A0(entry->unk04);
            arg2 = func_801F0FEC(arg1, arg2, x, y, bytes, pairClut);
            break;
        case 4:
            if (arg0->flag_2E == 0) {
                clut = 0;
            }
            // fallthrough
        case 3:
        case 5:
            // The table's unk8 is a byte offset into the config block.
            bytes = (u8 *)&g_gameState.config;
            value = entry->unk0A;
            /** The config byte holds a level from 0 to 4. The slider position
                runs from ONE at level 0 down to 0 at level 4, a quarter of ONE
                per level, and each call moves it 170 closer. */
            target = (4 - bytes[entry->unk08]) * (ONE / 4);
            x = arg3 + 185;
            if (value < target) {
                value += 170;
                limit = target; // without the copy the compiler tests this the other way round
                value = (value < 0) ? 0 : (limit < value) ? target : value;
            }
            if (value > target) {
                value -= 170;
                value = (value < target) ? target : (value > ONE) ? ONE : value;
            }
            entry->unk0A = value;
            arg2 = func_801E625C(arg1, arg2, x, y, value, clut);
            x = arg3 + 161;
            if (entry->unk06 != 5) {
                arg2 = drawIconClut(arg1, arg2, 320, x, iconY, g_menuTint[MENU_TINT_NORMAL], (clut << 6) + 2);
            } else {
                bytes = func_801E59A0(72);
                arg2 = func_8002C56C(arg1, arg2, x, iconY, bytes, clut);
            }
            x = arg3 + 299;
            if (entry->unk06 != 5) {
                arg2 = drawIconClut(arg1, arg2, 321, x, iconY, g_menuTint[MENU_TINT_NORMAL], (clut << 6) + 2);
            } else {
                bytes = func_801E59A0(73);
                arg2 = func_8002C56C(arg1, arg2, x, iconY, bytes, clut);
            }
            break;
        }
        x = arg3 + 24;
        iconY += 16;
        bytes = func_801E59A0(entry->unk00);
        arg2 = func_801F0FEC(arg1, arg2, x, y, bytes, clut);
        entry++;
        y += 16;
        goto top;
    } while (0);
    // The match needs the rect stored in this order.
    cfg->iconType = ICON_NONE;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 336;
    cfg->windowBackgroundRect.h = 183;
    return DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E6D34(CfgContext *arg0, void *arg1, u8 *arg2) {
    void *packet;
    s32 offset;
    s32 x;
    s32 y;

    func_801F1AFC();
    setMenuBrightness(arg0->unk24);
    packet = getDisplayListHead();
    if (arg0->unk26 < ONE) {
        offset = g_menuEasingTable[arg0->unk26 / 64];
        offset = offset * 150 / ONE;
        x = offset + 75;
        arg2 = func_801E68E4(arg0, arg1, arg2, x, 0);
    }
    y = 31;
    arg2 = func_801E698C(arg0, arg1, arg2, 24, y);
    y = 6;
    arg2 = func_801E61A0(arg0->unk20, arg1, arg2, 24, y);
    func_801F1B10();
    storeGpuPacket(packet);
    return arg2;
}

void func_801E6E58(s32 arg0) {
    CfgContext *ctx = func_801F179C(func_801E59F8, func_801E6D34);
    const void *config = &g_gameState.config;
    const u8 *bytes = config;
    func_801E6E58_entry *entry;

    D_801E70EC = 0;
    func_801F0948(0);
    while (1) {
        entry = &D_801E6FD4[D_801E70EC];
        if (entry->unk00 == 0xFFFF) {
            break;
        }
        switch (entry->unk06) {
        case 3:
        case 4:
        case 5:
            entry->unk0A = (4 - bytes[entry->unk08]) * (ONE / 4);
            break;
        }
        D_801E70EC++;
    }
    if (ctx != NULL) {
        func_801E587C(ctx);
        ctx->unk24 = 0;
        ctx->unk26 = ONE;
        ctx->unk29 = 0;
        ctx->unk2B = func_801E5820(ctx);
        func_801E59F8(ctx);
    }
}
