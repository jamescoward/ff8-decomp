#include "common.h"
#include "gamestate.h"
#include "item.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "menucrd.h"
#include "numstr.h"
#include "overlay.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "ui/icon.h"
#include "ui/sprite.h"
#include "ui/text.h"
#include "btl_anim.h"
#include "btl_anim_packet.h"
#include "battle_results/number.h"
#include "battle_results/update.h"
#include "snd_sfx.h"

/**
 * @brief Card menu task state, allocated by func_801F179C.
 *
 * The first 0x10 bytes belong to the menumain allocator (task links and the
 * tick/draw callbacks).
 */
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 pad04[0xC];
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 pad12[0xE];
    /* 0x20 */ u8 *rowText[2];      /**< Row text the list panels draw (MenuDisplayConfig.dataPtr). */
    /* 0x28 */ s16 scroll;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ s16 card;            /**< Card under the cursor. */
    /* 0x30 */ s16 intensity;       /**< Menu color intensity. */
    /* 0x32 */ u16 unk32[5];
    /* 0x3C */ u8 pad3C[2];
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ u8 unk42;
} CardMenuState;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
} D_801E6D08Entry;

#define CARD_BACKSIDE_INDEX 11
#define D_801E6D08_END 0xFFF
#define CARDS_PER_PAGE 11
#define CARD_PAGE_IMAGE_BASE 0x30 // D_801E7D64 and D_801E7D66 hold the card page plus this
#define CARD_PAGE_COUNT 10
#define CARD_LAST_PAGE (CARD_PAGE_COUNT - 1)
#define CARD_MENU_FADE_STEP 256
#define CARD_MENU_FADE_MAX 4096
#define CARD_PAGE_SCROLL_STEP 409
#define CARD_PAGE_SCROLL_START 3687
#define FUNC_801E60E8_Y_STEP 13
#define FUNC_801E60E8_Y_OFFSET 8
#define FUNC_801E60E8_ICON_X_OFFSET 7
#define FUNC_801E60E8_TEXT_X_OFFSET 21
#define FUNC_801E60E8_NUMBER_X_OFFSET 154

extern DVECTOR g_cardRankOffsets[];
extern s16 D_801E7D64;
extern s16 D_801E7D66;
extern SpriteTable g_currentPageCardTable;
extern D_801E6D08Entry D_801E6D08[];

extern s16 getGameStateS16(void);

void func_801E582C(CardMenuState *state);
void func_801E5ABC(CardMenuState *state);
s32 func_801E5F7C(s32, s32, s32, s32, s32);
s32 func_801E60E8(s32, s32, s32, s32, s32); // static would make gcc warn, because the function's body comes from INCLUDE_ASM
void *DrawCardPicture(CardMenuState *state, void *ot, void *head, s32 x, s32 y);
s32 func_801E67E4(s32, s32, s32, s32, s32);
s32 func_801E69AC(CardMenuState *state, void *a1, void *a2);
s32 GetCardAttribute(s32 card, s32 field);
static void *DrawCardBacksideSprite(CardMenuState *, void *, void *, s32, s32);
static void *DrawCardInfoPanel(CardMenuState *, void *, void *, s32, s32);
static void *func_801E66AC(CardMenuState *, void *, void *, s32, s32);
void *func_801E6058(CardMenuState *state, void *a1, void *a2, s32 a3, s32 stackArg);
void *func_801E634C(CardMenuState *, void *, void *, s32, s32);
void *func_801E6920(CardMenuState *state, void *a1, void *a2, s32 a3, s32 stackArg);

/** @brief Look up string @p a0 in menu text category 0xD. */
u8 *func_801E5800(s32 a0) {
    return func_801F08D4(1, 0xD, a0, 0);
}

/**
 * @brief Update card display position after a transition completes.
 *
 * Checks if the card transition animation is done via pollCdReadStatus.
 * If not done, gets the new position via getGameStateS16. If the
 * target position (D_801E7D66) is valid and differs from the new
 * position, loads that card image to MENU_IMAGE_ADDR and resets both
 * position trackers to -1.
 */
