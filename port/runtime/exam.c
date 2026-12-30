/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The report on the SeeD exam (docs/seed-exam.md): how the marks come from what the player did, as the script of the room with
 * the game's own result works them out, when the lower screen shows it, and what is kept of it. port/include/port_exam.h reads the
 * game's values and draws it.
 *
 * Later rooms use some of those values for other things. So what they were is kept in exam.txt in the data folder, for the last
 * few exams, and never in a save. A save finds its own there by what stays in it for good.
 */
#include <stdio.h>

#include "runtime.h"

int port_exam_on;

/* --- the marks ------------------------------------------------------------------------------------- */

#define START 500 /* what a new game begins with: rank 5, as 100 are one */
#define LOWEST 100 /* after each step */
#define HIGHEST 1000 /* in the end */

/* The first line whose limit isn't reached yet. */
typedef struct {
    int below, worth, points;
} Step;
#define REST 0x7FFFFFFF

static const Step conduct[] = {{180, -100, 0}, {360, -50, 10},  {600, -30, 20}, {900, 0, 30},   {1020, 10, 40}, {1140, 20, 50},
                               {1200, 30, 60}, {1380, 50, 70}, {1440, 60, 80}, {1500, 70, 90}, {REST, 80, 100}};
static const Step judgment[] = {{8, 100, 100},  {30, 80, 90},   {60, 70, 80},   {120, 50, 70},  {180, 30, 60}, {600, 0, 50},
                                {660, -50, 40}, {720, -60, 30}, {780, -70, 20}, {840, -80, 10}, {900, -90, 5}, {REST, -100, 0}};
static const Step attack[] = {{7, -100, 0}, {8, 50, 50},  {10, -100, 0}, {15, -50, 20},
                              {20, 0, 30},  {25, 50, 50}, {75, 25, 80}, {REST, 100, 100}}; /* one more for each enemy in the last but one */
static const Step spirit[] = {{2, 100, 100}, {3, 50, 70}, {5, 0, 50}, {10, 0, 30}, {REST, -100, 0}}; /* 10 less for each there */
static const Step attitude[] = {{1, 100, 100}, {9, 70, 80}, {14, 50, 70}, {18, 30, 50}, {25, 0, 30}, {REST, 0, 10}}; /* and 2 less */

static void mark(PortExamMark *m, const Step *steps, int count) {
    while (count >= steps->below) {
        steps++;
    }
    m->worth = steps->worth;
    m->points = steps->points;
}

static int clamp(int value, int low, int high) {
    return value < low ? low : value > high ? high : value;
}

void port_exam_marks(const PortExam *exam, PortExamReport *report) {
    PortExamMark *m = report->marks;
    const int spent = exam->flags & PORT_EXAM_PUB ? 20 : 0, cliff = exam->flags & PORT_EXAM_CLIFF ? 5 : 0;
    static const unsigned char order[PORT_EXAM_MARKS] = {0, 2, 3, 4, 1}; /* in which the script adds them */
    int i, rest = exam->deducted - spent - cliff;

    mark(&m[0], conduct, exam->left);
    snprintf(m[0].what, sizeof m[0].what, "At the shore with %d:%02d left (more is better)", exam->left / 60, exam->left % 60);

    mark(&m[1], judgment, exam->spare);
    snprintf(m[1].what, sizeof m[1].what, "Beat Ifrit with %d:%02d left (less is better)", exam->spare / 60, exam->spare % 60);

    mark(&m[2], attack, exam->beaten);
    if (exam->beaten >= 25 && exam->beaten < 75) {
        m[2].worth += exam->beaten;
    }
    snprintf(m[2].what, sizeof m[2].what, "%d %s defeated (GF kills don't count)", exam->beaten, exam->beaten == 1 ? "enemy" : "enemies");

    mark(&m[3], spirit, exam->fled);
    if (exam->fled >= 5 && exam->fled < 10) {
        m[3].worth = -10 * exam->fled;
    }
    snprintf(m[3].what, sizeof m[3].what, exam->fled == 0   ? "Never ran from a battle"
                                          : exam->fled == 1 ? "Ran from 1 battle (fewer is better)"
                                                            : "Ran from %d battles (fewer is better)", exam->fled);

    mark(&m[4], attitude, exam->deducted);
    if (exam->deducted >= 25) {
        m[4].worth = (signed char)(-2 * exam->deducted); /* the script keeps it in a byte */
    }
    if (exam->deducted == 0) {
        snprintf(m[4].what, sizeof m[4].what, "Perfect conduct");
    } else if (rest < 0) { /* not from this exam */
        snprintf(m[4].what, sizeof m[4].what, "Lost %d", exam->deducted);
    } else {
        const int several = (spent > 0) + (cliff > 0) + (rest > 0) > 1; /* the longer words fit the window only one at a time */
        snprintf(m[4].what, sizeof m[4].what, "Lost %d: %s%s%s%s%s", exam->deducted,
                 !spent ? "" : several ? "the pub" : "hid in the pub", spent && cliff ? ", " : "",
                 !cliff ? "" : several ? "the cliff" : "jumped off the cliff", (spent || cliff) && rest ? ", " : "",
                 !rest        ? ""
                 : rest < 10  ? "chatting"
                 : several    ? "chatting or the dog"
                              : "chatting, or leaving the dog behind");
    }

    report->start = report->total = START;
    for (i = 0; i < PORT_EXAM_MARKS; i++) {
        report->total = clamp(report->total + m[order[i]].worth, LOWEST, 3100);
    }
    report->robot = (exam->flags & PORT_EXAM_ROBOT) && !(exam->flags & PORT_EXAM_PUB) ? 150 : 0;
    report->gunblade = exam->flags & PORT_EXAM_GUNBLADE ? -100 : 0;
    report->total = clamp(report->total + report->robot, LOWEST, 3100);
    report->total = clamp(report->total + report->gunblade, LOWEST, HIGHEST);
}

