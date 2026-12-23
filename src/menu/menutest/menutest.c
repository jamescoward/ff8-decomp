#include "common.h"
#include "memlayout.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "menutest.h"
#include "gamestate.h"
#include "psxsdk/libgte.h"
#include "ui/display.h"
#include "menumain3.h"
#include "overlay.h"
#include "psxsdk/libetc.h"
#include "ui/icon.h"
#include "snd_sfx.h"
#include "ui/dialog.h"
#include "ui/font.h"
#include "ui/text.h"
#include "numstr.h"
#include "game.h"

/**
 * @brief Test menu task state, allocated by func_801F179C.
 *
 * The first 0x10 bytes belong to the menumain allocator (task links and the
 * tick/draw callbacks).
 */
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 pad04[0xC];
    /* 0x10 */ u16 state;
    /* 0x12 */ u8 pad12[0xE];
    /* 0x20 */ u8 *text;         /**< Text drawn centred in the bottom panel. */
    /* 0x24 */ s16 intensity;    /**< Menu color intensity. */
    /* 0x26 */ s16 score;        /**< Questions answered correctly. */
    /* 0x28 */ u8 pad28[2];
    /* 0x2A */ s16 scroll;       /**< Scroll position, looked up in the g_menuEasingTable falloff table. */
    /* 0x2C */ u8 levelPicked;   /**< 1 when the tutorial menu picked a level (func_801E28D4() != 0xFF). */
    /* 0x2D */ u8 level;         /**< Test level, 0-based. */
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 choice;        /**< Choice under the cursor: 0 = Yes, 1 = No. */
} TestMenuState;

#define FUNC_801E59B4_CMD_A 0x0A
#define FUNC_801E59B4_CMD_B 0x0B

/** @brief Number of SeeD test levels. */
#define TEST_LEVEL_COUNT 30

#define TEST_QUESTION_COUNT 10

#define TEST_FADE_STEP 0x100
#define TEST_INTENSITY_MAX 0x1000

#define TEST_SCROLL_STEP 0x200

// Once func_801F7A54 returns this, passing a test no longer raises it.
#define FUNC_801F7A54_MAX 31

/**
 * @brief mngrp.bin slice holding level 1's questions; level n is this plus n.
 *
 * Each level's slice is a TestQuestionTable.
 */
#define TEST_FIRST_SLICE 0x60

/**
 * @brief A level's questions: a count, then each TestQuestion's byte offset from
 *        the start of the table (the layout of menumain's D_801F8BB8 text table too).
 */
typedef struct {
    u16 count;
    u16 offsets[1];
} TestQuestionTable;

/** @brief A SeeD test question, one entry of a TestQuestionTable. */
typedef struct {
    u8 answer;   /**< Correct answer: 0 = Yes, 1 = No. */
    u8 text[1];  /**< Question text in FF8 encoding; a 0x0B marker precedes each choice. */
} TestQuestion;

/** @brief Position func_801E59B4 records for a choice marker, relative to the text origin. */
typedef struct {
    s16 x;
    s16 y;
    s16 choice;  /**< Choice the marker belongs to: its code minus 0x20. */
    s16 pad06;
} TestChoiceMark;

extern s16 g_testChoiceCount;
extern u8 g_testAnswer;
extern s32 D_801E7ACC[3];
extern u8 D_801E7ADC[];
extern u8 g_testQuestionText[];
extern u8 g_testHeaderText[];
extern TestChoiceMark g_testChoiceMarks[];
extern u8 D_801FABD4;
extern u8 D_801E69B8[];

/** Center offset: maxW = width, tw = (maxW - tw) / 2 */
#define CalcCenter(maxW, tw, w) \
    do { (maxW) = (w); (tw) = ((maxW) - (tw)) / 2; break; } while (1)

void func_801E5D74(TestMenuState *state);

/** @brief Look up string @p a0 in menu text category 0xD. */
u8 *func_801E5800(s32 a0) {
    return func_801F08D4(1, 0xD, a0, 0);
}

/**
 * Places the cursor on choice @c state->choice: its g_testChoiceMarks position
 * from the text origin (0x22, 0x23), slid left by the g_menuEasingTable falloff of
 * @c state->scroll, passed to func_801F0A34.
 * @param a0 Display mode parameter (passed through to func_801F0A34)
 * @param state Test menu state.
 */