void func_801E582C(CardMenuState *state) {
    int new_var;
    s16 value;
    if (pollCdReadStatus() == 0) {
        value = getGameStateS16();
        new_var = -1;
        D_801E7D64 = value;
        if (((D_801E7D66 >= 0) && (D_801E7D66 != value)) && (D_801E7D66 >= 0)) {
            loadOverlayWithTimCallback(D_801E7D66, MENU_IMAGE_ADDR);
            D_801E7D66 = new_var;
            D_801E7D64 = -1;
        }
    }
}

/**
 * Stores a0 + 0x30 as a card position offset into D_801E7D66.
 * @param a0 Card index or base position
 */
void func_801E58A4(s32 a0) {
    a0 += 0x30;
    D_801E7D66 = a0;
}

/**
 * Computes screen position for a card using divmod by 11.
 * The remainder selects the column (remainder * 13 + 0x26).
 * @param a0 Display mode parameter
 * @param a1 Card index (divided by 11 to get row/column)
 */
void func_801E58B4(s32 a0, s32 a1) {
    a1 %= 11;
    func_801F0A34(a0, 0, 0x25, a1 * 13 + 0x26);
}

/**
 * @brief Look up the menu text for card @p a0's level group.
 *
 * Picks entry 9 of menu text category 0xD for cards 0-54 (levels 1-5),
 * 10 for 55-76 (levels 6-7), 11 for 77-98 (levels 8-9) and 12 for the rest
 * (level 10).
 *
 * @param a0 Card ID.
 * @return The text, or NULL when GetCardCount returns a negative value for the card.
 */
u8 *func_801E591C(s32 a0) {
    if (GetCardCount(a0) < 0) {
        return NULL;
    }
    if (a0 < 0x37) {
        return func_801E5800(9);
    }
    if (a0 < 0x4D) {
        return func_801E5800(0xA);
    }
    if (a0 < 0x63) {
        return func_801E5800(0xB);
    }
    return func_801E5800(0xC);
}

/**
 * @brief Count the card copies owned, per level group and in all.
 *
 * Adds up GetCardCount over cards 0-54 (levels 1-5), 55-76 (levels 6-7),
 * 77-98 (levels 8-9) and 99-109 (level 10), skipping cards it reports
 * as zero or negative.
 *
 * @param state Card menu state.
 */
void func_801E5980(CardMenuState *state) {
    s32 sum = 0;
    s32 i = sum;
    s32 cardIdx = i;
    s32 count;

    state->unk32[0] = 0;
    state->unk32[1] = 0;
    state->unk32[2] = 0;
    state->unk32[3] = 0;
    state->unk32[4] = 0;

    do {
        count = GetCardCount(cardIdx);
        if (count > 0) {
            sum += count;
            state->unk32[0] += count;
        }
        i++;
        cardIdx++;
    } while (i < 55);

    i = 0;
    do {
        count = GetCardCount(cardIdx);
        if (count > 0) {
            sum += count;
            state->unk32[1] += count;
        }
        i++;
        cardIdx++;
    } while (i < 22);

    i = 0;
    do {
        count = GetCardCount(cardIdx);
        if (count > 0) {
            sum += count;
            state->unk32[2] += count;
        }
        i++;
        cardIdx++;
    } while (i < 22);

    i = 0;
    do {
        count = GetCardCount(cardIdx);
        if (count > 0) {
            sum += count;
            state->unk32[3] += count;
        }
        i++;
        cardIdx++;
    } while (i < 11);

    state->unk32[4] = sum;
}

