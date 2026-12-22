#include "common.h"
#include "ability_list.h"
#include "battle.h"
#include "ui/display.h"
#include "ui/icon.h"
#include "battle_results/number.h"
#include "menu.h"
#include "menuabl.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "menumain3.h"
#include "character.h"
#include "game.h"
#include "overlay.h"
#include "menuext.h"
#include "gamestate.h"
#include "item.h"
#include "psxsdk/libgte.h"
#include "ui/text.h"

typedef struct {
    /** 0x00 */ u16 unk00;
    /** 0x02 */ u16 unk02;
    /** 0x04 */ u8 unk04;
    /** 0x05 */ u8 unk05;
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
} func_801E59A0_arg1;

typedef struct {
    /** 0x00 */ u8 pad00[0x20];
    /** 0x20 */ SoundMenuState *unk20;
    /** 0x24 */ func_801E59A0_arg1 *unk24;
    /** 0x28 */ u8 *unk28;
    /** 0x2C */ u8 pad2C[4];
    /** 0x30 */ u8 *unk30;
    /** 0x34 */ u8 *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ u16 unk3A;
    /** 0x3C */ u8 pad3C[2];
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ u8 pad40[2];
    /** 0x42 */ u8 unk42;
    /** 0x43 */ u8 unk43;
    /** 0x44 */ u8 unk44;
    /** 0x45 */ u8 unk45;
    /** 0x46 */ u8 unk46;
    /** 0x47 */ u8 unk47;
    /** 0x48 */ u8 charIdx; // Character index into g_gameState.chars.
    /** 0x49 */ u8 unk49;
    /** 0x4A */ u8 pad4A;
    /** 0x4B */ u8 magicId; // Magic id (input to getMagicNamePtr).
    /** 0x4C */ u8 pad4C;
    /** 0x4D */ u8 unk4D;
    /** 0x4E */ u8 unk4E;
    /** 0x4F */ u8 pad4F;
    /** 0x50 */ u8 unk50;
    /** 0x51 */ u8 unk51;
    /** 0x52 */ u8 unk52;
    /** 0x53 */ u8 state; // Render state (0xFF = inactive).
} ExtMenuCtx;
#include "numstr.h"

extern u8 D_801E8C10[];
extern u8 D_801E8C20[];
extern u8 D_801E8D00[];
extern u8 D_801E8D80[];
extern func_801E59A0_arg1 D_801E8E00[];
extern u8 D_801E9600[];
void func_801E6748(ExtMenuCtx *arg0);
void *func_801E76D4(void *, void *, s32, s32, s32);
void *func_801E7858(void *, void *, s32, s32, s32);
void *func_801E7B00(void *, void *, s32, s32, s32);
void *func_801E7D88(void *, void *, s32, s32, s32);
void *func_801E8058(void *, void *, s32, s32, s32);
void *func_801E82B4(ExtMenuCtx *, void *, void *, s32, s32);

