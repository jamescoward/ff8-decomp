#include "common.h"
#include "battle.h"
#include "gamestate.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "numstr.h"
#include "menu_tint.h"
#include "card.h"
#include "menugf.h"
#include "psxsdk/libgte.h"
#include "gf.h"
#include "gf_curve.h"
#include "render.h"
#include "game.h"
#include "ui/icon.h"
#include "ui/sprite.h"
#include "ui/font.h"
#include "menumain2b.h"
#include "ability_list.h"
#include "ui/text.h"
#include "ui/display.h"
#include "snd_sfx.h"
#include "overlay.h"
#include "psxsdk/libetc.h"

s32 func_801E6A8C(s32, s32, s32, s32, s32);
void *func_801E70A8(void *, void *, s32, s32, s32);
void *func_801E7480(func_801E6BB8_arg0 *, void *, void *, s32, s32, s32);
static void *func_801E6BB8(func_801E6BB8_arg0 *a0, void *a1, void *a2, s32 a3, s32 arg4);
static void func_801E5800(func_801E6BB8_arg0 *arg0, s32 arg1);
static void func_801E592C(s32 a0);
static void func_801E59E0(s32 arg0, s32 arg1, AbilityListEntry *arg2);
static void *func_801E6884(void *, void *, s32, s32, s32, s32);
static void *func_801E69B0(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 arg4);
static void *func_801E6E3C(func_801E6BB8_arg0 *, void *, void *, s32, s32, s32);
static void *func_801E733C(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4);

#define GF_ICONS_PER_ROW 8
#define GF_ICON_COLUMN_SPACING 40
#define GF_ICON_ROW_SPACING 72
#define GF_ICON_ORIGIN_X 12
#define GF_ICON_ORIGIN_Y 14
#define GF_ICON_GRID_ORIGIN_X 36
#define GF_ICON_GRID_ORIGIN_Y 70
#define GF_LIST_ROWS 11
#define GF_LIST_ROW_SPACING 13
#define GF_LIST_SLIDE_WIDTH 240
#define FUNC_801E7988_SLIDE_WIDTH 384
#define GF_LIST_ORIGIN_X 159
#define GF_LIST_ORIGIN_Y 66

static void func_801E5800(func_801E6BB8_arg0 *arg0, s32 arg1) {
    s32 lookup;
    s32 tableIdx;
    s32 xOffset;

    lookup = arg0->unk2C;
    if (lookup != 0) {
        lookup = ONE - lookup;
        tableIdx = lookup / 64;
        lookup = g_menuEasingTable[tableIdx];
    } else {
        lookup = ONE;
    }
    xOffset = lookup * GF_LIST_SLIDE_WIDTH / ONE;
    arg1 = arg1 % GF_LIST_ROWS;
    func_801F0994(0, xOffset + GF_LIST_ORIGIN_X, arg1 * GF_LIST_ROW_SPACING + GF_LIST_ORIGIN_Y);
}

/**
 * @brief Display a GF stat value from a lookup table.
 *
 * Copies 8 halfwords from D_801E7DD0 into a local buffer, indexes
 * by @p a1 to get a base value, adds 0x32, and renders via
 * func_801F0A34 at position (a0, 0) with width 0xD.
 *
 * @param a1 Index into the stat table (0-7).
 */
void func_801E58C8(s32 a0, s32 a1) {
    s16 buf[32];
    func_801F5984(D_801E7DD0, buf, 8);
    func_801F0A34(a0, 0, buf[a1] + 0x32, 0xD);
}

/**
 * @brief Render a GF ability icon at a grid position.
 *
 * Computes screen coordinates from a linear index @p a0 using an
 * 8-column grid layout: column = a0 % 8 (x = col * 40 + 0x24),
 * row = a0 / 8 (y = row * 72 + 0x46). Calls func_801F0994 to draw.
 *
 * @param a0 Linear index into the ability grid.
 */
static void func_801E592C(s32 a0) {
    s32 col;
    s32 row;

    // Computing each coordinate in separate steps is needed for the match. A single
    // expression per argument schedules the multiplies differently.
    col = a0 % GF_ICONS_PER_ROW;
    row = a0 / GF_ICONS_PER_ROW;
    col = col * GF_ICON_COLUMN_SPACING;
    row = row * GF_ICON_ROW_SPACING;
    col += GF_ICON_GRID_ORIGIN_X;
    row += GF_ICON_GRID_ORIGIN_Y;
    func_801F0994(0, col, row);
}

/**
 * @brief Configure GF ability display by looking up base and alternate addresses.
 *
 * Calls getMenuString(0x79) for a base lookup, passes the result with @p a1
 * to CopyString. Then calls getMagicNamePtr on @p a0+0x40 for an alternate
 * lookup, passing that result with @p a1 to AppendString.
 *
 * @param a1 Destination or context pointer for ability storage.
 */
void func_801E5988(s32 a0, u8 *a1) {
    u8 *val;
    val = getMenuString(0x79);
    CopyString(a1, val);
    val = getMagicNamePtr(a0 + 0x40);
    AppendString(a1, val);
}

static void func_801E59E0(s32 arg0, s32 arg1, AbilityListEntry *arg2) {
    s32 found;
    s32 i;
    u8 learning;

    learning = g_gameState.gfs[arg0].learning;
    found = 0;
    if (learning != 0) {
        for (i = 0; i < arg1; i++) {
            if (arg2[i].slotIndex == learning) {
                found = 1;
            }
        }
        if (found == 0) {
            g_gameState.gfs[arg0].learning = 0;
        }
    }
}