void func_801E5ABC(CardMenuState *state) {
    u16 inputRepeat = g_menuDisplayCfg.inputRepeat;
    u16 inputNew = g_menuDisplayCfg.inputNew;
    u16 *statePtr = &state->unk10; // writing the field directly doesn't match

    switch (*statePtr) {
    case 0:
        state->intensity = 0;
        *statePtr = 2;
        break;
    case 1:
        break;
    case 2:
        if (pollCdReadStatus() == 0) {
            *statePtr = 3;
        }
        break;
    case 3:
        if (pollCdReadStatus() == 0) {
            *statePtr = 4;
        }
        break;
    case 4:
        state->unk42 = 0;
        state->intensity += CARD_MENU_FADE_STEP;
        if (state->intensity >= CARD_MENU_FADE_MAX) {
            state->intensity = CARD_MENU_FADE_MAX;
            *statePtr = 5;
        }
        func_801E58B4(1, state->card);
        break;
    case 5: {
        s32 page = state->card / CARDS_PER_PAGE;
        s32 slot = state->card % CARDS_PER_PAGE;
        s32 oldSlot = slot;

        slot = func_801F6768(inputRepeat, CARDS_PER_PAGE, slot);
        if (oldSlot != slot) {
            state->unk40 = oldSlot;
            state->unk3E = 0;
        }
        func_801E58B4(1, state->card);
        state->card = page * CARDS_PER_PAGE + slot;
        state->rowText[0] = func_801E591C(state->card);
        if (inputRepeat & PADLleft) {
            *statePtr = 6;
        }
        if (inputRepeat & PADLright) {
            *statePtr = 8;
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 10;
        }
        break;
    }
    case 6: {
        s32 page;
        s32 slot;

        sendSpuCommand(1);
        state->unk2B = state->unk2A;
        state->unk2C = state->card;
        state->rowText[1] = state->rowText[0];
        page = state->card / CARDS_PER_PAGE;
        slot = state->card % CARDS_PER_PAGE;
        func_801E58B4(1, state->card);
        page--;
        if (page < 0) {
            page = CARD_LAST_PAGE;
        }
        state->unk2A = page;
        func_801E58A4(page);
        state->card = page * CARDS_PER_PAGE + slot;
        state->scroll = -CARD_PAGE_SCROLL_START;
        state->rowText[0] = func_801E591C(state->card);
        *statePtr = 7;
        break;
    }
    case 7:
        func_801E58B4(1, state->card);
        state->scroll += CARD_PAGE_SCROLL_STEP;
        if (state->scroll >= 0) {
            state->scroll = 0;
            *statePtr = 5;
        }
        if (inputNew & PADLleft) {
            *statePtr = 6;
        }
        if (inputNew & PADLright) {
            *statePtr = 8;
        }
        break;
    case 8: {
        s32 page;
        s32 slot;

        sendSpuCommand(1);
        func_801E58B4(1, state->card);
        state->unk2B = state->unk2A;
        state->unk2C = state->card;
        state->rowText[1] = state->rowText[0];
        page = state->card / CARDS_PER_PAGE;
        slot = state->card % CARDS_PER_PAGE;
        page++;
        if (page >= CARD_PAGE_COUNT) {
            page = 0;
        }
        state->unk2A = page;
        func_801E58A4(page);
        state->card = page * CARDS_PER_PAGE + slot;
        state->rowText[0] = func_801E591C(state->card);
        state->scroll = CARD_PAGE_SCROLL_START;
        *statePtr = 9;
        break;
    }
    case 9:
        func_801E58B4(1, state->card);
        state->scroll -= CARD_PAGE_SCROLL_STEP;
        if (state->scroll <= 0) {
            state->scroll = 0;
            *statePtr = 5;
        }
        if (inputNew & PADLleft) {
            *statePtr = 6;
        }
        if (inputNew & PADLright) {
            *statePtr = 8;
        }
        break;
    case 10:
        *statePtr = 11;
        // fall through
    case 11:
        state->intensity -= CARD_MENU_FADE_STEP;
        if (state->intensity <= 0) {
            state->intensity = 0;
            loadOverlayWithTimCallback(9, MENU_IMAGE_ADDR);
            loadOverlayWithTimCallback(10, MENU_UNK_801D5000_ADDR);
            *statePtr = 12;
        } else {
            func_801E58B4(1, state->card);
        }
        break;
    case 12:
        func_801F18FC(&state->unk0);
        func_801F0BB0();
        break;
    }
    func_801F0948(state->intensity);
}