static s32 func_801E5880(s32 arg0);
static u8 *func_801E595C(u8 *arg0);
static u8 *func_801E59A0(s32 arg0, func_801E59A0_arg1 *arg1);
static u8 *func_801E5A1C(s32 arg0, func_801E59A0_arg1 *arg1);
static u8 *func_801E5A88(void);
static void func_801E5A94(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2);
static u8 *func_801E5AF8(s32 arg0, func_801E59A0_arg1 *arg1);
static s32 func_801E5B88(s32 arg0, func_801E59A0_arg1 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
static void func_801E5CF8(s32 arg0, s32 arg1);
static void func_801E5E20(ExtMenuCtx *arg0);
static void func_801E5E88(ExtMenuCtx *arg0);
static s32 func_801E60C4(s32 card);
static void func_801E6114(ItemSlot *arg0, s32 arg1, s32 arg2);
static s32 func_801E61B4(ExtMenuCtx *arg0);
static s32 func_801E6338(s32 arg0, s32 arg1);
static s32 func_801E63F4(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2);
static s32 func_801E6458(ExtMenuCtx *arg0, s32 arg1, s32 arg2);
static void *func_801E8598(ExtMenuCtx *arg0, void *arg1, void *arg2);

static void func_801E5CF8(s32 cursorRenderMode, s32 index);

/**
 * @brief Clear 8 bytes of extension state at D_801E8C10.
 *
 * Iterates backwards from index 7 to 0, setting each byte to zero.
 */
void func_801E5800(void) {
    s32 i = 7;
    s32 base = (s32)D_801E8C10;
    u8 *ptr = (u8 *)(base + 7);
top:
    *ptr = 0;
    i--;
    ptr--;
    if (i >= 0) goto top;
}

/**
 * @brief Clear D_801E8C20 array (0x6E entries of 2 bytes each) to zero.
 */
void func_801E5828(ExtMenuCtx *a0) {
    s32 i;
    u8 *ptr;

    i = 0;
    ptr = D_801E8C20;

    for (; i < 0x6E; i++) {
        ptr[0] = 0;
        ptr[1] = 0;
        ptr += 2;
    }
}

/** @brief Look up string @p a0 in menu text category 2. */
u8 *func_801E5854(s32 a0) {
    return func_801F08D4(1, 2, a0, 0);
}

static s32 func_801E5880(s32 arg0) {
    AbilityListEntry entries[22];
    s32 maxLevel = 0;
    s32 i;

    for (i = 0; i < GF_COUNT; i++) {
        if (g_gameState.gfs[i].exists & GF_EXISTS) {
            s32 remaining = func_800369CC(i, entries, 0);
            AbilityListEntry *entry;

            for (entry = entries; remaining > 0; remaining--, entry++) {
                if (entry->slotIndex == arg0 && maxLevel < g_battleChars.gfs[i].level) {
                    maxLevel = g_battleChars.gfs[i].level;
                }
            }
        }
    }
    return maxLevel;
}

static u8 *func_801E595C(u8 *arg0) {
    if (arg0 != NULL) {
        CopyString(D_801E8D80, arg0);
        return D_801E8D80;
    }
    return NULL;
}

static u8 *func_801E59A0(s32 arg0, func_801E59A0_arg1 *arg1) {
    s32 id = arg1->unk05;

    switch (arg0) {
    case 2:
        return getMagicNamePtr(id);
    case 0:
    case 1:
    case 3:
        return getItemName(id);
    case 4:
        return func_80023A54(id);
    default:
        return NULL;
    }
}

static u8 *func_801E5A1C(s32 arg0, func_801E59A0_arg1 *arg1) {
    s32 id = arg1->unk07;

    switch (arg0) {
    case 0:
    case 2:
        return getMagicNamePtr(id);
    case 1:
    case 3:
        return getItemName(id);
    case 4:
        return getItemName(id);
    default:
        return NULL;
    }
}

static u8 *func_801E5A88(void) {
    return D_801E9600;
}

static void func_801E5A94(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2) {
    u8 *text = func_801E5A88();

    text += arg1->unk00;
    while (1) {
        s32 ch = *text++;

        if (ch == MSG_NEWLINE) {
            break;
        }
        *arg2++ = ch;
    }
    CopyString(arg2, text);
}

static u8 *func_801E5AF8(s32 arg0, func_801E59A0_arg1 *arg1) {
    u8 *buffer = D_801E8D00;
    u8 *dst = buffer;
    u8 *text = func_801E5A88();

    text += arg1->unk00;
    do {
    } while (*text++ != MSG_NEWLINE);

    while (1) {
        s32 ch = *text++;

        if (ch == MSG_END) {
            break;
        }
        if (ch != MSG_NEWLINE) {
            *dst++ = ch;
        }
    }
    *dst = MSG_END;
    return buffer;
}

static s32 func_801E5B88(s32 arg0, func_801E59A0_arg1 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801E59A0_arg1 *entry = arg1;
    s32 id = arg3;
    s32 result = 0;
    s32 i;

    if (arg0 == 4) {
        id--;
    }
    for (i = 0; i < arg2; i++, entry++) {
        if (entry->unk05 != id) {
            continue;
        }
        if (arg5 < entry->unk04) {
            result = 0;
        } else if (arg4 < entry->unk06) {
            result = -(i + 1);
        } else {
            result = i + 1;
        }
        break;
    }
    return result;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E5C08);

static void func_801E5CF8(s32 arg0, s32 arg1) {
    s32 row = arg1 % 11;

    row *= 13;
    func_801F0A34(arg0, 0, 39, row + 65);
}

/**
 * @brief Render GF/summon entry at computed Y position with width 0x26.
 * @param a0 X position parameter
 * @param a1 Row index (multiplied by 13 and offset by 0x42 for Y position)
 */
void func_801E5D60(s32 a0, s32 a1) {
    func_801F0A34(a0, 0, 0x26, a1 * 13 + 0x42);
}

/**
 * @brief Render GF/summon entry at computed Y position with width 0xC8.
 * @param a0 X position parameter
 * @param a1 Row index (multiplied by 13 and offset by 0x42 for Y position)
 */
void func_801E5D98(s32 a0, s32 a1) {
    func_801F0A34(a0, 0, 0xC8, a1 * 13 + 0x42);
}

/**
 * @brief Render extension entry at Y position computed from row modulo 4.
 * @param a0 X position parameter
 * @param a1 Row index (modulo 4, multiplied by 13, offset by 0x43 for Y)
 */
void func_801E5DD0(s32 a0, s32 a1) {
    func_801F0A34(a0, 0, 0xD4, (a1 % 4) * 13 + 0x43);
}

static void func_801E5E20(ExtMenuCtx *arg0) {
    switch (arg0->unk45) {
    case 0:
    case 1:
    case 3:
    case 4:
        func_801E5CF8(0, arg0->unk49);
        break;
    case 2:
        func_801E5D60(0, arg0->unk49);
        break;
    }
}

static void func_801E5E88(ExtMenuCtx *arg0) {
    switch (arg0->unk45) {
    case 0:
    case 1:
    case 3:
    case 4:
        func_801E5CF8(1, arg0->unk49);
        break;
    case 2:
        func_801E5D60(1, arg0->unk49);
        break;
    }
}

/**
 * @brief Dispatches render call based on type byte at offset 0x45
 *
 * Reads a type indicator from the data structure. If type is 0, calls
 * func_801E5D98; if type is 2, calls func_801E5DD0. Both use the byte
 * at offset 0x4A as the row parameter.
 *
 * @param a0 Pointer to data structure
 */
void func_801E5EF0(u8 *a0) {
    switch (a0[0x45]) {
    case 0:
        func_801E5D98(0, a0[0x4A]);
        break;
    case 2:
        func_801E5DD0(0, a0[0x4A]);
        break;
    }
}

/**
 * @brief Search a 152-byte entry for a matching id, return its value.
 *
 * Computes the entry address as g_gameState.chars[a0].magic, then searches
 * up to 32 byte-pairs for a match with a1. Returns the value byte
 * following the matched id, or 0 if not found.
 *
 * @param a0 Entry index (multiplied by 152 for offset)
 * @param a1 Target id to find
 * @return Value byte after matched id, or 0 if not found
 */
s32 func_801E5F48(s32 a0, s32 a1) {
    u8 *slot = &g_gameState.chars[a0].magic[0].magicId;
    s32 i;

    for (i = 0; i < 32; i++, slot++) {
        s32 id = *slot++;
        
        if (a1 == id) {
            s32 quantity = *slot; 
            if (quantity != 0) {
                return quantity;
            }
        }
    }
    
    return 0;
}

/**
 * @brief Search byte-pair table for matching id, return its value.
 *
 * Iterates through up to 0xC6 byte-pairs. Each pair is (id, value).
 * If a pair's id matches a0, returns the value byte. Returns 0 if
 * no match is found.
 *
 * @param a0 Target id to find
 * @param a1 Pointer to byte-pair table
 * @return Value byte after matched id, or 0 if not found
 */
s32 func_801E5FA8(s32 a0, u8 *a1) {
    s32 i = 0;
top:
    {
        s32 id = a1[0];
        a1++;
        if (a0 != id) goto skip;
        {
            s32 val = a1[0];
            if (val != 0) {
                return val;
            }
        }
    }
skip:
    i++;
    a1++;
    if (i < 0xC6) goto top;
    return 0;
}

/**
 * @brief Build a filtered list of valid extension entries.
 *
 * Iterates through entries 0 to 0x6D, calling GetCardCount for each.
 * If the result is positive, stores the 1-based entry index and the
 * result value as consecutive bytes into D_801E8C20. Returns the count
 * of valid entries found.
 *
 * @return Number of valid entries found.
 */
s32 func_801E5FE8(void) {
    u8 *ptr = D_801E8C20;
    s32 count = 0;
    s32 i = count;

    do {
        s32 result = GetCardCount(i);
        if (result > 0) {
            *ptr = i + 1;
            ptr++;
            *ptr = result;
            ptr++;
            count++;
        }
        i++;
    } while (i < 0x6E);

    return count;
}

/**
 * @brief Compute page count for extension list and store to context.
 *
 * Calls func_801E5828 to set up the extension data, then func_801E5FE8
 * to get the total item count. Computes ceiling division by 11 for page
 * count and stores to offset 0x52. Clamps minimum to 1.
 *
 * @param a0 Extension menu context pointer.
 */
void func_801E6060(ExtMenuCtx *a0) {
    s32 val;
    s32 pages;
    func_801E5828(a0);
    val = func_801E5FE8();
    pages = (val + 10) / 11;
    a0->unk52 = pages;
    if ((u8)pages == 0) {
        a0->unk52 = 1;
    }
}

static s32 func_801E60C4(s32 card) {
    return GetCardCount(card);
}

/** @brief Call addItemToInventory then func_800370AC with same argument. */
void func_801E60E4(s32 a0, s32 a1) {
    addItemToInventory(a0, a1);
    func_800370AC(a0);
}

static void func_801E6114(ItemSlot *arg0, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < ITEM_SLOT_COUNT; i++, arg0++) {
        s32 count = arg0->count;

        if (arg1 == arg0->id) {
            count -= arg2;
            if (count < 0) {
                count = 0;
            }
            if (count == 0) {
                arg0->id = 0;
            }
            arg0->count = count;
            break;
        }
    }
}