void func_801E582C(s32 a0, TestMenuState *state) {
    TestChoiceMark *marks = g_testChoiceMarks;
    s32 idx = state->choice;
    s32 scroll = state->scroll;
    s32 x;
    s32 y;
    s32 v0;
    s32 v1;

    x = marks[idx].x; // load and add kept apart so the loads go straight into t0/a3
    y = marks[idx].y;
    x += 0x22;
    y += 0x23;
    if (scroll < 0) scroll += 0x3F;
    v1 = g_menuEasingTable[scroll >> 6];
    v0 = (v1 * 3) << 7;
    if (v0 < 0) v0 += 0xFFF;
    func_801F0A34(a0, 0, x - (v0 >> 12), y);
}

/**
 * Decodes a string using func_801F7A54 key and intToDecStringShort/replaceLeadingZeros,
 * then copies it to D_801E7ADC via CopyString.
 */
void func_801E58B8(void) {
    u8 buf[0x20];
    u8 *p = buf;
    s32 v0;

    v0 = func_801F7A54();
    if (v0 == 0x1F) {
        CopyString(D_801E7ADC, func_801F6AFC(0x39));
        return;
    }
    v0 = func_801F7A54();
    intToDecStringShort(v0, p, 1);
    replaceLeadingZeros(p, 4, 1, 0x10);
    if (*p == 0x10) {
        s32 c = 0x10;
        do {
            p++;
        } while (*p == c);
    }
    {
        u8 *q = p;
        if (*p != 0) {
            do {
                *q += (u8)(getMenuString(0xB)[1] - 1);
                q++;
            } while (*q != 0);
        }
    }
    CopyString(D_801E7ADC, p);
}

/**
 * Decodes the text in arg0 into arg1, filling in the numbers and the name it asks
 * for. Where the text has a choice marker, its position goes into arg2. Returns the
 * number of markers. The decoded message is held on the scratchpad.
 */
static s32 func_801E59B4(u8 *arg0, u8 *arg1, TestChoiceMark *arg2) {
    u8 num[64];
    u8 *buf;
    u8 *savedGp;
    u8 *tempGp;
    u8 *ret; // never read, but the original fetches $gp here
    u8 *pos;
    u8 *str;
    u8 *digit;
    s32 ch;
    s32 count;
    s32 x;
    s32 y;

    count = 0;
    x = 0;
    y = 0;
    GP_SAVE_SCRATCH(tempGp);
    savedGp = tempGp;
    GP_ALLOC(buf, DIALOG_MSG_BUF_SIZE);
    if (arg0 != NULL) {
        while (1) {
            if (arg0 == NULL) {
                goto end;
            }
            decodeMessage(arg0, buf, -1);
            arg0 = nextMessageLine(arg0);
            pos = buf;
            while (1) {
                ch = *pos++;
                if (ch == MSG_NEW_PAGE || ch == MSG_NEW_PAGE_MARKED || ch == MSG_END) {
                    goto end;
                }
                if (ch == FUNC_801E59B4_CMD_A) {
                    ch = *pos++;
                    str = num;
                    switch (ch) {
                    case 0x21:
                        intToDecStringShort(D_801E7ACC[2], str, 1);
                        break;
                    case 0x22:
                        intToDecStringShort(D_801E7ACC[1], str, 1);
                        break;
                    case 0x26:
                        str = D_801E7ADC;
                        goto copy; // no form without the jump matches
                    case 0x20:
                        intToDecStringShort(D_801E7ACC[0], str, 1);
                        break;
                    }
                    replaceLeadingZeros(str, 4, 1, 0x10);
                    while (*str == 0x10) {
                        str++;
                    }
                    for (digit = str; *digit != 0; digit++) {
                        *digit += (u8)(getMenuString(11)[1] - 1);
                    }
                copy:
                    while (*str != 0) {
                        *arg1++ = *str++;
                    }
                    continue;
                }
                if (ch == FUNC_801E59B4_CMD_B) {
                    s32 choice = *pos++;

                    count++;
                    arg2->x = x;
                    arg2->y = y;
                    arg2->choice = choice - 0x20;
                    arg2++;
                    continue;
                }
                *arg1++ = ch;
                if (ch >= 0x19) {
                    if (ch >= 0x20) {
                        ch -= 0x20;
                    } else if (ch < 0x1C) {
                        ch *= 0xE0;
                        *arg1++ = *pos;
                        ch += *pos++;
                        ch -= 0x1520;
                    } else {
                        ch *= 0xE0;
                        *arg1++ = *pos;
                        ch += *pos++;
                        ch -= 0x18A0;
                        ch |= TEXT_GLYPH_PAGE2;
                    }
                    x += getNibbleValue(ch);
                    continue;
                }
                if (ch == MSG_NEWLINE) {
                    x = 0;
                    y += DIALOG_LINE_HEIGHT;
                    break;
                }
                if (ch >= 0x10) {
                    continue;
                }
                *arg1++ = *pos;
                if (ch == MSG_CMD_ICON) {
                    ch = *pos++;
                    x += getIconWidth(func_8002C734(ch));
                    x++;
                    continue;
                }
                pos++;
            }
        }
    }
end:
    *arg1 = 0;
    GP_FREE(DIALOG_MSG_BUF_SIZE);
    GP_RESTORE_RET(savedGp, ret);
    return count;
}