/**
 * @brief Card menu tick: run the state machine, then the card image loader.
 * @param state Card menu state.
 */
void func_801E5F4C(CardMenuState *state) {
    func_801E5ABC(state);
    func_801E582C(state);
}

// The OT and packet cursor are pointers passed as s32, the type every MenuRowCallback shares.
s32 func_801E5F7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u8 **table = (u8 **)cfg->dataPtr; // dataPtr is an s32 shared by every menu, here it holds a table of text pointers
    u8 *text = table[arg2];
    s32 result = arg1;

    if (text != NULL) {
        u8 buf[1024];
        s32 x;
        s32 y;
        s32 value;
        s32 deltaX = arg4 + 10; // a separate temporary, the code only matches with it

        x = cfg->windowBackgroundRect.x + deltaX;
        y = cfg->windowBackgroundRect.y + 7;
        value = GetCardAttribute(cfg->unk1E[arg2], 1);
        formatMessage(text, buf, 0, 0, 0, value, 0);
        result = func_801F0FEC((void *)arg0, (void *)result, x, y, buf, 7);
    }
    return result;
}

/**
 * Initializes a card dialog box with scroll parameters and
 * registers func_801E5F7C as the update callback.
 * @param state Card menu state.
 * @param a1 X position for callback
 * @param a2 Y position for callback
 * @param a3 Dialog type identifier
 * @param stackArg Scroll offset
 */
void *func_801E6058(CardMenuState *state, void *a1, void *a2, s32 a3, s32 stackArg) {
    g_menuDisplayCfg.iconType = 0x55;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = a3;
    g_menuDisplayCfg.windowBackgroundRect.w = 245;
    g_menuDisplayCfg.windowBackgroundRect.h = 22;
    g_menuDisplayCfg.columnCount = 1;
    g_menuDisplayCfg.pageStart = 0;
    g_menuDisplayCfg.pageEnd = 1;
    g_menuDisplayCfg.windowBackgroundRect.y = stackArg;
    g_menuDisplayCfg.scrollOffset = state->scroll;
    g_menuDisplayCfg.dataPtr = (s32)state->rowText;
    g_menuDisplayCfg.unk1E[0] = state->card;
    g_menuDisplayCfg.unk1E[1] = state->unk2C;
    return func_801EFBB4(a1, a2, func_801E5F7C);
}

#ifdef NON_MATCHING
// The OT and packet cursor are pointers passed as s32, the type every MenuRowCallback shares.
s32 func_801E60E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 card = arg2 * CARDS_PER_PAGE + arg3;
    s32 count = GetCardCount(card);
    s32 color;
    s32 x;
    s32 y;

    if (count < 0) {
        return arg1;
    }
    y = g_menuDisplayCfg.windowBackgroundRect.y + arg3 * FUNC_801E60E8_Y_STEP + FUNC_801E60E8_Y_OFFSET;
    x = g_menuDisplayCfg.windowBackgroundRect.x + arg4;
    arg1 = (s32)drawIcon((void *)arg0, (void *)arg1, ICON_CARD, x + FUNC_801E60E8_ICON_X_OFFSET, y, g_menuTint[MENU_TINT_NORMAL]);
    if (count != 0) {
        color = DIALOG_COLOR_WHITE;
    } else {
        color = DIALOG_COLOR_GRAY;
    }
    arg1 = func_801F0FEC((void *)arg0, (void *)arg1, x + FUNC_801E60E8_TEXT_X_OFFSET, y, func_80023A54(card), color);
    return drawNumberMenuTint(arg0, arg1, (y << 16) | ((x + FUNC_801E60E8_NUMBER_X_OFFSET) & 0xFFFF), count, color);
}
#else
INCLUDE_ASM("asm/ovl/menucrd/nonmatchings/menucrd", func_801E60E8);
#endif