/**
 * @brief Advance through extension entries up to a1 times.
 *
 * Calls decrementItem with a0 in a loop up to a1 iterations.
 * Stops early if decrementItem returns a negative value.
 *
 * @param a0 Extension data pointer
 * @param a1 Maximum number of entries to advance
 */
void func_801E6168(s32 a0, s32 a1) {
    while (a1 > 0) {
        if (decrementItem(a0) < 0) {
            break;
        }
        a1--;
    }
}

static s32 func_801E61B4(ExtMenuCtx *arg0) {
    func_801E59A0_arg1 *entry = &arg0->unk24[arg0->unk4D];
    s32 outputCount = entry->unk02;
    s32 inputId = entry->unk05;
    s32 outputId = entry->unk07;
    s32 inputCount = entry->unk06;
    s32 character = arg0->charIdx;
    s32 input;
    s32 output;
    s32 count;

    switch (arg0->unk45) {
    case 0:
        input = func_801E5FA8(inputId, arg0->unk30);
        output = func_801E5F48(character, outputId);
        break;
    // Keep cases 1 and 3 separate to match the original jump table.
    case 1:
        input = func_801E5FA8(inputId, arg0->unk30);
        output = func_801E5FA8(outputId, arg0->unk30);
        break;
    case 2:
        input = func_801E5F48(character, inputId);
        output = func_801E5F48(character, outputId);
        break;
    case 3:
        input = func_801E5FA8(inputId, arg0->unk30);
        output = func_801E5FA8(outputId, arg0->unk30);
        break;
    case 4:
        input = func_801E60C4(inputId);
        output = func_801E5FA8(outputId, arg0->unk34);
        break;
    }
    arg0->unk4E = input;
    arg0->unk50 = output;
    if (output == 100) {
        return 0;
    }
    output = 100 - output;
    if (outputCount == 0) {
        outputCount = 1;
    }
    input /= inputCount;
    output = (output + outputCount - 1) / outputCount;
    count = input;
    if (count >= output) {
        count = output;
    }
    return count;
}

