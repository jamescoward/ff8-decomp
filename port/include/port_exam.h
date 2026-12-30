/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The report on the SeeD exam on the lower screen: when the game shows its own result, and in the main menu on Square ever after.
 * The build includes this in its copies of the field's loop, src/field/fe_object1.c, and of the main menu,
 * src/menu/menumain/menumain2b.c (port/config/patches.txt). It only reads the game's memory, and draws with the game's own windows and
 * letters into the first layer of the lower screen (port_layer_begin, port_mem.h). port/runtime/exam.c has what the marks are made of.
 */
#ifndef PORT_EXAM_H
#define PORT_EXAM_H

#include "port_map_side.h"

#define PORT_EXAM_MARKS_H 137
#define PORT_EXAM_H_ALL (PORT_MAP_Y + PORT_MAP_H)
#define PORT_EXAM_ROW 26        /* two lines for each mark */
#define PORT_EXAM_POINTS 252    /* where the two columns of numbers end */
#define PORT_EXAM_WORTH 310
#define PORT_EXAM_LINE 12
/* It is drawn in steps, one a picture, each with all that came before: PSY-Z has to decode the letters in each colour first, which is
 * too much for one picture of a room. */
enum { PORT_EXAM_STEP_WINDOWS, PORT_EXAM_STEP_HALF, PORT_EXAM_STEP_MARKS, PORT_EXAM_STEP_RANK, PORT_EXAM_STEPS };
#define PORT_EXAM_DARK 0x800 /* the windows, half as bright as a menu's, or the game's red is hard to read on them */

#define PORT_EXAM_BYTE(n) (((const u8 *)&g_gameState)[GAMESTATE_MISC3_OFFSET + (n)]) /* the scripts' variable n */
#define PORT_EXAM_WORD(n) (PORT_EXAM_BYTE(n) | PORT_EXAM_BYTE((n) + 1) << 8)

/* docs/seed-exam.md says how each variable was found. */
static void port_exam_read(PortExam *exam) {
    const s32 flags = PORT_EXAM_BYTE(530);
    exam->left = PORT_EXAM_WORD(724);
    exam->spare = PORT_EXAM_WORD(732);
    exam->beaten = PORT_EXAM_WORD(726);
    exam->fled = PORT_EXAM_BYTE(729);
    exam->deducted = PORT_EXAM_BYTE(728);
    exam->flags = (flags & 64 ? PORT_EXAM_ROBOT : 0) | (flags & 128 ? PORT_EXAM_PUB : 0) | (flags & 32 ? PORT_EXAM_CLIFF : 0)
                | (PORT_EXAM_BYTE(460) & 64 ? PORT_EXAM_GUNBLADE : 0);
    exam->seconds = g_gameState.mainData.playTimeSeconds;
    exam->steps = g_gameState.fieldVars.stepCounter;
}

/* From x on, or up to it. */
static void port_exam_text(s32 x, s32 y, const char *text, s32 colour, s32 to_right) {
    u8 letters[sizeof(((PortExamMark *)0)->what)];
    s32 i;
    port_letters(letters, text);
    for (i = 0; to_right && letters[i]; i++) {
        x -= getNibbleValue(letters[i] - 0x20);
    }
    port_map_text(x, y, letters, colour);
}

/* What something adds to the rank, 1.00 for each rank. */
static void port_exam_worth(s32 y, s32 worth, s32 sign) {
    char text[8];
    s32 size = worth < 0 ? -worth : worth, i = sign;
    if (sign) {
        text[0] = worth < 0 ? '-' : '+';
    }
    if (size >= 1000) {
        text[i++] = '0' + size / 1000;
    }
    text[i++] = '0' + size / 100 % 10;
    text[i++] = '.';
    text[i++] = '0' + size / 10 % 10;
    text[i++] = '0' + size % 10;
    text[i] = 0;
    port_exam_text(PORT_EXAM_WORTH, y, text, worth < 0 ? DIALOG_COLOR_RED : DIALOG_COLOR_WHITE, 1);
}

static void port_exam_heading(void) {
    port_exam_text(8, 6, "Balamb Garden: SeeD exam", DIALOG_COLOR_YELLOW, 0);
    port_exam_text(PORT_EXAM_POINTS, 6, "Points", DIALOG_COLOR_GRAY, 1);
    port_exam_text(PORT_EXAM_WORTH, 6, "Rank", DIALOG_COLOR_GRAY, 1);
    port_map_flush();
}