/**
 * @brief Lay out question @p index of a level's @p table: its answer goes to
 *        g_testAnswer, its text to g_testQuestionText, its choice markers to
 *        g_testChoiceMarks and their count to g_testChoiceCount.
 * @param table The level's questions.
 * @param index Question to lay out.
 */
void func_801E5D18(TestQuestionTable *table, s32 index) {
    TestQuestion *question = (TestQuestion *)((u8 *)table + table->offsets[index]);

    g_testAnswer = question->answer;
    g_testChoiceCount = func_801E59B4(question->text, g_testQuestionText, g_testChoiceMarks);
}

/**
 * Menu test state machine — drives all menu navigation and display logic.
 * Uses a 28-case switch on @c state->state, with cases
 * handling: initial display (0), VSync wait (1), page transition checks (2),
 * resource allocation (3,6), fade-in animation (4,7,10,15), input polling (5,8,11),
 * text decode (9), scroll animation (13,14,19,20,25,26), page navigation (16,17),
 * confirmation (21,22), and cleanup/exit (27).
 * Reads input via func_801F0948/pollCdReadStatus, fades @c intensity, moves
 * @c scroll, tracks @c level, @c unk2E and @c choice, counts @c score, sets
 * @c text, and dispatches rendering via func_801E582C, func_801E5D18,
 * func_801E58B8, func_801F6800.
 * @param state Test menu state (s1 = state, s2 = &state->state, s3/s0 from g_menuDisplayCfg)
 */