static s32 func_801E6338(s32 arg0, s32 arg1) {
    CharacterData *characters = g_gameState.chars;
    s32 full = 0;
    s32 i;
    s32 j;

    for (i = 0; i < CHARACTER_COUNT; i++) {
        u32 bit = 1;

        if (arg1 & (bit << i)) {
            u32 slots = 0;

            D_801E8C10[i] = 0;
            for (j = 0; j < MAGIC_SLOT_COUNT; j++) {
                s32 id = characters[i].magic[j].magicId;
                s32 count = characters[i].magic[j].quantity;

                if (id != MAGIC_NONE && count != 0) {
                    slots |= bit << j;
                }
                if (arg0 == id && count != 0) {
                    slots = 0;
                    D_801E8C10[i] = characters[i].magic[j].quantity;
                }
            }
            if (slots == 0xFFFFFFFF) {
                D_801E8C10[i] = 0xFF;
                full |= bit << i;
            }
        }
    }
    return full != arg1;
}

static s32 func_801E63F4(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2) {
    if (arg0 == 0) {
        return 2;
    }
    if (func_801E5FA8(arg1[ABS(arg0) - 1].unk07, arg2) < 100) {
        return arg0 > 0 ? 0 : 2;
    }
    return 1;
}

static s32 func_801E6458(ExtMenuCtx *arg0, s32 arg1, s32 arg2) {
    s32 index = ABS(arg1) - 1;

    arg0->magicId = arg0->unk24[index].unk07;
    if (func_801E6338(arg0->magicId, arg2) == 0) {
        return 3;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E64B4);

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E6748);