/**
 * @brief Draw the card backside (sprite 11 of the card table) at a screen position.
 *
 * @param ot Ordering-table entry the packet is linked into.
 * @param head Next free position in the packet buffer.
 * @param x Screen x of the card back.
 * @param y Screen y of the card back.
 * @return Next free position in the packet buffer, after the packet written.
 */
static void *DrawCardBacksideSprite(CardMenuState *unused, void *ot, void *head, s32 x, s32 y) {
    return DrawSpriteFromTable(ot, head, &g_currentPageCardTable, CARD_BACKSIDE_INDEX, x, y, g_menuTint[MENU_TINT_NORMAL]);
}

void *DrawCardPicture(CardMenuState *state, void *ot, void *head, s32 x, s32 y) {
    // Page and slot are s16 values, but declaring the locals s16 changes the generated code.
    s32 page = (s16)(state->card / CARDS_PER_PAGE);
    s32 slot = (s16)(state->card % CARDS_PER_PAGE);

    if (page + CARD_PAGE_IMAGE_BASE == D_801E7D64 && state->unk42 == 0) {
        head = DrawSpriteFromTable(ot, head, &g_currentPageCardTable, slot, x, y, g_menuTint[MENU_TINT_NORMAL]);
    } else {
        head = DrawSpriteFromTable(ot, head, &g_currentPageCardTable, CARD_BACKSIDE_INDEX, x, y, g_menuTint[MENU_TINT_NORMAL]);
    }
    return head;
}

void *func_801E634C(CardMenuState *state, void *ot, void *head, s32 x, s32 y) {
    head = drawIcon(ot, head, ICON_NUM, x + 127, y, g_menuTint[MENU_TINT_NORMAL]);
    g_menuDisplayCfg.iconType = ICON_CARDS;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = x;
    g_menuDisplayCfg.windowBackgroundRect.w = 161;
    g_menuDisplayCfg.windowBackgroundRect.h = 159;
    g_menuDisplayCfg.windowBackgroundRect.y = y;
    g_menuDisplayCfg.columnCount = 11;
    g_menuDisplayCfg.pageStart = state->unk2A;
    g_menuDisplayCfg.pageEnd = state->unk2B;
    g_menuDisplayCfg.scrollOffset = state->scroll;
    g_menuDisplayCfg.dataPtr = (s32)state; // dataPtr is an s32 shared by every menu, some of which store a bit mask in it
    // The original reads unk2A a second time as a signed byte here, and the match needs that load.
    head = func_801F5EFC(ot, head, x + 40, y, g_menuTint[MENU_TINT_NORMAL], (s8)state->unk2A);
    // func_801F5F60 takes and returns the OT and packet cursor as s32, as do most of its callers.
    head = (void *)func_801F5F60((s32)ot, (s32)head, g_menuTint[MENU_TINT_NORMAL], 3);
    return func_801EFBB4(ot, head, func_801E60E8);
}