static void port_exam_mark(s32 i, const PortExamMark *mark) {
    static const char *const names[PORT_EXAM_MARKS] = {"Conduct", "Judgment", "Attack", "Spirit", "Attitude"};
    const s32 y = PORT_MAP_Y + 5 + i * PORT_EXAM_ROW;
    char number[8];
    s32 digits = 0;
    port_exam_text(8, y, names[i], DIALOG_COLOR_WHITE, 0);
    if (mark->points >= 100) {
        number[digits++] = '1';
    }
    if (mark->points >= 10) {
        number[digits++] = '0' + mark->points / 10 % 10;
    }
    number[digits++] = '0' + mark->points % 10;
    number[digits] = 0;
    port_exam_text(PORT_EXAM_POINTS, y, number, DIALOG_COLOR_WHITE, 1);
    port_exam_worth(y, mark->worth, mark->worth != 0);
    port_map_flush();
    port_exam_text(20, y + PORT_EXAM_LINE, mark->what, mark->worth < 0 ? DIALOG_COLOR_WHITE : DIALOG_COLOR_GRAY, 0);
    port_map_flush();
}

static void port_exam_rank(const PortExamReport *report) {
    char number[8];
    s32 i, y, digits, sum = report->start + report->robot + report->gunblade;
    for (i = 0; i < PORT_EXAM_MARKS; i++) {
        sum += report->marks[i].worth;
    }
    y = PORT_MAP_Y + PORT_EXAM_MARKS_H + 4;
    port_exam_text(8, y, "Everyone starts at", DIALOG_COLOR_GRAY, 0);
    port_exam_worth(y, report->start, 0);
    if (report->robot) {
        y += PORT_EXAM_LINE;
        port_exam_text(8, y, "Bonus: destroyed the robot", DIALOG_COLOR_WHITE, 0);
        port_exam_worth(y, report->robot, 1);
    }
    if (report->gunblade) {
        y += PORT_EXAM_LINE;
        port_exam_text(8, y, "Penalty: drew your gunblade in the Garden", DIALOG_COLOR_WHITE, 0);
        port_exam_worth(y, report->gunblade, 1);
    }
    port_map_flush();
    y = PORT_EXAM_H_ALL - 16;
    i = report->total / 100;
    port_exam_text(8, y, sum > report->total ? "SeeD rank, never over 10" : sum < report->total ? "SeeD rank, never under 1" : "SeeD rank",
                   DIALOG_COLOR_YELLOW, 0);
    digits = 0;
    if (i >= 10) {
        number[digits++] = '1';
    }
    number[digits++] = '0' + i % 10;
    number[digits] = 0;
    port_exam_text(PORT_EXAM_POINTS, y, number, DIALOG_COLOR_YELLOW, 1);
    port_exam_worth(y, report->total, 0);
    port_map_flush();
}

static void port_exam_draw(const PortExam *exam, s32 step) {
    const s32 brightness = g_menuBrightness;
    PortExamReport report;
    s32 i, y;
    if (port_layer_begin(PORT_LAYER_STILL, NULL, NULL) != 0) {
        return;
    }
    port_exam_marks(exam, &report);
    setMenuBrightness(PORT_EXAM_DARK);
    port_map_list();
    port_map_window(0, 0, PORT_SCREEN_W, PORT_MAP_Y);
    port_map_window(0, PORT_MAP_Y, PORT_SCREEN_W, PORT_EXAM_MARKS_H);
    port_map_flush();
    y = PORT_MAP_Y + PORT_EXAM_MARKS_H;
    port_map_window(0, y, PORT_SCREEN_W, PORT_EXAM_H_ALL - y);
    port_map_flush();
    setMenuBrightness(0x1000);
    if (step >= PORT_EXAM_STEP_HALF) {
        port_exam_heading();
        for (i = 0; i < (step == PORT_EXAM_STEP_HALF ? 2 : PORT_EXAM_MARKS); i++) {
            port_exam_mark(i, &report.marks[i]);
        }
    }
    if (step >= PORT_EXAM_STEP_RANK) {
        port_exam_rank(&report);
    }
    setMenuBrightness(brightness);
    port_layer_end();
}

/* Once for each picture in which the report is there, with whether it has to begin again. */
static void port_exam_show(const PortExam *exam, s32 begin) {
    static s32 step;
    step = begin ? 0 : step;
    if (step < PORT_EXAM_STEPS) {
        port_exam_draw(exam, step++);
    }
}

#endif