/**
 * @brief Return direction indicator based on sign of input.
 *
 * @param a0 Input value
 * @return 0 if a0 == 0, 7 if a0 > 0, 1 if a0 < 0
 */
s32 func_801E76A8(s32 a0) {
    s32 v0;
    if (a0 != 0) goto L1;
    v0 = 0;
L1:
    if (a0 <= 0) goto L2;
    v0 = 7;
L2:
    if (a0 >= 0) goto L3;
    v0 = 1;
L3:
    return v0;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E76D4);

#ifdef NON_MATCHING
void *func_801E7858(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    ExtMenuCtx *ctx = (ExtMenuCtx *)cfg->dataPtr; // dataPtr is s32 and stores a pointer here.
    u8 *entry = &ctx->unk30[(arg2 * 11 + arg3) * 2];
    s32 id = entry[0];
    s32 quantity = entry[1];
    s32 dir;
    s32 x;
    s32 y;

    if (id == 0 || quantity == 0) {
        return arg1;
    }
    dir = func_801E76A8(func_801E5B88(ctx->unk45, ctx->unk24, ctx->unk46, id, quantity, ctx->unk47));
    x = cfg->windowBackgroundRect.x + arg4 + 13;
    y = cfg->windowBackgroundRect.y + arg3 * 13 + 9;
    arg1 = drawIcon(arg0, arg1, 0xD7, x, y, g_menuTint[MENU_TINT_NORMAL]);
    arg1 = func_801F0FEC(arg0, arg1, x + 13, y, func_80023A54(id - 1), dir);
    return drawNumberMenuTint(arg0, arg1, (y << 16) | ((x + 145) & 0xFFFF), quantity, dir);
}
#else
INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E7858);
#endif