static void *DrawCardInfoPanel(CardMenuState *state, void *ot, void *head, s32 x, s32 y) {
    s32 value;
    s32 i;
    s32 posX;
    s32 posY;
    s32 icon;
    s32 color = 7;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    if (GetCardCount(state->card) >= 0) {
        posX = x + 0x57;
        posY = y + 6;
        head = DrawCardPicture(state, ot, head, posX, posY);
        posX = x + 8;
        posY = y + 0x2C;
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        head = (void *)func_801F0FEC(ot, head, posX, posY, func_801E5800(1), color);
        value = GetCardAttribute(state->card, 6);
        posX = x + 0x11;
        posY = y + 0x3A;
        if (value != 0) {
            for (i = 0; i < 8; i++) {
                if ((value >> i) & 1) {
                    head = (void *)func_801F0FEC(ot, head, posX, posY, func_801F6AFC(i + 0x15), color);
                    posX += 0x10;
                }
            }
        } else {
            head = (void *)func_801F0FEC(ot, head, posX, posY, func_801E5800(0xD), color);
        }
        for (i = 0; i < 4; i++) {
            value = GetCardAttribute(state->card, i + 2);
            if (value < 10) {
                icon = ICON_BOLD_DIGIT_0 + value;
            } else {
                icon = ICON_BOLD_A;
            }
            posX = x + g_cardRankOffsets[i].vx;
            posY = y + g_cardRankOffsets[i].vy;
            head = drawIcon(ot, head, icon, posX, posY, g_menuTint[MENU_TINT_NORMAL]);
        }
    } else {
        posX = x + 0x57;
        posY = y + 6;
        head = DrawCardBacksideSprite(state, ot, head, posX, posY);
    }
    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.w = 161;
    cfg->windowBackgroundRect.x = x;
    cfg->windowBackgroundRect.y = y;
    cfg->windowBackgroundRect.h = 76;
    head = DrawMenuWindow(ot, head, 0x1000, g_menuTint[MENU_TINT_NORMAL]);
    return head;
}

static void *func_801E66AC(CardMenuState *state, void *ot, void *head, s32 x, s32 y) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 color = DIALOG_COLOR_WHITE;
    D_801E6D08Entry *entry = D_801E6D08;
    s32 posY = y + 7;
    s32 posX;

    while (1) {
        if (entry->unk0 == D_801E6D08_END) {
            break;
        }
        posX = x + 7;
        // func_801F0FEC returns the display list pointer as u32, and giving it its pointer type breaks menumain's match
        head = (void *)func_801F0FEC(ot, head, posX, posY, func_801E5800(entry->unk0), color);
        posX = x + 152;
        // drawNumberMenuTint takes and returns the OT and the packet cursor as s32
        head = (void *)drawNumberMenuTint((s32)ot, (s32)head, (posY << 16) | (posX & 0xFFFF), state->unk32[entry->unk2], color);
        posY += 14;
        entry++;
    }

    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = x;
    cfg->windowBackgroundRect.y = y;
    cfg->windowBackgroundRect.w = 161;
    cfg->windowBackgroundRect.h = 83;
    return DrawMenuWindow(ot, head, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

// The OT and the packet cursor stay s32 because func_801EFBB4 calls this through MenuRowCallback, which every row renderer shares.
s32 func_801E67E4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 card = cfg->unk1E[a2];
    s32 color = DIALOG_COLOR_WHITE;
    s32 textId;
    s32 levelX;
    s32 nameX;
    s32 width;
    u8 cardText[512];
    u8 levelText[512];
    u8 *text;

    if (GetCardCount(card) < 0) {
        text = NULL;
    } else {
        // Attribute 7 is the card's name. GetCardAttribute returns every attribute as s32, so this one holds a pointer to the encoded text.
        decodeMessage((u8 *)GetCardAttribute(card, 7), cardText, -1);
        text = cardText;
    }
    if (text != NULL) {
        // Cards from 77 on (levels 8 to 10) use menu text 8 for this row, the others text 7.
        if (card >= 77) {
            textId = 8;
        } else {
            textId = 7;
        }
        decodeMessage(func_801E5800(textId), levelText, -1);
        // The x offsets go through levelX and nameX because adding them inline puts the additions in a different order than the original.
        levelX = a4 + 11;
        a1 = func_801F0FEC((void *)a0, (void *)a1, cfg->windowBackgroundRect.x + levelX, cfg->windowBackgroundRect.y + 6, levelText, color);
        width = getFirstLineWidth(text);
        nameX = a4 + 326;
        a1 = func_801F0FEC((void *)a0, (void *)a1, cfg->windowBackgroundRect.x + nameX - width, cfg->windowBackgroundRect.y + 6, text, color);
    }
    return a1;
}