void func_801E5D74(TestMenuState *state) {
    u16 inputRepeat = g_menuDisplayCfg.inputRepeat;
    u16 inputNew = g_menuDisplayCfg.inputNew;
    u16 stateValue = state->state;
    u16 *statePtr = &state->state;
    u8 index;

    /**
     * States 2 and 19 run another state in the same frame by jumping back here.
     * A while (1) loop with continue compiles differently, so the match needs the label.
     */
dispatch:
    switch (stateValue) {
    case 0:
        *statePtr = 1;
        break;
    case 1:
        if (pollCdReadStatus() == 0) {
            *statePtr = 2;
        }
        break;
    case 2:
        if (state->levelPicked == 1) {
            stateValue = 17;
            goto dispatch;
        }
        if (state->level >= TEST_LEVEL_COUNT) {
            stateValue = 3;
            goto dispatch;
        }
        if (func_801F7A54() == FUNC_801F7A54_MAX) {
            stateValue = 9;
            goto dispatch;
        }
        stateValue = 14;
        if (D_801FABD4 < state->level + 1) {
            stateValue = 6;
        }
        goto dispatch;
    case 3:
        state->text = func_801E5800(0x21);
        func_801E5D18((TestQuestionTable *)MENU_IMAGE_ADDR, 5);
        state->choice = 0;
        *statePtr = 4;
        break;
    case 4:
        state->intensity += TEST_FADE_STEP;
        if (state->intensity >= TEST_INTENSITY_MAX) {
            state->intensity = TEST_INTENSITY_MAX;
            *statePtr = 5;
        }
        func_801E582C(1, state);
        break;
    case 5:
        func_801E582C(1, state);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            *statePtr = 24;
        }
        break;
    case 8:
        func_801E582C(1, state);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            *statePtr = 24;
        }
        break;
    case 6:
        D_801E7ACC[0] = D_801FABD4;
        D_801E7ACC[1] = state->level;
        state->text = func_801E5800(0x21);
        func_801E5D18((TestQuestionTable *)MENU_IMAGE_ADDR, 10);
        state->choice = 0;
        *statePtr = 7;
        break;
    case 7:
        state->intensity += TEST_FADE_STEP;
        if (state->intensity >= TEST_INTENSITY_MAX) {
            state->intensity = TEST_INTENSITY_MAX;
            *statePtr = 8;
        }
        func_801E582C(1, state);
        break;
    case 9:
        func_801E58B8();
        func_801E5D18((TestQuestionTable *)MENU_IMAGE_ADDR, 6);
        state->choice = 1;
        *statePtr = 10;
        break;
    case 10:
        state->intensity += TEST_FADE_STEP;
        if (state->intensity >= TEST_INTENSITY_MAX) {
            state->intensity = TEST_INTENSITY_MAX;
            *statePtr = 11;
        }
        func_801E582C(1, state);
        break;
    case 11:
        state->choice = func_801F6800(inputRepeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (state->choice == 0) {
                *statePtr = 12;
            } else {
                *statePtr = 24;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 24;
        }
        break;
    case 12:
        func_801E5D18((TestQuestionTable *)MENU_IMAGE_ADDR, 7);
        state->choice = 0;
        *statePtr = 13;
        break;
    case 13:
        state->choice = func_801F6800(inputRepeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (state->choice == 0) {
                *statePtr = 24;
            } else {
                *statePtr = 14;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 24;
        }
        break;
    case 14:
        state->choice = 0;
        D_801E7ACC[0] = state->level;
        D_801E7ACC[1] = state->level + 1;
        func_801E5D18((TestQuestionTable *)MENU_IMAGE_ADDR, state->level != 0);
        *statePtr = 15;
        break;
    case 15:
        state->intensity += TEST_FADE_STEP;
        if (state->intensity >= TEST_INTENSITY_MAX) {
            state->intensity = TEST_INTENSITY_MAX;
            *statePtr = 16;
        }
        func_801E582C(1, state);
        break;
    case 16:
        state->choice = func_801F6800(inputRepeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (state->choice != 0) {
                *statePtr = 24;
            } else {
                D_801E7ACC[0] = state->level + 1;
                func_801E59B4(func_801E5800(0x13), g_testHeaderText, g_testChoiceMarks);
                *statePtr = 18;
            }
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 24;
        }
        break;
    case 17:
        D_801E7ACC[0] = state->level;
        D_801E7ACC[1] = state->level + 1;
        state->intensity += TEST_FADE_STEP;
        state->choice = 0;
        if (state->intensity >= TEST_INTENSITY_MAX) {
            state->intensity = TEST_INTENSITY_MAX;
            *statePtr = 18;
        }
        break;
    case 18:
        state->choice = 0;
        state->text = func_801E5800(0x1B);
        func_801E5D18((TestQuestionTable *)MENU_SUBOVERLAY_ADDR, state->unk2E);
        state->scroll = 0;
        *statePtr = 19;
        func_801E582C(1, state);
        break;
    case 19:
        state->scroll -= TEST_SCROLL_STEP;
        if (state->scroll <= 0 || inputRepeat != 0) {
            state->scroll = 0;
            func_801E582C(1, state);
            *statePtr = 20;
            stateValue = 20;
            goto dispatch;
        }
        func_801E582C(1, state);
        break;
    case 20:
        *statePtr = 21;
    case 21:
        state->choice = func_801F6800(inputRepeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            if (state->choice == g_testAnswer) {
                state->score++;
            }
            state->unk2E++;
            if (state->unk2E >= TEST_QUESTION_COUNT) {
                *statePtr = 22;
            } else {
                *statePtr = 18;
            }
        }
        break;
    case 22:
        state->choice = 0;
        state->text = func_801E5800(0x21);
        if (state->score == TEST_QUESTION_COUNT) {
            D_801E7ACC[0] = state->level + 1;
            playSoundEffect(0x16);
            playSoundEffect(0x17);
            playSoundEffect(0x18);
            if (state->levelPicked == 0) {
                g_gameState.mainData.tutoEntryCount++;
                if (func_801F7A54() != FUNC_801F7A54_MAX) {
                    index = 2;
                    func_801F7AD4(func_801F7A54() + 1);
                } else {
                    index = 3;
                }
                func_801E58B8();
            } else {
                index = 8;
            }
        } else {
            sendSpuCommand(5);
            D_801E7ACC[0] = state->score * 10;
            index = 4;
            if (state->levelPicked != 0) {
                index = 9;
            }
        }
        func_801E5D18((TestQuestionTable *)MENU_IMAGE_ADDR, index);
        func_801E582C(1, state);
        *statePtr = 23;
        break;
    case 23:
        func_801E582C(1, state);
        if (inputNew & PADRdown) {
            sendSpuCommand(2);
            *statePtr = 24;
        }
        break;
    case 24:
        *statePtr = 25;
    case 25:
        state->intensity -= TEST_FADE_STEP;
        if (state->intensity <= 0) {
            state->intensity = 0;
            *statePtr = 26;
        }
        func_801E582C(1, state);
        break;
    case 26:
        if (pollCdReadStatus() == 0) {
            *statePtr = 27;
        }
        break;
    case 27:
        func_801F18FC(&state->unk0);
        func_801F0BB0();
        break;
    }
    func_801F1DB0(state->intensity);
    setTextBrightness(state->intensity);
    func_801F0948(state->intensity);
}