void *func_801E79C8(ExtMenuCtx *ctx, void *ot, void *prim, s32 x, s32 y) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 rowOffset;

    if (ctx->unk45 != 4) {
        cfg->iconType = ICON_ITEM;
        rowOffset = 28;
    } else {
        cfg->iconType = ICON_CARDS;
        rowOffset = 40;
    }
    cfg->windowBackgroundRect.w = 166;
    cfg->windowBackgroundRect.h = 160;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = x;
    cfg->windowBackgroundRect.y = y;
    cfg->columnCount = 11;
    cfg->pageStart = ctx->unk42;
    cfg->pageEnd = ctx->unk43;
    cfg->scrollOffset = ctx->unk3A;
    cfg->dataPtr = (s32)ctx; // dataPtr is s32 and stores a pointer here.
    if (ctx->unk52 >= 2) {
        prim = func_801F5F60(ot, func_801F5EFC(ot, prim, x + rowOffset, y, g_menuTint[MENU_TINT_NORMAL], ctx->unk42), g_menuTint[MENU_TINT_NORMAL], 3);
    }
    if (ctx->unk45 == 4) {
        prim = func_801EFBB4(ot, prim, func_801E7858);
    } else {
        prim = func_801EFBB4(ot, prim, func_801E76D4);
    }
    return prim;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E7B00);

void *func_801E7C9C(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg;
    u8 *name;
    s32 x;
    s32 y;

    y = arg3 + 6;
    name = getAbilityName(arg4);
    x = (244 - getFirstLineWidth(name)) / 2;
    x += arg2;
    arg1 = func_801F0FEC(arg0, arg1, x, y, name, DIALOG_COLOR_WHITE);
    cfg = &g_menuDisplayCfg;
    cfg->iconType = ICON_INFO;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.w = 244;
    cfg->windowBackgroundRect.h = 22;
    arg1 = DrawMenuWindow(arg0, arg1, ONE, g_menuTint[MENU_TINT_NORMAL]);
    return arg1;
}

// The OT and the packet cursor arrive as s32 because every MenuRowCallback shares that type, so they are pointers stored in integers.
void *func_801E7D88(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    // dataPtr holds a different kind of value for each panel. For this one it is the address of a table of encoded strings.
    u8 **table = (u8 **)cfg->dataPtr;
    u8 buf[DIALOG_MSG_BUF_SIZE];
    u8 *entry = table[arg2];
    void *result = arg1;
    s32 x, y;

    if (entry != NULL) {
        // The offset goes through its own variable because adding it inline puts the additions in a different order than the original.
        s32 deltaX = arg4 + 10;

        x = cfg->windowBackgroundRect.x + deltaX;
        y = cfg->windowBackgroundRect.y + 9;
        decodeMessage(entry, buf, -1);
        result = func_801F0FEC(arg0, result, x, y, buf, DIALOG_COLOR_WHITE);
    }
    return result;
}

/**
 * @brief Configure display parameters and invoke callback for extension rendering.
 *
 * Sets up g_menuDisplayCfg display configuration with the given position and size,
 * stores the pointer at a0+0x28 as the data source, reads scroll offset from
 * a0+0x3A, then calls func_801EFBB4 with func_801E7D88 as the render callback.
 *
 * @param a0 Pointer to source data structure
 * @param a1 First callback parameter (passed as a0 to func_801EFBB4)
 * @param a2 Second callback parameter (passed as a1 to func_801EFBB4)
 * @param a3 X position for the display configuration
 * @param arg5 Y position for the display configuration
 */