/* --- what is kept ---------------------------------------------------------------------------------- */

#define KEPT 8
#define FILE_NAME "exam.txt"
#define NEW_NAME "exam.new"
#define WORDS ((int)(sizeof(PortExam) / sizeof(int)))

static PortExam kept[KEPT]; /* the last one seen first */
static int nkept, looked;
static char text[KEPT * WORDS * 12 + 8];

/* A fixture's exam isn't the player's. */
static int has_file(void) {
    return port_scenario.kind == PORT_SCENARIO_NONE;
}

static int read_file(const char *name) {
    char line[WORDS * 12 + 8];
    FILE *f = fopen(name, "r");
    int whole = 0;
    if (!f) {
        return 0;
    }
    nkept = 0;
    while (!whole && fgets(line, sizeof line, f)) {
        PortExam *e = &kept[nkept];
        whole = port_strncmp(line, "end", 3) == 0;
        if (nkept < KEPT && sscanf(line, "%d %d %d %d %d %d %d %d", &e->left, &e->spare, &e->beaten, &e->fled, &e->deducted, &e->flags,
                                   &e->seconds, &e->steps) == WORDS) {
            nkept++;
        }
    }
    fclose(f);
    nkept = whole ? nkept : 0;
    return whole;
}

static void look(void) {
    if (!looked && has_file() && !read_file(FILE_NAME)) {
        read_file(NEW_NAME);
    }
    looked = 1;
}

/* On the worker. */
static void write_it(void *arg) {
    (void)arg;
    if (port_file_put(NEW_NAME, text, port_strlen(text)) != 0) {
        port_log("exam: can't write %s\n", NEW_NAME);
        return;
    }
    remove(FILE_NAME);
    if (rename(NEW_NAME, FILE_NAME) != 0) {
        port_log("exam: can't rename %s\n", NEW_NAME); /* it is found there too */
    }
}

/* How two exams compare: -1 for different ones. One and the same can be seen again later. */
static int same_marks(const PortExam *a, const PortExam *b) {
    return a->left == b->left && a->spare == b->spare && a->beaten == b->beaten && a->fled == b->fled && a->deducted == b->deducted &&
           a->flags == b->flags;
}

/* Whether that exam can be in this save's past: these two go into every save and never change again, and time only goes on. */
static int before(const PortExam *old, const PortExam *now) {
    return old->spare == now->spare && old->flags == now->flags && old->seconds <= now->seconds && old->steps <= now->steps;
}

