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
#include "render.h"
#include "snd_sfx.h"
#include "overlay.h"
#include "menuext.h"
#include "gamestate.h"
#include "item.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "ui/dialog.h"
#include "ui/font.h"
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
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u8 pad04[0xC];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[0xE];
    /** 0x20 */ SoundMenuState *unk20;
    /** 0x24 */ func_801E59A0_arg1 *unk24;
    /** 0x28 */ u8 *unk28;
    /** 0x2C */ u8 *unk2C;
    /** 0x30 */ ItemSlot *unk30;
    /** 0x34 */ ItemSlot *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ u8 unk42;
    /** 0x43 */ u8 unk43;
    /** 0x44 */ u8 unk44;
    /** 0x45 */ u8 unk45;
    /** 0x46 */ u8 unk46;
    /** 0x47 */ u8 unk47;
    /** 0x48 */ u8 charIdx; // Character index into g_gameState.chars.
    /** 0x49 */ u8 unk49;
    /** 0x4A */ u8 unk4A;
    /** 0x4B */ u8 magicId; // Magic id (input to getMagicNamePtr).
    /** 0x4C */ u8 unk4C;
    /** 0x4D */ u8 unk4D;
    /** 0x4E */ s8 unk4E;
    /** 0x4F */ s8 unk4F;
    /** 0x50 */ s8 unk50;
    /** 0x51 */ u8 unk51;
    /** 0x52 */ u8 unk52;
    /** 0x53 */ u8 state; // Render state (0xFF = inactive).
} ExtMenuCtx;
#include "numstr.h"

extern u8 D_801E8C10[];
extern ItemSlot D_801E8C20[];
extern u8 D_801E8D00[];
extern u8 D_801E8D80[];
extern func_801E59A0_arg1 D_801E8E00[];
extern u8 D_801E9600[];
void *func_801E7D88(void *, void *, s32, s32, s32);