void *func_801E7E38(ExtMenuCtx *a0, void *a1, void *a2, s32 a3, s32 arg5) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    cfg->iconType = ICON_HELP;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = a3;
    cfg->windowBackgroundRect.w = 324;
    cfg->windowBackgroundRect.h = 26;
    cfg->columnCount = 1;
    cfg->pageStart = 0;
    cfg->pageEnd = 1;
    cfg->windowBackgroundRect.y = arg5;
    cfg->scrollOffset = a0->unk3A;
    cfg->dataPtr = (s32)&a0->unk28; // dataPtr is s32 and stores a pointer here.
    return func_801EFBB4(a1, a2, func_801E7D88);
}

/**
 * @brief Render a character/magic equipment row + selection highlight.
 *
 * If @p ctx->state is < 0xFF, draws the character name, the equipped
 * magic name, and a colored count indicator pulled from D_801E8C10
 * (treated as 0 when 0xFF). Always finishes by configuring the panel
 * box (size 0xA8 × 0x28 at @p x,@p y) and dispatching the draw via
 * DrawMenuWindow with g_menuTint[MENU_TINT_NORMAL].
 *
 * @param ctx        Extension menu context (charIdx/magicId at +0x48/0x4B).
 * @param renderCtx  Render context handle.
 * @param cursorY    Current OT cursor position.
 * @param x          Panel X position.
 * @param y          Panel Y position (5th arg, on stack).
 * @return           Final OT cursor position from DrawMenuWindow.
 */
void *func_801E7EB4(ExtMenuCtx *ctx, void *renderCtx, void *cursorY, s32 x, s32 y) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    if (ctx->state < 0xFF) {
        CharacterData *charEntry;
        s32 byteVal;
        s32 textY;
        s32 textX;
        s32 textAttr;

        textAttr = func_801F3FB4(func_801F57A4(ctx->charIdx) & 0xFFFF);
        textX = x + 8;
        textY = y + 8;
        charEntry = &g_gameState.chars[ctx->charIdx];
        cursorY = func_801F0FEC(renderCtx, cursorY, textX, textY,
                                getCharName(charEntry->characterId), textAttr);

        textAttr = 7;
        textX = x + 0x22;
        textY = y + 0x18;
        cursorY = func_801F0FEC(renderCtx, cursorY, textX, textY,
                                getMagicNamePtr(ctx->magicId), textAttr);

        byteVal = D_801E8C10[ctx->charIdx];
        textX = x + 0x88;
        if (byteVal == 0xFF) {
            byteVal = 0;
        }
        cursorY = drawNumberMenuTint(renderCtx, cursorY,
                                         ((textY << 15) << 1) | (textX & 0xFFFF),
                                         byteVal, textAttr);
    }

    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = x;
    cfg->windowBackgroundRect.y = y;
    cfg->windowBackgroundRect.w = 168;
    cfg->windowBackgroundRect.h = 40;
    return DrawMenuWindow(renderCtx, cursorY, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E8058);

void *func_801E81C8(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 rowX = arg2 + 8;
    s32 y = arg3 + 10;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (arg5 & (1 << i)) {
            arg1 = func_801E8058(arg0, arg1, rowX, y, i);
            y += 13;
        }
    }

    cfg->iconType = ICON_NAME;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.w = 168;
    cfg->windowBackgroundRect.h = 120;
    return DrawMenuWindow(arg0, arg1, arg4, g_menuTint[MENU_TINT_NORMAL]);
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E82B4);