static void keep(const PortExam *exam) {
    PortExam first = *exam;
    int i, n;
    for (i = 0; i < nkept && !(same_marks(&kept[i], exam) && before(&kept[i], exam)); i++) {
    }
    if (i == 0 && nkept) {
        return;
    }
    if (i < nkept) {
        first = kept[i]; /* from when it was */
    } else {
        nkept += nkept < KEPT;
        i = nkept - 1;
    }
    for (; i > 0; i--) {
        kept[i] = kept[i - 1];
    }
    kept[0] = first;
    port_log("exam: %d s left, %d s to spare, %d beaten, %d fled, %d deducted, flags %d\n", first.left, first.spare, first.beaten, first.fled,
             first.deducted, first.flags);
    if (!has_file()) {
        return;
    }
    plat_async_wait(PORT_WORKER_SAVE);
    for (i = n = 0; i < nkept; i++) {
        const PortExam *e = &kept[i];
        n += snprintf(text + n, sizeof text - n, "%d %d %d %d %d %d %d %d\n", e->left, e->spare, e->beaten, e->fled, e->deducted, e->flags,
                      e->seconds, e->steps);
    }
    snprintf(text + n, sizeof text - n, "end\n");
    if (!plat_async(PORT_WORKER_SAVE, write_it, NULL)) {
        write_it(NULL);
    }
}

/* The scripts' variable 256 says how far the story is. */
#define RESULT 145 /* the day of the exam's result, before and after it */
#define BALL 155   /* the result is given */
#define TIMBER 245 /* soon after that, the first room uses some of the values for something else */

int port_exam_past(PortExam *exam, int story) {
    int i;
    if (!port_exam_on || !port_touch_on || story < RESULT) {
        return 0;
    }
    look();
    if (story >= BALL && story < TIMBER) {
        keep(exam);
        return 1;
    }
    for (i = 0; i < nkept; i++) {
        if (before(&kept[i], exam) && (story >= BALL || same_marks(&kept[i], exam))) {
            *exam = kept[i];
            return 1;
        }
    }
    return 0;
}

static int given; /* the result has been shown in this room, */
static int had;   /* and this since the story came to that day */

int port_exam_awaited(int story) {
    had = had && story == RESULT;
    return port_exam_on && port_touch_on && story == RESULT && !had;
}

/* --- the lower screen ------------------------------------------------------------------------------- */

#define RESULT_ROOM 223
#define HALF_SECOND 15 /* pictures */

static int coming;
static PortExam current; /* what the report is about */

/* For tests: what the report says, or 0 without one. */
int port_exam_told(const int **words) {
    static int told[2 * PORT_EXAM_MARKS + 3];
    PortExamReport last;
    int i;
    port_exam_marks(&current, &last);
    for (i = 0; i < PORT_EXAM_MARKS; i++) {
        told[2 * i] = last.marks[i].points;
        told[2 * i + 1] = last.marks[i].worth;
    }
    told[2 * i] = last.robot;
    told[2 * i + 1] = last.gunblade;
    told[2 * i + 2] = last.total;
    *words = told;
    return port_report_shows() ? 2 * PORT_EXAM_MARKS + 3 : 0;
}

int port_report_there(void) {
    return port_bottom.report;
}

int port_report_shows(void) {
    return port_bottom.report && !port_bottom.log;
}

void port_report_open(const PortExam *exam) {
    current = *exam;
    if (!port_bottom.report) {
        port_bottom.report = 1;
        port_layer_again(PORT_LAYER_STILL);
        plat_bottom_changed();
    }
}

void port_report_close(void) {
    if (port_bottom.report) {
        port_bottom.report = 0;
        port_map_again(); /* it was drawn over */
        plat_bottom_changed();
    }
}

void port_exam_room(int room) {
    if (room != RESULT_ROOM) {
        coming = 0;
        port_report_close();
    }
}

/* It comes half a second after the game's own result, when that is open and its room has faded in, stays while that is read, and goes when the
 * room changes, or on Back. */
int port_exam_field(int room, int result, int no_room, const PortExam *exam) {
    if (room == RESULT_ROOM && result && !given) {
        given = had = 1;
        if (port_exam_on && port_touch_on) {
            look();
            keep(exam);
            coming = HALF_SECOND;
        }
    }
    given = given && room == RESULT_ROOM;
    if (coming && --coming == 0) {
        port_field_left(0);
        port_report_open(exam);
        return PORT_EXAM_NEW;
    }
    if (!port_bottom.report) {
        return PORT_EXAM_NONE;
    }
    if (room != RESULT_ROOM || no_room || port_touch_back() || !port_exam_on) {
        port_report_close();
        return PORT_EXAM_NONE;
    }
    return port_map_lost() ? PORT_EXAM_NEW : PORT_EXAM_SHOWS;
}