s32 func_801E5A60(func_801E6BB8_arg0 *arg0) {
    u16 inputRepeat;
    u16 inputNew;
    u16 *statePtr; // the match needs this pointer; writing arg0->unk10 directly changes the code
    u16 state;
    s32 i;

    inputRepeat = g_menuDisplayCfg.inputRepeat;
    inputNew = g_menuDisplayCfg.inputNew;
    if (D_801E7E88 != 0 && func_801F1200() != 0 && arg0->unk10 != 30) {
        arg0->unk34 = 0;
        arg0->unk10 = 30;
    }
    statePtr = &arg0->unk10;
    state = arg0->unk10;

// The match needs a label here: with while (1) and continue, the compiler moves the input tests out of the loop.
restart:
    switch (state) {
    case 0:
        arg0->unk55 = 0;
        arg0->unk30 = 0;
        arg0->unk20 = NULL;
        *statePtr = 1;
        break;
    case 1:
        if (pollCdReadStatus() == 0) {
            *statePtr = 2;
        }
        break;
    case 2:
        arg0->unk30 = 0;
        arg0->unk2A += 256;
        if (arg0->unk2A >= ONE) {
            arg0->unk2A = ONE;
            *statePtr = 3;
        }
        func_801E592C(arg0->unk35);
        break;
    case 3:
        *statePtr = 4;
        // fallthrough
    case 4: {
        s32 column = arg0->unk35 % GF_ICONS_PER_ROW;
        s32 row = arg0->unk35 / GF_ICONS_PER_ROW;

        if ((inputRepeat & PADLright) && column < GF_ICONS_PER_ROW - 1) {
            sendSpuCommand(1);
            column++;
        }
        if ((inputRepeat & PADLleft) && column > 0) {
            sendSpuCommand(1);
            column--;
        }
        if ((inputRepeat & PADLdown) && row <= 0) {
            sendSpuCommand(1);
            row++;
        }
        if ((inputRepeat & PADLup) && row > 0) {
            sendSpuCommand(1);
            row--;
        }
        arg0->unk35 = row * GF_ICONS_PER_ROW + column;
        func_801E592C(arg0->unk35);
        func_801E5988(arg0->unk35, arg0->unk3D);
        if (g_gameState.gfs[arg0->unk35].exists & GF_EXISTS) {
            arg0->unk20 = arg0->unk3D;
        } else {
            arg0->unk20 = NULL;
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 29;
            break;
        }
        if (inputRepeat & PADRdown) {
            arg0->unk31 = arg0->unk35;
            arg0->unk20 = NULL;
            if (g_gameState.gfs[arg0->unk31].exists & GF_EXISTS) {
                sendSpuCommand(2);
                arg0->unk34 = 1;
                *statePtr = 5;
            } else {
                sendSpuCommand(5);
            }
        }
        break;
    }
    case 5:
        *statePtr = 6;
        // fallthrough
    case 6:
        arg0->unk2A -= 256;
        if (arg0->unk2A <= 0) {
            arg0->unk2A = 0;
            arg0->unk30 = 1;
            D_801E7E84 = func_800369CC(arg0->unk31, D_801E7DD4, 1);
            func_801E59E0(arg0->unk31, D_801E7E84, D_801E7DD4);
            arg0->unk3B[0] = GF_LIST_ROWS;
            arg0->unk3B[1] = GF_LIST_ROWS;
            arg0->unk38 = 0;
            *statePtr = 7;
        }
        func_801E592C(arg0->unk35);
        break;
    case 7:
        arg0->unk2A += 256;
        if (arg0->unk2A >= ONE) {
            arg0->unk2A = ONE;
            *statePtr = 8;
        }
        break;
    case 8:
        *statePtr = 9;
        // fallthrough
    case 9:
        *statePtr = 10;
        // fallthrough
    case 10:
        *statePtr = 11;
        // fallthrough
    case 11:
        arg0->unk20 = func_801F08D4(1, 8, 1, 1);
        arg0->unk30 = 1;
        if ((inputRepeat & (PADLleft | PADLright)) && arg0->unk55 != 0) {
            sendSpuCommand(1);
            arg0->unk38 = arg0->unk38 == 0;
        }
        func_801E58C8(1, arg0->unk38);
        if (inputRepeat & PADRdown) {
            sendSpuCommand(2);
            *statePtr = 17;
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            arg0->unk35 = arg0->unk31;
            *statePtr = 16;
        }
        if ((inputRepeat & PADL1) && arg0->unk33 >= 2) {
            *statePtr = 12;
        }
        if ((inputRepeat & PADR1) && arg0->unk33 >= 2) {
            *statePtr = 14;
        }
        break;
    case 12:
        sendSpuCommand(1);
        func_801E58C8(1, arg0->unk38);
        arg0->unk2E = -3968;
        arg0->unk32 = arg0->unk31;
        arg0->unk31 = func_80035B70(getGfAvailabilityMask(), arg0->unk31);
        D_801E7E84 = func_800369CC(arg0->unk31, D_801E7DD4, 1);
        func_801E59E0(arg0->unk31, D_801E7E84, D_801E7DD4);
        arg0->unk3B[0] = GF_LIST_ROWS;
        arg0->unk3B[1] = GF_LIST_ROWS;
        *statePtr = 13;
        break;
    case 13:
        func_801E58C8(1, arg0->unk38);
        arg0->unk2E += 128;
        if (arg0->unk2E >= 0) {
            arg0->unk2E = 0;
            *statePtr = 11;
        }
        if (inputNew & PADL1) {
            *statePtr = 12;
        }
        if (inputNew & PADR1) {
            *statePtr = 14;
        }
        break;
    case 14:
        sendSpuCommand(1);
        func_801E58C8(1, arg0->unk38);
        arg0->unk2E = 3968;
        arg0->unk32 = arg0->unk31;
        arg0->unk31 = func_80035B28(getGfAvailabilityMask(), arg0->unk31);
        D_801E7E84 = func_800369CC(arg0->unk31, D_801E7DD4, 1);
        func_801E59E0(arg0->unk31, D_801E7E84, D_801E7DD4);
        arg0->unk3B[0] = GF_LIST_ROWS;
        arg0->unk3B[1] = GF_LIST_ROWS;
        *statePtr = 15;
        break;
    case 15:
        func_801E58C8(1, arg0->unk38);
        arg0->unk2E -= 128;
        if (arg0->unk2E <= 0) {
            arg0->unk2E = 0;
            *statePtr = 11;
        }
        if (inputNew & PADL1) {
            *statePtr = 12;
        }
        if (inputNew & PADR1) {
            *statePtr = 14;
        }
        break;
    case 16:
        arg0->unk2A -= 256;
        if (arg0->unk2A <= 0) {
            arg0->unk2A = 0;
            arg0->unk20 = NULL;
            *statePtr = 1;
        }
        break;
    case 17: {
        s32 learning;
        s32 found;

        func_801E58C8(0, arg0->unk38);
        arg0->unk30 = 2;
        learning = g_gameState.gfs[arg0->unk31].learning;
        if (learning == 0xFF) {
            arg0->unk39[0] = 0;
            arg0->unk39[1] = 0;
        } else {
            for (found = 0; found < D_801E7E84; found++) {
                if (D_801E7DD4[found].slotIndex == learning) {
                    break;
                }
            }
            if (found == D_801E7E84) {
                arg0->unk39[0] = 0;
                arg0->unk39[1] = 0;
            } else {
                arg0->unk39[0] = found;
            }
        }
        arg0->unk37 = arg0->unk36 = arg0->unk39[0] / GF_LIST_ROWS;
        arg0->unk39[1] = arg0->unk39[0] = arg0->unk39[0] % GF_LIST_ROWS;
        for (i = 0; i < 2; i++) {
            if (arg0->unk39[i] >= arg0->unk3B[i]) {
                arg0->unk39[i] = arg0->unk3B[i] - 1;
            }
        }
        arg0->unk2C = 0;
        *statePtr = 18;
        break;
    }
    case 18: {
        s32 page = arg0->unk36;

        func_801E58C8(0, arg0->unk38);
        arg0->unk2C += 256;
        if (arg0->unk2C >= ONE) {
            arg0->unk2C = ONE;
            *statePtr = 19;
        }
        func_801E5800(arg0, arg0->unk39[page]);
        break;
    }
    case 19:
        *statePtr = 20;
        // fallthrough
    case 20: {
        s32 page = arg0->unk36;
        s32 index;

        func_801E58C8(0, arg0->unk38);
        func_801E5800(arg0, arg0->unk39[page]);
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 21;
            break;
        }
        if (inputNew & PADRdown) {
            s32 index = arg0->unk39[page] + arg0->unk36 * GF_LIST_ROWS;
            if (index < D_801E7E84) {
                sendSpuCommand(2);
                g_gameState.gfs[arg0->unk31].learning = D_801E7DD4[index].slotIndex;
                arg0->unk56 = 1;
            } else {
                sendSpuCommand(5);
            }
        }
        if (inputRepeat & PADLdown) {
            sendSpuCommand(1);
            arg0->unk39[page]++;
            if (arg0->unk39[page] >= arg0->unk3B[page]) {
                arg0->unk39[page] = 0;
            }
        }
        if (inputRepeat & PADLup) {
            sendSpuCommand(1);
            arg0->unk39[page]--;
            if (arg0->unk39[page] < 0) {
                arg0->unk39[page] = arg0->unk3B[page] - 1;
            }
        }
        index = arg0->unk39[page] + page * GF_LIST_ROWS;
        if (index < D_801E7E84) {
            arg0->unk20 = getAbilityDesc(D_801E7DD4[index].slotIndex);
        } else {
            arg0->unk20 = NULL;
        }
        if (D_801E7E84 > GF_LIST_ROWS) {
            if ((inputRepeat & PADLright) && arg0->unk36 == 0) {
                page = page == 0;
                arg0->unk37 = arg0->unk36;
                arg0->unk36 = page;
                arg0->unk28 = 3687;
                arg0->unk39[page] = arg0->unk39[arg0->unk37];
                if (arg0->unk39[page] >= arg0->unk3B[page]) {
                    arg0->unk39[page] = arg0->unk3B[page] - 1;
                }
                state = 25;
                goto restart;
            }
            if ((inputRepeat & PADLleft) && arg0->unk36 != 0) {
                page = page == 0;
                arg0->unk37 = arg0->unk36;
                arg0->unk36 = page;
                arg0->unk28 = -3687;
                arg0->unk39[page] = arg0->unk39[arg0->unk37];
                if (arg0->unk39[page] >= arg0->unk3B[page]) {
                    arg0->unk39[page] = arg0->unk3B[page] - 1;
                }
                state = 27;
                goto restart;
            }
        }
        break;
    }
    case 21:
        if (arg0->unk56 != 0) {
            for (i = 0; i < D_801E7E84; i++) {
                if (g_gameState.gfs[arg0->unk31].learning == D_801E7DD4[i].slotIndex && D_801E7DD4[i].type == 2) {
                    state = 23;
                    goto restart;
                }
            }
        }
        *statePtr = 22;
        // fallthrough
    case 22: {
        s32 page = arg0->unk36;

        arg0->unk56 = 0;
        func_801E58C8(0, arg0->unk38);
        arg0->unk2C -= 256;
        if (arg0->unk2C <= 0) {
            *statePtr = 9;
        }
        func_801E5800(arg0, arg0->unk39[page]);
        break;
    }
    case 23:
        func_801F728C(func_801F08D4(1, 8, 4, 0), 104);
        arg0->unk57 = 1;
        *statePtr = 24;
        // fallthrough
    case 24:
        arg0->unk57 = func_801F6768(inputRepeat, 2, arg0->unk57);
        func_801F6F88(arg0->unk57);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (arg0->unk57 != 0) {
                arg0->unk57 = 0xFF;
                *statePtr = 20;
            } else {
                arg0->unk57 = 0xFF;
                *statePtr = 22;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            arg0->unk57 = 0xFF;
            *statePtr = 20;
        }
        break;
    case 25: {
        s32 index;

        arg0->unk24 = arg0->unk20;
        sendSpuCommand(1);
        index = arg0->unk39[arg0->unk36] + arg0->unk36 * GF_LIST_ROWS;
        if (index < D_801E7E84) {
            arg0->unk20 = getAbilityDesc(D_801E7DD4[index].slotIndex);
        } else {
            arg0->unk20 = NULL;
        }
        func_801E58C8(0, arg0->unk38);
        func_801E5800(arg0, arg0->unk39[arg0->unk36]);
        *statePtr = 26;
        break;
    }
    case 26:
        func_801E58C8(0, arg0->unk38);
        func_801E5800(arg0, arg0->unk39[arg0->unk36]);
        arg0->unk28 -= 409;
        if (arg0->unk28 <= 0) {
            arg0->unk28 = 0;
            *statePtr = 20;
        }
        break;
    case 27: {
        s32 index;

        sendSpuCommand(1);
        arg0->unk24 = arg0->unk20;
        index = arg0->unk39[arg0->unk36] + arg0->unk36 * GF_LIST_ROWS;
        if (index < D_801E7E84) {
            arg0->unk20 = getAbilityDesc(D_801E7DD4[index].slotIndex);
        } else {
            arg0->unk20 = NULL;
        }
        func_801E58C8(0, arg0->unk38);
        func_801E5800(arg0, arg0->unk39[arg0->unk36]);
        *statePtr = 28;
        break;
    }
    case 28:
        func_801E58C8(0, arg0->unk38);
        func_801E5800(arg0, arg0->unk39[arg0->unk36]);
        arg0->unk28 += 409;
        if (arg0->unk28 >= 0) {
            arg0->unk28 = 0;
            *statePtr = 20;
        }
        break;
    case 29:
        arg0->unk34 = 0;
        *statePtr = 30;
        // fallthrough
    case 30:
        arg0->unk2A -= 256;
        if (arg0->unk2A < 0) {
            arg0->unk2A = 0;
            func_801F18FC(&arg0->unk00);
            func_801F0BB0();
        }
        if (func_801F1200() == 0) {
            func_801E592C(arg0->unk35);
        }
        break;
    }
    func_801F0948(arg0->unk2A);
    if (D_801E7E88 != 0 && arg0->unk34 == 0) {
        func_801F0948(arg0->unk2A);
        func_801F1DB0(arg0->unk2A);
    }
    return 1;
}