/**
 * Initializes a card info dialog box and registers func_801E67E4
 * as the update callback.
 * @param state Card menu state.
 * @param a1 X position for callback
 * @param a2 Y position for callback
 * @param a3 Dialog type identifier
 * @param stackArg Scroll offset
 */
void *func_801E6920(CardMenuState *state, void *a1, void *a2, s32 a3, s32 stackArg) {
    g_menuDisplayCfg.iconType = 0;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = a3;
    g_menuDisplayCfg.windowBackgroundRect.w = 336;
    g_menuDisplayCfg.windowBackgroundRect.h = 22;
    g_menuDisplayCfg.columnCount = 1;
    g_menuDisplayCfg.pageStart = 0;
    g_menuDisplayCfg.pageEnd = 1;
    g_menuDisplayCfg.windowBackgroundRect.y = stackArg;
    g_menuDisplayCfg.scrollOffset = state->scroll;
    g_menuDisplayCfg.dataPtr = (s32)state->rowText;
    g_menuDisplayCfg.unk1E[0] = state->card;
    g_menuDisplayCfg.unk1E[1] = state->unk2C;
    return func_801EFBB4(a1, a2, func_801E67E4);
}

/**
 * @brief Render the full card detail screen layout.
 *
 * Sets up the rendering context, loads card data, then draws each
 * panel in sequence: the card image area, stat bars, card info
 * dialog, card name dialog, and the summary row. Returns the
 * accumulated render result.
 *
 * @param state Card menu state.
 * @param a1 X base position
 * @param a2 Y base position
 * @return Final render chain result
 */
s32 func_801E69AC(CardMenuState *state, void *a1, void *a2) {
    void *result;
    s32 saved;
    s32 v1;

    saved = getDisplayListHead();
    func_801F1AFC();
    setMenuBrightness(state->intensity);
    v1 = 0x1E;
    result = DrawCardInfoPanel(state, a1, a2, 0xC0, v1);
    v1 = 0x6A;
    result = func_801E66AC(state, a1, result, 0xC0, v1);
    v1 = 0xC0;
    result = func_801E6920(state, a1, result, 0x18, v1);
    v1 = 0x6;
    result = func_801E6058(state, a1, result, 0x18, v1);
    result = func_801E634C(state, a1, result, 0x1E, 0x1E);
    func_801F1B10();
    storeGpuPacket(saved);
    // MenuDrawCallback, the type every menu's draw callback shares, returns the packet cursor as s32.
    return (s32)result;
}

/**
 * Initializes the card menu: registers update/render callbacks,
 * clears position state, runs the setup loop, then optionally
 * initializes the first card entry.
 */
void func_801E6AA8(void) {
    CardMenuState *state = func_801F179C(func_801E5F4C, func_801E69AC);

    D_801E7D64 = -1;
    D_801E7D66 = -1;
    do {
    } while (pollCdReadStatus() != 0);
    func_801F0948(0);
    if (state != NULL) {
        state->unk42 = 1;
        state->intensity = 0;
        D_801E7D64 = -1;
        func_801E5980(state);
        func_801E58A4(0);
        func_801E5F4C(state);
    }
}

/**
 * @brief Look up card data by index and field selector.
 *
 * Uses a0 to index into g_cardStats (8-byte stride) and a1 to select
 * which field to return:
 *   1: Page number (a0 / 11 + 1)
 *   2-6: Byte fields 0-4 from the table entry
 *   7: Card name string pointer, with sub-dispatch based on card type
 *
 * @param a0 Card index
 * @param a1 Field selector (1-7)
 * @return Requested field value, or 0 if a1 is out of range
 */
INCLUDE_ASM("asm/ovl/menucrd/nonmatchings/menucrd", GetCardAttribute);