static s32 func_801E5880(s32 arg0);
static u8 *func_801E595C(u8 *arg0);
static u8 *func_801E59A0(s32 arg0, func_801E59A0_arg1 *arg1);
static u8 *func_801E5A1C(s32 arg0, func_801E59A0_arg1 *arg1);
static u8 *func_801E5A88(void);
static void func_801E5A94(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2);
static u8 *func_801E5AF8(s32 arg0, func_801E59A0_arg1 *arg1);
static s32 func_801E5B88(s32 arg0, func_801E59A0_arg1 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
static u8 *func_801E5C08(ExtMenuCtx *arg0, s32 arg1, s32 arg2, s32 arg3);
static void func_801E5CF8(s32 arg0, s32 arg1);
static void func_801E5E20(ExtMenuCtx *arg0);
static void func_801E5E88(ExtMenuCtx *arg0);
static s32 func_801E60C4(s32 card);
static void func_801E6114(ItemSlot *arg0, s32 arg1, s32 arg2);
static s32 func_801E61B4(ExtMenuCtx *arg0);
static s32 func_801E6338(s32 arg0, s32 arg1);
static s32 func_801E63F4(s32 arg0, func_801E59A0_arg1 *arg1, ItemSlot *arg2);
static s32 func_801E6458(ExtMenuCtx *arg0, s32 arg1, s32 arg2);
static s32 func_801E64B4(ExtMenuCtx *arg0);
static void func_801E6748(ExtMenuCtx *arg0);
static void *func_801E76D4(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
static void *func_801E7858(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
static void *func_801E7B00(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
static void *func_801E8058(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
static void *func_801E82B4(ExtMenuCtx *arg0, u32 *arg1, void *arg2, s32 arg3, s32 arg4);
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
    ptr = &D_801E8C20[0].id;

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

static u8 *func_801E5C08(ExtMenuCtx *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *slots;
    func_801E59A0_arg1 *entries;
    s32 id;
    s32 count;
    s32 result;

    switch (arg1) {
    case 0:
    case 1:
    case 3:
    case 4:
        slots = &arg0->unk30->id;
        break;
    case 2:
        slots = &g_gameState.chars[arg2].magic[0].magicId;
        break;
    }
    // Items and magic are both stored as pairs of bytes: an id, then a count.
    arg3 *= 2;
    id = slots[arg3];
    count = slots[arg3 + 1];
    if (id == 0 || (result = func_801E5B88(arg1, arg0->unk24, arg0->unk46, id, count, arg0->unk47)) == 0) {
        return NULL;
    }
    result = abs(result);
    entries = arg0->unk24;
    return func_801E5AF8(arg1, &entries[result - 1]);
}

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
void func_801E5EF0(ExtMenuCtx *a0) {
    switch (a0->unk45) {
    case 0:
        func_801E5D98(0, a0->unk4A);
        break;
    case 2:
        func_801E5DD0(0, a0->unk4A);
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
s32 func_801E5FA8(s32 a0, ItemSlot *a1) {
    u8 *slot = &a1->id;
    s32 i = 0;
top:
    {
        s32 id = slot[0];
        slot++;
        if (a0 != id) goto skip;
        {
            s32 val = slot[0];
            if (val != 0) {
                return val;
            }
        }
    }
skip:
    i++;
    slot++;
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
    u8 *ptr = &D_801E8C20[0].id;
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

static s32 func_801E63F4(s32 arg0, func_801E59A0_arg1 *arg1, ItemSlot *arg2) {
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

static s32 func_801E64B4(ExtMenuCtx *arg0) {
    func_801E59A0_arg1 *entry = &arg0->unk24[arg0->unk4D];
    s32 inputCount = arg0->unk4F * entry->unk06;
    s32 outputCount = arg0->unk4F * entry->unk02;
    s32 inputId = entry->unk05;
    s32 outputId = entry->unk07;
    s32 row;
    s32 page;
    s32 result;

    switch (arg0->unk45) {
    case 0:
        func_801F75A4(arg0->charIdx, outputId, outputCount);
        func_801E6114(arg0->unk30, inputId, inputCount);
        func_801E6338(outputId, func_80036EC0());
        inputCount = func_801E5FA8(inputId, arg0->unk30);
        func_801F5400(arg0->charIdx);
        func_801F1B4C(arg0->charIdx);
        break;
    // Keep cases 1 and 3 separate to match the original jump table.
    case 1:
        func_801E60E4(outputId, outputCount);
        func_801E6114(arg0->unk30, inputId, inputCount);
        inputCount = func_801E5FA8(inputId, arg0->unk30);
        break;
    case 2:
        func_801F75A4(arg0->charIdx, outputId, outputCount);
        func_801F76A8(arg0->charIdx, inputId, inputCount);
        inputCount = func_801E5F48(arg0->charIdx, inputId);
        func_801E6338(outputId, func_80036EC0());
        func_801F5400(arg0->charIdx);
        func_801F1B4C(arg0->charIdx);
        break;
    case 3:
        func_801E60E4(outputId, outputCount);
        func_801E6114(arg0->unk30, inputId, inputCount);
        inputCount = func_801E5FA8(inputId, arg0->unk30);
        break;
    case 4:
        func_801E6168(inputId, inputCount);
        func_801E60E4(outputId, outputCount);
        func_801E6060(arg0);
        // The match needs both results cut to a byte here.
        page = (u8)(arg0->unk49 / 11);
        row = (u8)(arg0->unk49 % 11);
        if (page >= arg0->unk52) {
            page = arg0->unk52 - 1;
        }
        arg0->unk49 = page * 11 + row;
        arg0->unk42 = page;
        arg0->unk28 = func_801E5C08(arg0, arg0->unk45, arg0->charIdx, arg0->unk49);
        inputCount = func_801E60C4(inputId);
        break;
    }
    result = func_801E5B88(arg0->unk45, arg0->unk24, arg0->unk46, inputId, inputCount, arg0->unk47);
    if (result > 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

static void func_801E6748(ExtMenuCtx *arg0) {
    u16 *statePtr; // the match needs this pointer; writing arg0->unk10 directly changes the code
    u16 inputRepeat;
    u16 inputNew;
    u16 state;
    s32 message;

    statePtr = &arg0->unk10;
    inputRepeat = g_menuDisplayCfg.inputRepeat;
    inputNew = g_menuDisplayCfg.inputNew;
    state = arg0->unk10;

// The match needs a label here: with while (1) and continue, the compiler moves the input tests out of the loop.
restart:
    switch (state) {
    case 0:
        arg0->unk3E = ONE;
        arg0->state = 0xFF;
        arg0->unk38 = 0;
        arg0->unk3C = 0;
        arg0->magicId = 0;
        *statePtr = 1;
        break;
    case 1:
        *statePtr = 2;
        break;
    case 2:
        if (pollCdReadStatus() == 0) {
            *statePtr = 3;
        }
        break;
    case 3:
        arg0->unk38 += 256;
        if (arg0->unk38 >= ONE) {
            arg0->unk38 = ONE;
            *statePtr = 4;
        }
        func_801E5E88(arg0);
        break;
    case 4:
        *statePtr = 5;
        // fallthrough
    case 5:
        *statePtr = 6;
        func_801E5E88(arg0);
        break;
    case 6: {
        s32 nextState;

        func_801E5800();
        switch (arg0->unk45) {
        case 2:
            nextState = 8;
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            nextState = 10;
            break;
        }
        *statePtr = nextState;
        func_801E5E88(arg0);
        break;
    }
    case 7:
        sendSpuCommand(3);
        state = 43;
        goto restart;
    case 8:
        arg0->unk49 = 0;
        *statePtr = 9;
        // fallthrough
    case 9:
        arg0->unk49 = func_801F6768(inputRepeat, popcount(func_80036EC0()), arg0->unk49);
        func_801E5D60(1, arg0->unk49);
        if (inputNew & PADRdown) {
            *statePtr = 20;
            break;
        }
        if (inputNew & PADRup) {
            *statePtr = 7;
        }
        break;
    case 10:
        *statePtr = 11;
        // fallthrough
    case 11:
        *statePtr = 12;
        // fallthrough
    case 12:
        *statePtr = 13;
        // fallthrough
    case 13: {
        s32 row;
        s32 page;

        func_801E5CF8(1, arg0->unk49);
        if (arg0->unk52 >= 2) {
            if (inputRepeat & PADLleft) {
                state = 14;
                goto restart;
            }
            if (inputRepeat & PADLright) {
                state = 16;
                goto restart;
            }
        }
        row = arg0->unk49 % 11;
        page = arg0->unk49 / 11;
        arg0->unk49 = page * 11 + func_801F6768(inputRepeat, 11, row);
        arg0->unk28 = func_801E5C08(arg0, arg0->unk45, arg0->charIdx, arg0->unk49);
        if (inputNew & PADRdown) {
            u8 *entry = &arg0->unk30[arg0->unk49].id;
            s32 id = *entry++; // the match needs the pointer to step; entry[0] and entry[1] change the code
            s32 quantity = *entry;
            s32 result = func_801E5B88(arg0->unk45, arg0->unk24, arg0->unk46, id, quantity, arg0->unk47);
            s32 check;
            u8 *text;

            switch (arg0->unk45) {
            case 0:
                if (result > 0) {
                    check = func_801E6458(arg0, result, func_80036EC0());
                } else {
                    check = 2;
                }
                break;
            case 1:
            case 3:
            case 4:
                check = func_801E63F4(result, arg0->unk24, g_gameState.mainData.itemSlots);
                break;
            }
            switch (check) {
            case 0:
                arg0->unk4D = ABS(result) - 1;
                *statePtr = 20;
                goto end;
            case 1:
                text = func_801E5854(10);
                break;
            case 3:
                text = func_801E5854(4);
                break;
            case 2:
                sendSpuCommand(5);
                goto end;
            }
            func_801F23D0(0, 104, text);
            setDialogMessage(0, text);
            *statePtr = 21;
            break;
        }
        if (inputNew & PADRup) {
            *statePtr = 7;
        }
        break;
    }
    case 14: {
        s32 row;
        s32 page;

        sendSpuCommand(1);
        arg0->unk43 = arg0->unk42;
        arg0->unk2C = func_801E595C(arg0->unk28);
        row = arg0->unk49 % 11;
        page = arg0->unk49 / 11;
        page--;
        if (page < 0) {
            page = arg0->unk52 - 1;
        }
        arg0->unk42 = page;
        arg0->unk49 = page * 11 + row;
        arg0->unk28 = func_801E5C08(arg0, arg0->unk45, arg0->charIdx, arg0->unk49);
        arg0->unk3A = -3687;
        func_801E5CF8(1, arg0->unk49);
        *statePtr = 15;
        break;
    }
    case 15:
        func_801E5CF8(1, arg0->unk49);
        arg0->unk3A += 409;
        if (arg0->unk3A >= 0) {
            arg0->unk3A = 0;
            *statePtr = 13;
        }
        if (inputNew & PADLleft) {
            *statePtr = 14;
        }
        if (inputNew & PADLright) {
            *statePtr = 16;
        }
        break;
    case 16: {
        s32 row;
        s32 page;

        sendSpuCommand(1);
        arg0->unk43 = arg0->unk42;
        arg0->unk2C = func_801E595C(arg0->unk28);
        row = arg0->unk49 % 11;
        page = arg0->unk49 / 11;
        page++;
        if (page >= arg0->unk52) {
            page = 0;
        }
        arg0->unk42 = page;
        arg0->unk49 = page * 11 + row;
        arg0->unk28 = func_801E5C08(arg0, arg0->unk45, arg0->charIdx, arg0->unk49);
        arg0->unk3A = 3687;
        func_801E5CF8(1, arg0->unk49);
        *statePtr = 17;
        break;
    }
    case 17:
        func_801E5CF8(1, arg0->unk49);
        arg0->unk3A -= 409;
        if (arg0->unk3A <= 0) {
            arg0->unk3A = 0;
            *statePtr = 13;
        }
        if (inputNew & PADLleft) {
            *statePtr = 14;
        }
        if (inputNew & PADLright) {
            *statePtr = 16;
        }
        break;
    case 20: {
        s32 nextState;

        sendSpuCommand(2);
        arg0->unk3E = ONE;
        switch (arg0->unk45) {
        case 0:
            nextState = 26;
            break;
        case 2:
            nextState = 29;
            arg0->charIdx = findNthSetBit(func_80036EC0(), arg0->unk49);
            break;
        case 1:
        case 3:
        case 4:
            nextState = 40;
            break;
        }
        *statePtr = nextState;
        break;
    }
    case 21:
        sendSpuCommand(5);
        arg0->unk40 = 600;
        setDialogTextSpeed(0, 0);
        openDialogInstant(0);
        *statePtr = 22;
        // fallthrough
    case 22:
        arg0->unk40--;
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            arg0->unk40 = 0;
        }
        if (arg0->unk40 <= 0) {
            closeDialogInstant(0);
            state = 23;
            goto restart;
        }
        break;
    case 23:
        arg0->state = 0xFF;
        if (arg0->unk45 == 0) {
            state = 25;
            goto restart;
        }
        *statePtr = 24;
        // fallthrough
    case 24:
        func_801E5E20(arg0);
        arg0->unk3E += 256;
        if (arg0->unk3E >= ONE) {
            arg0->unk3E = ONE;
            *statePtr = 25;
        }
        break;
    case 25: {
        s32 nextState;

        func_801E5E20(arg0);
        arg0->magicId = 0;
        func_801E5800();
        switch (arg0->unk45) {
        case 2:
            arg0->unk28 = NULL;
            nextState = 9;
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            nextState = 13;
            break;
        }
        *statePtr = nextState;
        break;
    }
    case 26:
        arg0->state = 0;
        *statePtr = 27;
        // fallthrough
    case 27:
        *statePtr = 28;
        // fallthrough
    case 28:
        arg0->unk4A = func_801F6768(inputRepeat, popcount(func_80036EC0()), arg0->unk4A);
        arg0->charIdx = findNthSetBit(func_80036EC0(), arg0->unk4A);
        func_801E5E20(arg0);
        func_801E5D98(1, arg0->unk4A);
        if (inputNew & PADRdown) {
            s32 count = func_801E61B4(arg0);

            message = 10;
            if (count == 0) {
                goto showMessage;
            }
            if ((arg0->unk45 == 0 || arg0->unk45 == 2) && D_801E8C10[arg0->charIdx] == 0xFF) {
                message = 11;
                goto showMessage;
            }
            sendSpuCommand(2);
            state = 40;
            goto restart;
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 23;
        }
        break;
    case 29:
        arg0->state = 0;
        arg0->unk4A = 0;
        arg0->unk42 = 0;
        *statePtr = 30;
        // fallthrough
    case 30:
        func_801E5E20(arg0);
        arg0->unk3E -= 256;
        if (arg0->unk3E <= 0) {
            arg0->unk3E = 0;
            *statePtr = 31;
        }
        break;
    case 31:
        *statePtr = 32;
        // fallthrough
    case 32: {
        s32 row;
        s32 page;

        if (inputRepeat & PADLleft) {
            state = 33;
            goto restart;
        }
        if (inputRepeat & PADLright) {
            state = 35;
            goto restart;
        }
        row = arg0->unk4A % 4;
        page = arg0->unk4A / 4;
        arg0->unk4A = page * 4 + func_801F6768(inputRepeat, 4, row);
        arg0->unk28 = func_801E5C08(arg0, arg0->unk45, arg0->charIdx, arg0->unk4A);
        func_801E5E20(arg0);
        func_801E5DD0(1, arg0->unk4A);
        if (inputNew & PADRdown) {
            s32 id = g_gameState.chars[arg0->charIdx].magic[arg0->unk4A].magicId;
            s32 quantity = g_gameState.chars[arg0->charIdx].magic[arg0->unk4A].quantity;
            s32 result = func_801E5B88(arg0->unk45, arg0->unk24, arg0->unk46, id, quantity, arg0->unk47);
            u8 *text;

            func_801E6338(id, func_80036EC0());
            if (result > 0) {
                func_801E6338(arg0->unk24[result - 1].unk07, func_80036EC0());
                if (D_801E8C10[arg0->charIdx] != 0xFF) {
                    arg0->magicId = arg0->unk24[result - 1].unk07;
                    if (func_801E5F48(arg0->charIdx, arg0->magicId) == 100) {
                        message = 10;
                    } else {
                        arg0->unk4D = result - 1;
                        sendSpuCommand(2);
                        state = 40;
                        goto restart;
                    }
                } else {
                    message = 11;
                }
            // The match needs case 28 to jump here: writing this block out in both cases changes its branches.
            showMessage:
                text = func_801E5854(message);
                func_801F23D0(0, 104, text);
                setDialogMessage(0, text);
                *statePtr = 38;
                break;
            }
            sendSpuCommand(5);
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 23;
        }
        break;
    }
    case 33: {
        s32 row;
        s32 page;

        sendSpuCommand(1);
        arg0->unk43 = arg0->unk42;
        arg0->unk2C = func_801E595C(arg0->unk28);
        row = arg0->unk4A % 4;
        page = arg0->unk4A / 4;
        page--;
        if (page < 0) {
            page = 7;
        }
        arg0->unk42 = page;
        arg0->unk4A = page * 4 + row;
        arg0->unk28 = func_801E5C08(arg0, arg0->unk45, arg0->charIdx, arg0->unk4A);
        arg0->unk3A = -3687;
        func_801E5D60(0, arg0->unk49);
        func_801E5DD0(1, arg0->unk4A);
        *statePtr = 34;
        break;
    }
    case 34:
        func_801E5D60(0, arg0->unk49);
        func_801E5DD0(1, arg0->unk4A);
        arg0->unk3A += 409;
        if (arg0->unk3A >= 0) {
            arg0->unk3A = 0;
            *statePtr = 32;
        }
        if (inputNew & PADLleft) {
            *statePtr = 33;
        }
        if (inputNew & PADLright) {
            *statePtr = 35;
        }
        break;
    case 35: {
        s32 row;
        s32 page;

        sendSpuCommand(1);
        arg0->unk43 = arg0->unk42;
        arg0->unk2C = func_801E595C(arg0->unk28);
        row = arg0->unk4A % 4;
        page = arg0->unk4A / 4;
        page++;
        if (page >= 8) {
            page = 0;
        }
        arg0->unk42 = page;
        arg0->unk4A = page * 4 + row;
        arg0->unk28 = func_801E5C08(arg0, arg0->unk45, arg0->charIdx, arg0->unk4A);
        arg0->unk3A = 3687;
        func_801E5D60(0, arg0->unk49);
        func_801E5DD0(1, arg0->unk4A);
        *statePtr = 36;
        break;
    }
    case 36:
        func_801E5D60(0, arg0->unk49);
        func_801E5DD0(1, arg0->unk4A);
        arg0->unk3A -= 409;
        if (arg0->unk3A <= 0) {
            arg0->unk3A = 0;
            *statePtr = 32;
        }
        if (inputNew & PADLleft) {
            *statePtr = 33;
        }
        if (inputNew & PADLright) {
            *statePtr = 35;
        }
        break;
    case 38:
        sendSpuCommand(5);
        arg0->unk40 = 600;
        setDialogTextSpeed(0, 0);
        openDialogInstant(0);
        *statePtr = 39;
        // fallthrough
    case 39:
        arg0->unk40--;
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            arg0->unk40 = 0;
        }
        if (arg0->unk40 <= 0) {
            closeDialogInstant(0);
            state = 37;
            goto restart;
        }
        break;
    case 37: {
        s32 nextState;

        func_801E5E20(arg0);
        switch (arg0->unk45) {
        case 0:
            nextState = 28;
            break;
        case 2:
            nextState = 32;
            arg0->charIdx = findNthSetBit(func_80036EC0(), arg0->unk49);
            break;
        case 1:
        case 3:
        case 4:
            nextState = 23;
            break;
        }
        *statePtr = nextState;
        break;
    }
    case 40:
        func_801E5E20(arg0);
        func_801E5EF0(arg0);
        arg0->unk4C = func_801E61B4(arg0);
        arg0->unk4F = 1;
        arg0->unk51 = 1;
        *statePtr = 41;
        break;
    case 41: {
        s32 moved;

        func_801E5E20(arg0);
        func_801E5EF0(arg0);
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            arg0->unk51 = 0;
            state = 37;
            goto restart;
        }
        moved = 0;
        if (inputRepeat & PADLdown) {
            if (arg0->unk4F < arg0->unk4C) {
                sendSpuCommand(1);
                arg0->unk4F += 10;
                moved = 1;
            }
            if (arg0->unk4F > arg0->unk4C) {
                arg0->unk4F = arg0->unk4C;
            }
        }
        if ((inputRepeat & PADLright) && !moved && arg0->unk4F < arg0->unk4C) {
            sendSpuCommand(1);
            arg0->unk4F++;
            moved = 1;
        }
        if ((inputRepeat & PADLleft) && !moved && arg0->unk4F > 1) {
            sendSpuCommand(1);
            arg0->unk4F--;
            moved = 1;
        }
        if ((inputRepeat & PADLup) && !moved) {
            if (arg0->unk4F > 1) {
                sendSpuCommand(1);
                arg0->unk4F -= 10;
            }
            if (arg0->unk4F <= 0) {
                arg0->unk4F = 1;
            }
        }
        if (inputNew & PADRdown) {
            arg0->unk51 = 0;
            state = 42;
            goto restart;
        }
        break;
    }
    case 42:
        playSoundEffect(29);
        if (func_801E64B4(arg0) != 0 || arg0->unk45 == 2) {
            state = 37;
            goto restart;
        }
        state = 23;
        goto restart;
    case 43:
        *statePtr = 44;
        // fallthrough
    case 44:
        arg0->unk38 -= 256;
        if (arg0->unk38 <= 0) {
            arg0->unk38 = 0;
            func_801F18FC(&arg0->unk00);
            func_801F0BB0();
            *statePtr = 4;
        }
        func_801E5E88(arg0);
        break;
    }
end:
    func_801F0948(arg0->unk38);
}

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

static void *func_801E76D4(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    ExtMenuCtx *ctx = (ExtMenuCtx *)cfg->dataPtr; // dataPtr is s32 and stores a pointer here.
    u8 *entry = &ctx->unk30[arg2 * 11 + arg3].id;
    s32 id = entry[0];
    s32 quantity = entry[1];
    s32 dir;
    s32 offsetX;
    s32 offsetY;
    s32 pos;
    s32 x;
    s32 y;

    if (id == 0 || quantity == 0) {
        return arg1;
    }
    dir = func_801E76A8(func_801E5B88(ctx->unk45, ctx->unk24, ctx->unk46, id, quantity, ctx->unk47));
    // The offsets go through their own variables because adding them inline puts the additions in a different order than the original.
    offsetX = arg4 + 13;
    x = cfg->windowBackgroundRect.x + offsetX;
    offsetY = arg3 * 13 + 9;
    y = cfg->windowBackgroundRect.y + offsetY;
    arg1 = drawIcon(arg0, arg1, func_801F6B28(id) + 223, x, y - 2, g_menuTint[MENU_TINT_NORMAL]);
    arg1 = func_801F0FEC(arg0, arg1, x + 13, y, getItemName(id), dir);
    // The packed position reuses the variable for its x half because the registers only match the original this way.
    pos = x + 145;
    pos = (y << 16) | (pos & 0xFFFF);
    return drawNumberMenuTint(arg0, arg1, pos, quantity, dir);
}

static void *func_801E7858(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    ExtMenuCtx *ctx = (ExtMenuCtx *)cfg->dataPtr; // dataPtr is s32 and stores a pointer here.
    u8 *entry = &ctx->unk30[arg2 * 11 + arg3].id;
    s32 id = entry[0];
    s32 quantity = entry[1];
    s32 dir;
    s32 offsetX;
    s32 offsetY;
    s32 pos;
    s32 x;
    s32 y;

    if (id == 0 || quantity == 0) {
        return arg1;
    }
    dir = func_801E76A8(func_801E5B88(ctx->unk45, ctx->unk24, ctx->unk46, id, quantity, ctx->unk47));
    // The offsets go through their own variables because adding them inline puts the additions in a different order than the original.
    offsetX = arg4 + 13;
    x = cfg->windowBackgroundRect.x + offsetX;
    offsetY = arg3 * 13 + 9;
    y = cfg->windowBackgroundRect.y + offsetY;
    arg1 = drawIcon(arg0, arg1, ICON_CARD, x, y, g_menuTint[MENU_TINT_NORMAL]);
    arg1 = func_801F0FEC(arg0, arg1, x + 13, y, func_80023A54(id - 1), dir);
    // The packed position reuses the variable for its x half because the registers only match the original this way.
    pos = x + 145;
    pos = (y << 16) | (pos & 0xFFFF);
    return drawNumberMenuTint(arg0, arg1, pos, quantity, dir);
}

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

static void *func_801E7B00(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    ExtMenuCtx *ctx = (ExtMenuCtx *)cfg->dataPtr; // dataPtr is s32 and stores a pointer here.
    s32 charIdx = cfg->unk1E[0];
    s32 index = arg2 * 4 + arg3;
    s32 quantity = g_gameState.chars[charIdx].magic[index].quantity;
    s32 rowX = cfg->windowBackgroundRect.x + arg4;
    s32 rowY = cfg->windowBackgroundRect.y + arg3 * 13;
    s32 dir;
    s32 x;
    s32 y;

    // The index variable is reused for the magic id because the registers only match the original this way.
    index = g_gameState.chars[charIdx].magic[index].magicId;
    if (quantity != 0 && index != 0) {
        if (func_801F1CE8(charIdx, index) != 0) {
            x = rowX + 97;
            y = rowY + 7;
            arg1 = drawIcon(arg0, arg1, ICON_JUNCTION_MARK, x, y, g_menuTint[MENU_TINT_NORMAL]);
        }
        dir = func_801E76A8(func_801E5B88(ctx->unk45, ctx->unk24, ctx->unk46, index, quantity, ctx->unk47));
        x = rowX + 12;
        y = rowY + 7;
        arg1 = func_801F0FEC(arg0, arg1, x, y, getMagicNamePtr(index), dir);
        x = rowX + 142;
        arg1 = drawNumberMenuTint(arg0, arg1, (y << 16) | (x & 0xFFFF), quantity, dir);
    }
    return arg1;
}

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

static void *func_801E8058(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 buf[16];
    CharacterData *character;
    s32 color;
    s32 x;
    s32 y;
    s32 id;
    s32 state;

    x = arg2;
    y = arg3;
    character = &g_gameState.chars[arg4];
    state = D_801E8C10[arg4];
    id = character->characterId;
    if (state == 0xFF || state == 100) {
        color = DIALOG_COLOR_GRAY;
    } else {
        color = DIALOG_COLOR_WHITE;
    }
    arg1 = func_801F0FEC(arg0, arg1, x, y, getCharName(id), color);
    x = arg2 + 104;
    arg1 = drawIconClut(arg0, arg1, ICON_HP_YELLOW, x, y + 2, g_menuTint[MENU_TINT_NORMAL], color * 64 + 2);
    intToDecStringShort(character->currentHp, buf, getMenuString(11)[1]);
    replaceLeadingZeros(buf, 4, getMenuString(11)[1], getMenuString(11)[0]);
    x = arg2 + 116;
    return func_8002C56C(arg0, arg1, x, y + 2, buf, color);
}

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

static void *func_801E82B4(ExtMenuCtx *arg0, u32 *arg1, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u8 text[256];
    s32 textX;
    s32 textY;
    s32 textWidth;
    s32 inputCount;
    s32 width;
    s32 right;
    s32 color;
    s32 outputCount;

    arg1 += 4;
    func_801E5A94(arg0->unk45, &arg0->unk24[arg0->unk4D], text);
    textWidth = getTextSize(text) & 0xFFFF;
    color = DIALOG_COLOR_WHITE;
    if (textWidth >= 190) {
        width = textWidth + 16;
        arg3 = (384 - width) / 2;
        textX = arg3 + 8;
    } else {
        width = 206;
        textX = arg3 + (width - textWidth) / 2;
    }
    arg2 = func_801F0FEC(arg1, arg2, textX, arg4 + 8, text, color);

    right = width - 8;
    outputCount = arg0->unk50 + arg0->unk4F * arg0->unk24[arg0->unk4D].unk02;
    inputCount = arg0->unk4E - arg0->unk4F * arg0->unk24[arg0->unk4D].unk06;
    outputCount = CLAMP(outputCount, 0, 100);

    textX = arg3 + 11;
    textY = arg4 + 50;
    arg2 = func_801F0FEC(arg1, arg2, textX, textY, func_801E59A0(arg0->unk45, &arg0->unk24[arg0->unk4D]), color);
    textX = arg3 + right;
    arg2 = drawNumberMenuTint(arg1, arg2, (textY << 16) | (textX & 0xFFFF), inputCount, color);

    textX = arg3 + 11;
    textY = arg4 + 64;
    arg2 = func_801F0FEC(arg1, arg2, textX, textY, func_801E5854(9), color);
    textX = arg3 + right;
    arg2 = drawNumberMenuTint(arg1, arg2, (textY << 16) | (textX & 0xFFFF), arg0->unk4F, color);

    textX = arg3 + 11;
    textY = arg4 + 78;
    arg2 = func_801F0FEC(arg1, arg2, textX, textY, func_801E5A1C(arg0->unk45, &arg0->unk24[arg0->unk4D]), color);
    textX = arg3 + right;
    arg2 = drawNumberMenuTint(arg1, arg2, (textY << 16) | (textX & 0xFFFF), outputCount, color);

    cfg->iconType = ICON_NONE;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = width;
    cfg->windowBackgroundRect.h = 96;
    arg2 = DrawMenuWindow(arg1, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
    return arg2;
}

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
        ctx->unk30 = g_gameState.mainData.itemSlots;
        ctx->unk34 = g_gameState.mainData.itemSlots;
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