/**
 * Sets up a GPU frame with centered text display for the header area.
 * Measures text width via measureMessage, centers it within 0xF4 pixels,
 * draws via drawMessageText, configures g_menuDisplayCfg display struct
 * (0x18, 0x6, 0xF4, 0x16), and submits via DrawMenuWindow.
 * @param a0 Display list pointer
 * @param a1 OT pointer
 * @return Result of DrawMenuWindow
 */
void *func_801E64B4(P_TAG *a0, SPRT *a1) {
    u8 *text = g_testHeaderText;
    s32 maxW;
    s32 v0;
    s32 buf;

    v0 = measureMessage(text);
    CalcCenter(maxW, v0, 0xF4); // the macro's do/break/while(1) shape puts maxW in s3
    drawMessageText(a0, v0 + 0x18, 0xC, text);
    g_menuDisplayCfg.iconType = 0;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = 24;
    g_menuDisplayCfg.windowBackgroundRect.y = 6;
    g_menuDisplayCfg.windowBackgroundRect.w = maxW;
    g_menuDisplayCfg.windowBackgroundRect.h = 22;
    a1 = DrawMenuWindow(a0, a1, ONE, g_menuTint[MENU_TINT_NORMAL]);
    return a1;
}

/**
 * Sets up GPU display for the scrollable text body area.
 * Computes scroll offset from g_menuEasingTable animation table (same pattern as
 * func_801E582C), draws text at the scroll-adjusted X position via drawMessageText,
 * then configures two g_menuDisplayCfg display regions:
 * first (0x1C, 0x21, 0x148, 0x9F) submitted via func_801EF800,
 * second (0x18, 0x1D, 0x150, 0xA7) submitted via DrawMenuWindow.
 * @param state Test menu state.
 * @param a1 Display list pointer
 * @param a2 OT pointer
 * @return Result of DrawMenuWindow
 */