static void *func_801E6884(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 buf[16];
    s32 color;
    s32 digitBase;
    s32 textX;

    digitBase = g_numberFormat.digits[0];
    arg1 = DrawPortrait(arg0, arg1, arg4 + 0x20, arg2, arg3, g_menuTint[MENU_TINT_NORMAL]);
    color = func_801F3FB4(func_801F2240(arg4));
    arg1 = drawIconClut(arg0, arg1, 0x15, arg2 - 2, arg3 + 0x34, g_menuTint[MENU_TINT_NORMAL], (color << 6) + 2);
    textX = arg2 + 0xA;
    intToDecStringShort(arg5, buf, digitBase);
    replaceLeadingZeros(&buf[2], 2, digitBase, *getMenuString(0xB));
    return func_8002C56C(arg0, arg1, textX, arg3 + 0x34, &buf[2], color);
}

static void *func_801E69B0(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 arg4) {
    s32 i;
    s32 x;
    s32 y;
    s32 level;

    for (i = 0; i < GF_COUNT; i++) {
        if ((arg4 >> i) & 1) {
            x = (i % GF_ICONS_PER_ROW) * GF_ICON_COLUMN_SPACING + GF_ICON_ORIGIN_X;
            y = (i / GF_ICONS_PER_ROW) * GF_ICON_ROW_SPACING + GF_ICON_ORIGIN_Y;
            level = g_battleChars.gfs[i].level;
            arg1 = func_801E6884(arg0, arg1, arg2 + x, arg3 + y, i, level);
        }
    }
    return arg1;
}