static void *func_801E8598(ExtMenuCtx *arg0, void *arg1, void *arg2) {
    MenuDisplayConfig *cfg;
    void *packet;
    s32 slide;
    s32 x;
    s32 y; // set early, and not passed as plain numbers, because the compiled code only matches the original that way

    if (arg0->unk38 != 0) {
        packet = getDisplayListHead();
        slide = g_menuEasingTable[arg0->unk3E / 64];
        cfg = &g_menuDisplayCfg;
        func_801F1AFC();
        setMenuBrightness(arg0->unk38);
        y = 29;
        packet = func_801E7C9C(arg1, packet, 24, 6, arg0->unk44);
        packet = func_801E7E38(arg0, arg1, packet, 30, y);
        y = 60;
        if (arg0->unk51 != 0) {
            arg2 = func_801E82B4(arg0, arg1, arg2, 88, y);
        }
        switch (arg0->unk45) {
        case 0:
            y = 176;
            arg2 = func_801E81C8(arg1, arg2, 192, 56, ONE, func_80036EC0());
            arg2 = func_801E7EB4(arg0, arg1, arg2, 192, y);
            y = 56;
            func_801F0FD0(26, 192);
            arg2 = func_801E79C8(arg0, arg1, arg2, 26, y);
            func_801F0FD0(0, 0);
            break;
        case 2:
            if (slide < ONE) {
                x = slide * 200 / ONE + 200;
                cfg->pageStart = arg0->unk42;
                cfg->pageEnd = arg0->unk43;
                cfg->scrollOffset = arg0->unk3A;
                cfg->dataPtr = (s32)arg0; // dataPtr is s32 and stores a pointer here.
                arg2 = func_801F739C(arg1, arg2, x, 60, arg0->charIdx, func_801E7B00);
            }
            arg2 = func_801F6C9C(arg1, arg2, 30, 56, ONE, func_80036EC0());
            break;
        case 1:
        case 3:
        case 4:
            y = 56;
            arg2 = func_801E79C8(arg0, arg1, arg2, 26, y);
            break;
        }
        func_801F1B10();
        storeGpuPacket(packet);
    }
    return arg2;
}

void func_801E8840(SoundMenuState *arg0) {
    ExtMenuCtx *ctx = func_801F179C(func_801E6748, func_801E8598);
    AbilityEntry *entry;
    func_801E59A0_arg1 *base; // only needed for the compiled code to match the original
    u8 index;

    func_801F0948(0);
    if (ctx != NULL) {
        func_801F1CAC();
        ctx->unk20 = arg0;
        ctx->unk44 = arg0->field_3D;
        ctx->unk51 = 0;
        ctx->unk38 = 0;
        ctx->unk28 = NULL;
        entry = func_801E2920(ctx->unk44);
        ctx->unk45 = entry->typeField;
        ctx->unk46 = entry->extraField - entry->bonusField + 1;
        index = entry->bonusField;
        ctx->unk47 = func_801E5880(ctx->unk44);
        ctx->unk30 = &g_gameState.mainData.itemSlots[0].id;
        ctx->unk34 = &g_gameState.mainData.itemSlots[0].id;
        // loadSubOverlay takes the destination address as an integer, as its other callers pass literal addresses.
        switch (ctx->unk45) {
        case 0:
            ctx->unk52 = 0x12;
            loadSubOverlay(0xBC, (s32)D_801E8E00);
            loadSubOverlay(0xC4, (s32)D_801E9600);
            break;
        case 1:
            ctx->unk52 = 0x12;
            loadSubOverlay(0xBD, (s32)D_801E8E00);
            loadSubOverlay(0xC5, (s32)D_801E9600);
            break;
        case 3:
            ctx->unk52 = 0x12;
            loadSubOverlay(0xBF, (s32)D_801E8E00);
            loadSubOverlay(0xC7, (s32)D_801E9600);
            break;
        case 2:
            ctx->unk52 = 0x12;
            loadSubOverlay(0xBE, (s32)D_801E8E00);
            loadSubOverlay(0xC6, (s32)D_801E9600);
            break;
        case 4:
            func_801E6060(ctx);
            loadSubOverlay(0xC0, (s32)D_801E8E00);
            loadSubOverlay(0xC8, (s32)D_801E9600);
            ctx->unk30 = D_801E8C20;
            break;
        }
        base = D_801E8E00;
        ctx->unk24 = &base[index];
        ctx->unk3E = 0x1000;
        func_801E6748(ctx);
    }
    func_801F7B60();
}

// The switch table ends the file's rodata; this word pads it to the original size.
static const u32 D_801E8C0C = 0;