void *func_801E6570(TestMenuState *state, P_TAG *a1, DR_AREA *a2) {
    s32 x = 0x22;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 scroll = state->scroll;
    s32 v0;
    s32 v1;

    if (scroll < 0) scroll += 0x3F;
    v1 = g_menuEasingTable[scroll >> 6]; // own variable: puts the lhu result in v0 for the multiply
    v0 = (v1 * 3) << 7;
    if (v0 < 0) v0 += 0xFFF;
    x -= v0 >> 12;

    a2 = func_801EF8D8(a1, a2);
    drawMessageText(a1, x, 0x23, g_testQuestionText);

    cfg->windowBackgroundRect.x = 28;
    cfg->windowBackgroundRect.y = 33;
    cfg->windowBackgroundRect.w = 328;
    cfg->windowBackgroundRect.h = 159;
    a2 = func_801EF800(a1, a2, &cfg->windowBackgroundRect);

    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = 24;
    cfg->windowBackgroundRect.y = 29;
    cfg->windowBackgroundRect.w = 336;
    cfg->windowBackgroundRect.h = 167;
    return DrawMenuWindow(a1, a2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * Sets up GPU display for a secondary text area, similar to func_801E64B4.
 * Centers @c state->text within 0x150 pixels, draws via drawMessageText
 * at Y=0xC8, configures g_menuDisplayCfg (0x18, 0xC4, 0x150, 0x14), and submits
 * via DrawMenuWindow.
 * @param state Test menu state.
 * @param a1 Display list pointer
 * @param a2 OT pointer
 * @return Result of DrawMenuWindow
 */
void *func_801E66A8(TestMenuState *state, P_TAG *a1, SPRT *a2) {
    s32 maxW;
    s32 v0;

    v0 = measureMessage(state->text);
    CalcCenter(maxW, v0, 0x150);
    drawMessageText(a1, v0 + 0x18, 0xC8, state->text);
    g_menuDisplayCfg.iconType = 0;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = 24;
    g_menuDisplayCfg.windowBackgroundRect.y = 196;
    g_menuDisplayCfg.windowBackgroundRect.w = maxW;
    g_menuDisplayCfg.windowBackgroundRect.h = 20;
    a2 = DrawMenuWindow(a1, a2, ONE, g_menuTint[MENU_TINT_NORMAL]);
    return a2;
}

/**
 * Sets up menu display rendering pipeline.
 * @param state Test menu state.
 * @param a1 Display buffer 1
 * @param a2 Display buffer 2
 * @return Final display buffer pointer from func_801F1B10
 */
void *func_801E6760(TestMenuState *state, P_TAG *a1, void *a2) {
    void *v0;

    func_801F1AFC();
    setMenuBrightness(state->intensity);
    setNextPageMarkerBrightness(state->intensity);
    v0 = func_801E64B4(a1, a2);
    v0 = func_801E6570(state, a1, v0);
    v0 = func_801E66A8(state, a1, v0);
    func_801F1B10();
    return v0;
}

/**
 * @brief Test menu overlay entry: allocate the task state and run its first tick.
 *
 * func_801E5D74 is the task's tick callback and func_801E6760 its draw
 * callback. Runs the level the player picked in the tutorial menu, or level
 * tutoEntryCount when none was picked (func_801E28D4() returns
 * 0xFF), and loads that level's questions.
 */
void func_801E67F0(void) {
    TestMenuState *state;
    s32 v0;
    u8 *text;

    state = func_801F179C(func_801E5D74, func_801E6760);
    func_801F0948(0);
    func_801F5440();
    do {
        v0 = pollCdReadStatus();
    } while (v0 != 0);
    if (state == NULL) {
        return;
    }
    state->score = 0;
    func_801F1D34(D_801E69B8);
    func_801F1DB0(0);
    v0 = func_801E28D4();
    if (v0 == 0xFF) {
        state->levelPicked = 0;
        state->level = g_gameState.mainData.tutoEntryCount;
        text = func_801E5800(0x11);
        func_801E59B4(text, g_testHeaderText, g_testChoiceMarks);
        text = func_801E5800(0x1A);
    } else {
        state->levelPicked = 1;
        v0 = func_801E28D4();
        state->level = v0;
        D_801E7ACC[0] = state->level;
        D_801E7ACC[1] = state->level + 1;
        text = func_801E5800(0x16);
        func_801E59B4(text, g_testHeaderText, g_testChoiceMarks);
        text = func_801E5800(0x1B);
    }
    state->text = text;
    state->unk2E = 0;
    state->score = 0;
    g_testQuestionText[0] = 0;
    if (state->level < TEST_LEVEL_COUNT) {
        loadSubOverlay(state->level + TEST_FIRST_SLICE, PSX_RAM(u8, MENU_SUBOVERLAY_ADDR));
    }
    state->scroll = 0;
    func_801E5D74(state);
}