// The OT and the packet cursor arrive as s32 because every MenuRowCallback shares that type, so they are pointers stored in integers.
s32 func_801E6A8C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 buf[0x80];
    s32 result = arg1;
    // dataPtr holds a different kind of value for each panel. For this one it is the address of a table of encoded strings.
    u8 *itemText = ((u8 **)g_menuDisplayCfg.dataPtr)[arg2];

    if (itemText != NULL) {
        s32 deltaX = arg4 + 10;
        s32 x = g_menuDisplayCfg.windowBackgroundRect.x + deltaX;
        s32 y = g_menuDisplayCfg.windowBackgroundRect.y + 9;

        decodeMessage(itemText, buf, -1);
        result = func_801F0FEC((void *)arg0, (void *)arg1, x, y, buf, 7);
    }
    return result;
}

/**
 * @brief Configure GF ability list display and register callback.
 *
 * Sets up g_menuDisplayCfg display config with icon 0x55, dimensions 0x144 x 0x1A,
 * scroll enabled, and page mode. Reads total item count from offset 0x28
 * and data pointer from offset 0x20. Registers func_801E6A8C as callback.
 *
 * @param a0 Source data structure.
 * @param a1 First callback parameter.
 * @param a2 Second callback parameter.
 * @param a3 X position for display config.
 * @param arg4 Y position for display config.
 */
void *func_801E6B3C(func_801E6BB8_arg0 *a0, void *a1, void *a2, s32 a3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    cfg->iconType = 0x55;
    cfg->iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = a3;
    cfg->windowBackgroundRect.w = 0x144;
    cfg->windowBackgroundRect.h = 0x1A;
    cfg->columnCount = 1;
    cfg->pageStart = 0;
    cfg->pageEnd = 1;
    cfg->windowBackgroundRect.y = arg4;
    cfg->scrollOffset = a0->unk28;
    // dataPtr is a pointer kept in an integer field.
    cfg->dataPtr = (s32)&a0->unk20;
    return func_801EFBB4(a1, a2, func_801E6A8C);
}

static const s16 D_801E7DCC[] = {-1, 0};

static void *func_801E6BB8(func_801E6BB8_arg0 *a0, void *a1, void *a2, s32 a3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    const s16 *stringIds;
    void *prim;
    s32 x;
    s32 y;

    x = a3 + 26;
    y = arg4 + 6;
    if (a0->unk30 != 0) {
        stringIds = D_801E7DD0;
    } else {
        stringIds = D_801E7DCC;
    }
    prim = func_801F5A38(a1, a2, x, y, 8, stringIds, 1);
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = a3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = 244;
    cfg->windowBackgroundRect.h = 18;
    return DrawMenuWindow(a1, prim, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * @brief Set up GF summary display with icon and border rendering.
 *
 * Calls getGfAvailabilityMask to get a status value, then passes it along with
 * position constants to func_801E69B0 for rendering. Configures g_menuDisplayCfg
 * with icon 0x50, position (0x18, 0x38), dimensions (0x150 x 0xA0), and
 * calls DrawMenuWindow for final display.
 *
 * @param a0 GF context pointer.
 * @param a1 Render context.
 */
void * func_801E6C84(void *a0, void *a1) {
    void *ctx = a0;
    void *renderCtx = a1;
    void *result;
    u8 *cfg;

    result = func_801E69B0(ctx, renderCtx, 0x18, 0x38, getGfAvailabilityMask());
    cfg = &g_menuDisplayCfg;
    *(u8 *)(cfg + 0x10) = 0x50;
    *(u8 *)(cfg + 0x11) = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = 24;
    *(s16 *)(cfg + 0x02) = 0x38;
    *(s16 *)(cfg + 0x04) = 0x150;
    *(s16 *)(cfg + 0x06) = 0xA0;
    return DrawMenuWindow(ctx, result, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * @brief Render a GF ability entry with conditional highlight.
 *
 * Tests a bit in the g_gameState ability table at offset 0x4E8, indexed by
 * @p arg4 (stride 152) and shifted by @p arg6. If the bit is set, renders
 * a highlighted entry via drawIcon; otherwise skips. Then renders the
 * ability name and icon via func_801F0FEC and func_801F4EA8.
 *
 * @param a0    Entity/context pointer
 * @param a1    Display string or value (updated if highlighted)
 * @param a2    X position
 * @param a3    Y position
 * @param arg4  GF index (stride 152 into g_gameState)
 * @param arg5  Parameter passed to getCharName
 * @param arg6  Bit shift amount for ability flag test
 * @param arg7  Icon type (u16)
 * @param arg8  Extra parameter for func_801F0FEC
 */
void *func_801E6D20(void *a0, void *a1, s32 a2, s32 a3, s32 arg4, volatile unsigned int arg5, s32 arg6, u16 arg7, s32 arg8) {
    int new_var5;
    s32 new_var;
    s32 new_var4;
    unsigned char new_var3;
    s32 base;
    s32 new_var2;
    u8 *ret;
    s32 result;

    new_var = arg5;
    ret = getCharName(new_var);
    new_var3 = 2;
    new_var5 = 0x4E8;
    base = (s32)&g_gameState;
    new_var2 = arg4;

    if (((*((u16 *)((base + ((2 * new_var2) * 76)) + new_var5))) >> arg6) & 1) {
        new_var4 = g_menuTint[MENU_TINT_NORMAL];
        result = (new_var2 = new_var4);
        a1 = drawIcon(a0, a1, 0xC0, a2 - 10, a3, result);
    }

    arg4 = a2;
    do { new_var2 = arg4; } while (0);
    arg6 = a3;
    new_var4 = arg6;
    result = func_801F0FEC(a0, a1, arg4, arg6, ret, arg8);
    return func_801F4EA8(a0, result, new_var2 + 0x6C, new_var4 + new_var3, arg7);
}

static void *func_801E6E3C(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u16 compat[PARTY_SLOT_COUNT];
    u8 colors[PARTY_SLOT_COUNT];
    u8 chars[PARTY_SLOT_COUNT];
    u16 mask;
    u8 *str;
    s32 i;
    s32 j;
    s32 id;
    s32 charId;
    s32 color;
    s32 value;
    s32 x;
    s32 y;
    CharacterData *character;

    // The match needs the values passed on to go through color and value.
    color = DIALOG_COLOR_WHITE;
    str = func_801F08D4(1, 8, 2, 0);
    x = arg3;
    y = arg4;
    arg2 = func_801F0FEC(arg1, arg2, x, y, str, color);
    y += 14;
    if (g_gameState.mainData.partyLockFlag & PARTY_LOCK_LOCKED) {
        mask = 0;
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            id = g_gameState.mainData.party.partyMembers[i];
            if (id != PARTY_SLOT_EMPTY) {
                color = func_801F3FB4(g_gameState.chars[id].statusFlags);
                charId = g_gameState.chars[id].characterId;
                mask |= 1 << charId;
                value = g_gameState.chars[id].gfCompatibility[arg5];
                compat[charId - CHAR_LAGUNA] = value;
                colors[charId - CHAR_LAGUNA] = color;
                chars[charId - CHAR_LAGUNA] = id;
            }
        }
        for (i = CHAR_LAGUNA; i <= CHAR_WARD; i++) {
            if ((mask >> i) & 1) {
                color = colors[i - CHAR_LAGUNA];
                arg2 = func_801E6D20(arg1, arg2, x, y, chars[i - CHAR_LAGUNA], i, arg0->unk31, compat[i - CHAR_LAGUNA], color);
                y += 13;
            }
        }
        return arg2;
    }
    // Walking a pointer and counting in a variable of its own are both needed for the match.
    character = g_gameState.chars;
    for (j = 0; j < CHARACTER_COUNT; j++, character++) {
        if (character->exists & CHAR_FLAG_PRESENT) {
            color = func_801F3FB4(character->statusFlags);
            arg2 = func_801E6D20(arg1, arg2, x, y, j, j, arg0->unk31, character->gfCompatibility[arg5], color);
            y += 13;
        }
    }
    return arg2;
}

void *func_801E70A8(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 buf[16];
    u8 text[16];
    u8 separator[2];
    MenuDisplayConfig *cfg;
    AbilityListEntry *entry;
    u8 *name;
    s32 digitBase;
    s32 index;
    s32 rowX;
    s32 rowY;
    s32 x;
    s32 y;
    s32 color;

    separator[0] = getMenuString(0xB)[0x12];
    separator[1] = 0;
    digitBase = getMenuString(0xB)[1];
    getMenuString(0xB); // the result is never used, but the original makes this call
    cfg = &g_menuDisplayCfg;
    index = arg2 * GF_LIST_ROWS + arg3;
    entry = &D_801E7DD4[index];
    if (index < D_801E7E84) {
        rowX = g_menuDisplayCfg.windowBackgroundRect.x + arg4;
        rowY = cfg->windowBackgroundRect.y + arg3 * GF_LIST_ROW_SPACING;
        if (entry->slotIndex == cfg->unk1E[0]) {
            x = rowX + 7;
            y = rowY + 9;
            arg1 = drawIcon(arg0, arg1, ICON_BIG_ARROW_RIGHT, x, y, g_menuTint[MENU_TINT_NORMAL]);
        }
        y = rowY + 10;
        arg1 = drawIcon(arg0, arg1, entry->category + ICON_ABILITY_JUNCTION, rowX + 19, y - 2, g_menuTint[MENU_TINT_NORMAL]);
        x = rowX + 34;
        color = DIALOG_COLOR_WHITE;
        name = getAbilityName(entry->slotIndex);
        if (entry->type == 1) {
            color = DIALOG_COLOR_GRAY;
        }
        arg1 = func_801F0FEC(arg0, arg1, x, y, name, color);
        if (entry->type == 1) {
            intToDecStringShort(entry->gsValue, buf, digitBase);
            replaceLeadingZeros(buf, 4, digitBase, getMenuString(0xB)[0]);
            CopyString(text, &buf[2]);
            AppendString(text, separator);
            intToDecStringShort(entry->gfDataValue, buf, digitBase);
            replaceLeadingZeros(buf, 4, digitBase, getMenuString(0xB)[0]);
            AppendString(text, &buf[2]);
            x = rowX + 152;
            y = rowY + 14;
            arg1 = func_8002C56C(arg0, arg1, x, y, text, color);
        } else {
            x = rowX + 148;
            y = rowY + 12;
            arg1 = drawIcon(arg0, arg1, ICON_COMPLETE, x, y, g_menuTint[MENU_TINT_NORMAL]);
        }
    }
    return arg1;
}

static void *func_801E733C(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 arrows;
    s32 x;
    s32 y;

    cfg->iconType = ICON_ABILITY;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3 + 144;
    cfg->windowBackgroundRect.y = arg4 + 56;
    cfg->windowBackgroundRect.w = 216;
    cfg->windowBackgroundRect.h = 160;
    cfg->columnCount = GF_LIST_ROWS;
    cfg->pageStart = arg0->unk36;
    cfg->pageEnd = arg0->unk37;
    cfg->scrollOffset = arg0->unk28;
    cfg->unk1E[0] = g_gameState.gfs[arg0->unk31].learning;
    if (D_801E7E84 > GF_LIST_ROWS) {
        x = cfg->windowBackgroundRect.x + 40;
        y = cfg->windowBackgroundRect.y;
        arg2 = func_801F5F30(arg1, arg2, x, y, g_menuTint[MENU_TINT_NORMAL], arg0->unk36);
        arrows = 1;
        if (arg0->unk36 == 0) {
            arrows = 2;
        }
        arg2 = func_801F5F60(arg1, arg2, g_menuTint[MENU_TINT_NORMAL], arrows);
    }
    return func_801EFBB4(arg1, arg2, func_801E70A8);
}

#ifdef NON_MATCHING
void *func_801E7480(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 buf[16];
    u8 text[16];
    u8 separator[2];
    GfSaveData *gf;
    AbilityCategoryInfo *info;
    u8 *entry;
    s32 learning;
    s32 category;
    s32 digitBase;
    s32 cap;
    s32 i;
    s32 x;
    s32 y;
    s32 color;
    u32 *words;

    color = DIALOG_COLOR_WHITE;
    x = arg3;
    y = arg4;
    gf = &g_gameState.gfs[arg5];
    arg2 = func_801F0FEC(arg1, arg2, x, y, func_801F08D4(1, 8, 3, 0), color);
    learning = gf->learning;
    if (learning != 0) {
        category = getAbilityCategory(learning);
        words = gf->completeAbilities;
        if (words[learning / 32] & (1 << (learning & 0x1F))) {
            y += 32;
            arg2 = drawIcon(arg1, arg2, ICON_COMPLETE, x, y, g_menuTint[MENU_TINT_NORMAL]);
        } else {
            separator[0] = getMenuString(0xB)[0x12];
            separator[1] = 0;
            digitBase = getMenuString(0xB)[1];
            getMenuString(0xB); // the result is never used, but the original makes this call
            for (i = 0; i < GF_ABILITY_SLOT_COUNT; i++) {
                if (g_kernel.junctionableGfs[arg5].abilities[i].abilityId == learning) {
                    info = &D_80053C3C[category];
                    // The category info locates its table in g_kernel by byte offset and byte stride.
                    entry = (u8 *)&g_kernel + info->dataOffset;
                    entry += info->stride * (learning - info->startIndex);
                    cap = ((AbilityEntry *)entry)->cap;
                    intToDecStringShort(g_gameState.gfs[arg5].aps[i], buf, digitBase);
                    replaceLeadingZeros(buf, 4, digitBase, getMenuString(0xB)[0]);
                    CopyString(text, &buf[2]);
                    AppendString(text, separator);
                    intToDecStringShort(cap, buf, digitBase);
                    replaceLeadingZeros(buf, 4, digitBase, getMenuString(0xB)[0]);
                    AppendString(text, &buf[2]);
                    y = arg4 + 32;
                    arg2 = func_8002C56C(arg1, arg2, arg3, y, text, color);
                }
            }
        }
        x = arg3;
        y = arg4 + 16;
        arg2 = drawIcon(arg1, arg2, category + ICON_ABILITY_JUNCTION, x, arg4 + 14, g_menuTint[MENU_TINT_NORMAL]);
        x += 14;
        arg2 = func_801F0FEC(arg1, arg2, x, y, getAbilityName(learning), color);
    }
    return arg2;
}
#else
INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E7480);
#endif

void *func_801E77B4(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    BattleGfEntry *gf;
    s32 color;
    s32 x;
    s32 y;
    s32 expToNext;

    gf = &g_battleChars.gfs[arg5];
    color = func_801F3FB4(func_801F2240(arg5));
    x = arg3 + 40;
    y = arg4 + 57;
    arg2 = DrawPortrait(arg1, arg2, arg5 + 32, x, y, g_menuTint[MENU_TINT_NORMAL]);
    x = arg3 + 79;
    arg2 = func_801F3994(getMagicNamePtr(arg5 + 64), arg1, arg2, x, y, color);
    y = arg4 + 75;
    arg2 = func_801F3ABC(gf->level, arg1, arg2, x, y, color);
    y = arg4 + 93;
    arg2 = func_801F3CE0(gf->hp, gf->maxHp, arg1, arg2, x, y, color);
    x = arg3 + 32;
    y = arg4 + 124;
    if (gf->level < 100) {
        expToNext = evalAbilityCurve(arg5, gf->level) - gf->exp;
    } else {
        expToNext = 0;
    }
    arg2 = func_801F3DE4(gf->exp, expToNext, arg1, arg2, x, y, 7);
    x = arg3 + 210;
    y = arg4 + 59;
    arg2 = func_801E6E3C(arg0, arg1, arg2, x, y, arg5);
    x = arg3 + 32;
    y = arg4 + 170;
    return func_801E7480(arg0, arg1, arg2, x, y, arg5);
}

void *func_801E7988(func_801E6BB8_arg0 *arg0, void *arg1, void *arg2) {
    void *packet;
    s32 lookup;
    s32 slide;
    s32 x;
    s32 y;
    s32 drawX;
    s32 drawY;

    packet = getDisplayListHead();
    lookup = arg0->unk2C;
    if (arg0->unk57 != 0xFF) {
        arg2 = func_801F6FE4(arg1, arg2, 1, ONE);
    }
    if (lookup != 0) {
        lookup = ONE - lookup;
        lookup = g_menuEasingTable[lookup / 64];
    } else {
        lookup = ONE;
    }
    x = 24;
    y = 10;
    if (arg0->unk34 == 0) {
        func_801F1AFC();
        setMenuBrightness(arg0->unk2A);
    }
    arg2 = func_801E6BB8(arg0, arg1, arg2, x, y);
    x = 30;
    y = 29;
    packet = func_801E6B3C(arg0, arg1, packet, x, y);
    if (arg0->unk34 != 0) {
        func_801F1AFC();
        setMenuBrightness(arg0->unk2A);
    }
    switch (arg0->unk30) {
    case 0:
        arg2 = func_801E6C84(arg1, arg2);
        break;
    case 2:
        x = lookup * GF_LIST_SLIDE_WIDTH / ONE;
        y = 0;
        arg2 = func_801E733C(arg0, arg1, arg2, x, y);
        // Falls through.
    case 1:
        slide = arg0->unk2E;
        x = y = 0;
        lookup = g_menuEasingTable[ABS(slide) / 64];
        if (slide < 0) {
            lookup = -lookup;
        }
        drawY = drawX = 0;
        if (lookup != 0) {
            lookup = lookup * FUNC_801E7988_SLIDE_WIDTH / ONE;
            drawX = lookup;
            if (slide > 0) {
                drawX -= FUNC_801E7988_SLIDE_WIDTH;
            } else {
                drawX += FUNC_801E7988_SLIDE_WIDTH;
            }
            arg2 = func_801E77B4(arg0, arg1, arg2, drawX, drawY, arg0->unk32);
            drawX = x + lookup;
            drawY = y;
        }
        arg2 = func_801E77B4(arg0, arg1, arg2, drawX, drawY, arg0->unk31);
        break;
    }
    func_801F1B10();
    storeGpuPacket(packet);
    return arg2;
}

/**
 * @brief Initialize GF menu overlay and register callbacks.
 *
 * Registers func_801E5A60 as the update callback and func_801E7988 as
 * the render callback via func_801F179C. Calls func_801F0948(0) to
 * initialize shared state. If registration succeeds, clears all menu
 * context fields (positions, flags, scroll state), loads the current
 * GF's data via getGfAvailabilityMask/popcount, and enters the update
 * callback.
 */
void func_801E7C20(s32 unused) {
    func_801E6BB8_arg0 *ctx;

    ctx = func_801F179C((s32)func_801E5A60, (s32)func_801E7988);
    func_801F0948(0);
    if (ctx != NULL) {
        ctx->unk30 = 0;
        ctx->unk31 = 0;
        ctx->unk36 = 0;
        ctx->unk37 = 0;
        ctx->unk28 = 0;
        ctx->unk35 = 0;
        ctx->unk20 = NULL;
        ctx->unk24 = NULL;
        ctx->unk2A = 0;
        ctx->unk34 = 0;
        ctx->unk2E = 0;
        ctx->unk33 = popcount(getGfAvailabilityMask());
        ctx->unk56 = 0;
        ctx->unk57 = 0xFF;
        func_801E5A60(ctx);
    }
}

/**
 * @brief Reset GF menu state and redraw.
 *
 * Calls func_801F1DBC to set menu mode to 4 (GF submenu reset),
 * clears the D_801E7E88 flag, and calls func_801E7C20 to redraw.
 *
 * @param a0 Pointer to GF menu context.
 */
void func_801E7CB8(u8 *a0) {
    func_801F1DBC(4);
    D_801E7E88 = 0;
    func_801E7C20(a0);
}

/**
 * @brief Initialize GF menu state and load resources.
 *
 * Sets menu mode to 4 via func_801F1DBC, enables the D_801E7E88 flag,
 * calls func_801E2ABC for setup, loads resources between 0x801D1000
 * and 0x801CD000 via func_801F1210, and redraws via func_801E7C20.
 *
 * @param a0 Pointer to GF menu context.
 */
void func_801E7CF4(u8 *a0) {
    func_801F1DBC(4);
    D_801E7E88 = 1;
    func_801E2ABC(a0);
    func_801F1210(PSX_RAM(u8, 0x801D1000), PSX_RAM(u8, 0x801CD000));
    func_801E7C20(a0);
}
