/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The lower screen while the game runs (port/runtime/touch.c, docs/touch-ui-research.md): the port's own buttons at
 * the foot, and above them the game's menu when it is open, or a battle's windows. While the player walks, the room's map has all of
 * it.
 * PSY-Z draws those (Psyz_3dsSetLowerScreen, Psyz_3dsShowLayer). The log and the statistics are written to memory all
 * the time, and copied to the screen while they are open (log_buttons in touch.c).
 */
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* PSY-Z's s32 and u32 are other types than libctru's. */
#define s32 psyz_s32
#define u32 psyz_u32
#include <psyz/video.h>
#undef s32
#undef u32

#include "../runtime.h"
#include "ctr.h"

#define STRIP_H (PORT_BOTTOM_H - PORT_BOTTOM_STRIP)
#define RGB(r, g, b) ((r) | (g) << 5 | (b) << 10) /* the PS1's 15 bits */

static u16 *log_pixels; /* the screen as the console draws it: columns, each from the bottom up */
static u16 strip[STRIP_H][PORT_BOTTOM_W];
static u16 *page_pixels; /* the same, for ctr_bottom_page */
static int page_shows;
static PortBottom drawn;

static void fill(int x, int y, int w, int h, u16 colour) {
    int i, j;
    for (j = y; j < y + h; j++) {
        for (i = x; i < x + w; i++) {
            strip[j][i] = colour;
        }
    }
}

/* The letters of libctru's console, 8 by 8, size times as large. */
static void write_text(int x, int y, const char *text, int size, u16 colour) {
    const u8 *font = consoleGetDefault()->font.gfx;
    int i, j;
    for (; *text; text++, x += 8 * size) {
        for (j = 0; j < 8 * size; j++) {
            for (i = 0; i < 8 * size; i++) {
                if (font[(u8)*text * 8 + j / size] & 0x80 >> i / size) {
                    strip[y + j][x + i] = colour;
                }
            }
        }
    }
}

/* A button as the game has drawn it, or, before its first menu, a plain one. */
static void draw_button(int button, const char *text, int size) {
    const int pressed = port_bottom.pressed == button;
    const u16 *drawn_strip = port_bottom_strip(button);
    int j, width, x = port_bottom_button_x(button, &width);
    if (drawn_strip) {
        for (j = 0; j < STRIP_H; j++) {
            memcpy(&strip[j][x], &drawn_strip[j * PORT_STRIP_W + x], width * sizeof **strip);
        }
        return;
    }
    fill(x, 1, width, STRIP_H - 2, RGB(20, 20, 20));
    fill(x + 1, 2, width - 2, STRIP_H - 4, pressed ? RGB(20, 20, 20) : RGB(7, 7, 8));
    write_text(x + (width - 8 * size * (int)strlen(text)) / 2, STRIP_H / 2 - 4 * size, text, size,
               pressed ? RGB(0, 0, 0) : RGB(28, 28, 28));
}

static void draw_said(void) {
    int j, x, width;
    const u16 *text = port_bottom_said(&x, &width);
    for (j = 0; text && j < STRIP_H; j++) {
        memcpy(&strip[j][x], &text[j * PORT_STRIP_W + x], width * sizeof **strip);
    }
}

/* An arrow to the left or the right, on a button like the others, in the colours of the game's letters: white or
 * yellow, with a dark edge below. */
static void draw_arrow(int button) {
    const u16 colour = port_bottom.pressed == button ? RGB(30, 30, 4) : RGB(28, 28, 28);
    int i, edge, width, x = port_bottom_button_x(button, &width);
    draw_button(button, "", 1);
    for (edge = 1; edge >= 0; edge--) {
        for (i = 0; i < 6; i++) {
            fill(x + width / 2 + (button == PORT_BUTTON_L ? i - 3 : 2 - i) + edge, STRIP_H / 2 - 1 - i + edge, 1, 2 * i + 2,
                 edge ? RGB(4, 4, 4) : colour);
        }
    }
}

static void draw_strip(void) {
    memset(strip, 0, sizeof strip);
    if (port_report_shows()) {
        draw_button(PORT_BUTTON_BACK, "Back", 2);
        return;
    }
    if (port_battle_shows()) {
        if (port_bottom.back) {
            draw_button(PORT_BUTTON_BACK, "Back", 2);
        }
        if (port_bottom.pages) {
            draw_arrow(PORT_BUTTON_L);
            draw_arrow(PORT_BUTTON_R);
        }
        if (port_bottom.escape) {
            draw_button(PORT_BUTTON_ESCAPE, "Escape", 1);
        }
    }
    if (port_bottom.menu && !port_bottom.log && !port_bottom.results) {
        draw_button(PORT_BUTTON_BACK, "Back", 2);
        if (port_bottom.sides) {
            draw_arrow(PORT_BUTTON_L);
            draw_arrow(PORT_BUTTON_R);
        }
        if (port_button_shows(PORT_BUTTON_REMOVE)) {
            draw_button(PORT_BUTTON_REMOVE, "Remove", 1);
        }
        if (port_button_shows(PORT_BUTTON_INFO)) {
            draw_button(PORT_BUTTON_INFO, "Info", 1);
        }
        if (port_button_shows(PORT_BUTTON_REPORT)) {
            draw_button(PORT_BUTTON_REPORT, "Report", 1);
        }
        if (port_button_shows(PORT_BUTTON_SETS)) {
            draw_button(PORT_BUTTON_SETS, "Sets", 1);
        }
        if (port_button_shows(PORT_BUTTON_EXTRAS)) {
            draw_button(PORT_BUTTON_EXTRAS, "Extras", 1);
        }
        if (port_bottom.rules) {
            draw_button(PORT_BUTTON_RULES, "Rules", 2);
        }
        if (port_bottom.place) {
            draw_button(PORT_BUTTON_PLACE, "Place", 1);
        }
    }
    if (port_title_shows() && port_bottom.asks) {
        draw_button(PORT_BUTTON_BACK, "Back", 2);
    }
    draw_said();
    if (port_bottom.log) {
        draw_button(PORT_BUTTON_CLOSE, "Close", 1);
    }
}

/* The log's picture, with the strip in its place, to the buffer that isn't on the screen. */
static void show_log(void) {
    u16 *to = (u16 *)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);
    int x, y;
    memcpy(to, page_shows ? page_pixels : log_pixels, PORT_BOTTOM_W * PORT_BOTTOM_H * sizeof *to);
    for (x = 0; x < PORT_BOTTOM_W; x++) {
        for (y = 0; y < STRIP_H; y++) {
            u16 c = strip[y][x];
            to[x * PORT_BOTTOM_H + STRIP_H - 1 - y] = (u16)((c & 31) << 11 | (c >> 5 & 31) << 6 | (c >> 10 & 31));
        }
    }
    svcFlushProcessDataCache(CUR_PROCESS_HANDLE, (u32)to, PORT_BOTTOM_W * PORT_BOTTOM_H * sizeof *to);
    gfxScreenSwapBuffers(GFX_BOTTOM, false);
}

static void write_line(int y, const char *text, int size, u16 colour) {
    const u8 *font = consoleGetDefault()->font.gfx;
    int x = 8, i, j;
    for (; *text && x + 8 * size <= PORT_BOTTOM_W; text++, x += 8 * size) {
        for (j = 0; j < 8 * size; j++) {
            for (i = 0; i < 8 * size; i++) {
                if (font[(u8)*text * 8 + j / size] & 0x80 >> i / size) {
                    page_pixels[(x + i) * PORT_BOTTOM_H + PORT_BOTTOM_H - 1 - y - j] = colour;
                }
            }
        }
    }
}

/* Libctru's 16 bits have red at the top. */
void ctr_bottom_page(const char *text) {
    char line[40];
    int y = 10;
    if (!log_pixels || (!page_pixels && !(page_pixels = malloc(PORT_BOTTOM_W * PORT_BOTTOM_H * sizeof *page_pixels)))) {
        return;
    }
    memset(page_pixels, 0, PORT_BOTTOM_W * PORT_BOTTOM_H * sizeof *page_pixels);
    while (*text && y < PORT_BOTTOM_STRIP - 8) {
        const char *end = strchr(text, '\n');
        const size_t n = end ? (size_t)(end - text) : strlen(text);
        const int title = y == 10, bad = *text == '!';
        snprintf(line, sizeof line, "%.*s", (int)n - bad, text + bad);
        write_line(y, line, title ? 2 : 1, bad ? 0xFB2C : title ? 0xFFE0 : 0xFFFF);
        y += title ? 28 : 13;
        text += n + (end != NULL);
    }
    page_shows = 1;
    port_bottom.log = 1;
}

void plat_bottom_changed(void) {
    int layer;
    if (!log_pixels || memcmp(&drawn, &port_bottom, sizeof drawn) == 0) {
        return;
    }
    drawn = port_bottom;
    draw_strip();
    if (port_bottom.cards) {
        Psyz_3dsSetLowerArea(0, -PORT_CARDS_ABOVE, PORT_BOTTOM_W, PORT_BOTTOM_STRIP + PORT_CARDS_ABOVE);
    } else {
        Psyz_3dsSetLowerArea(0, 0, PORT_BOTTOM_W, PORT_BOTTOM_STRIP);
    }
    Psyz_3dsLoadPanel(0, PORT_BOTTOM_STRIP, PORT_BOTTOM_W, STRIP_H, strip[0]);
    Psyz_3dsSetLowerScreen(port_bottom.log    ? PSYZ_3DS_LOWER_LOG
                           : port_bottom.menu && !port_bottom.report ? PSYZ_3DS_LOWER_DISPLAY
                                              : PSYZ_3DS_LOWER_PANEL);
    for (layer = 0; layer < PORT_LAYER_UPPER; layer++) {
        Psyz_3dsShowLayer(layer, port_layer_shows(layer), 0, 0);
    }
    Psyz_3dsHoldUpperScreen(port_bottom.still);
    Psyz_3dsShowLayerAbove(port_bottom.above ? PORT_LAYER_UPPER : -1, 0, (240 - PORT_UPPER_H) / 2);
}

int plat_layer_begin(int layer, const void *from, const void *to) {
    if (!log_pixels) {
        return -1;
    }
    if (layer == PORT_LAYER_BETWEEN && port_wide_between()) {
        return Psyz_3dsBeginLayerWide(layer, PORT_BETWEEN_W, PORT_BETWEEN_H);
    }
    return layer == PORT_LAYER_BETWEEN ? Psyz_3dsBeginLayerOnce(layer) : Psyz_3dsBeginLayer(layer, from, to);
}

void plat_layer_end(void) {
    Psyz_3dsEndLayer();
}

void plat_layer_drew(void *list) {
    (void)list; /* it has all of the layer's lines */
}

void plat_layer_again(int layer) {
    Psyz_3dsRedrawLayer(layer);
}

int plat_layer_there(void) {
    return log_pixels != NULL;
}

unsigned char *plat_lower_picture(void) {
    return NULL; /* it is on the screen */
}

/* The picture between two of a battle's is in a layer. */
void ctr_bottom_between(void) {
    if (log_pixels) {
        Psyz_3dsShowLayerInstead(port_smooth_shows() ? PORT_LAYER_BETWEEN : -1);
    }
}

void plat_sides(int inner, int outer, int cut) {
    if (cut) {
        Psyz_3dsCutSides();
    }
    if (Psyz_3dsSetSides(inner, outer) != 0) {
        port_sides_on = 0;
    }
}

void plat_upper_area(int *x, int *y, int *w, int *h) {
    const PsyzRect area = Psyz_3dsUpperArea();
    *x = area.sx;
    *y = area.sy;
    *w = area.ex - area.sx;
    *h = area.ey - area.sy;
}

int plat_upper_seen(PortUpper *out) {
    Psyz3dsUpper p;
    const int result = Psyz_3dsSeeUpper(&p);
    out->x = p.x;
    out->y = p.y;
    out->most = p.most;
    out->mean = p.mean;
    out->sides = p.sides;
    out->hidden = p.hidden;
    out->next_x = p.next_x;
    out->next_y = p.next_y;
    out->vertices = p.vertices;
    out->calls = p.calls;
    out->flushes = p.flushes;
    out->commands = p.commands;
    out->pixels = p.pixels;
    return result;
}

void plat_upper_hide(void) {
    Psyz_3dsHideUpper();
}

int plat_upper_memory_black(void) {
    return Psyz_3dsIsDisplayBlack();
}

void plat_upper_lose(int how) {
    Psyz_3dsLoseUpper(how);
}

/* A scripted run is behind at every vblank, and goes on as it did, to be the same each time. */
int plat_present_now(void) {
    if (port_script_repeats() || !log_pixels) {
        return -1;
    }
    Psyz_3dsShowLayerInstead(-1);
    Psyz_3dsPresentNow();
    return 0;
}

int plat_present_later(int layer, unsigned int vblank) {
    return Psyz_3dsPresentLater(layer, vblank);
}

int plat_forget_later(void) {
    return Psyz_3dsForgetLater();
}

int plat_between_x(void) {
    return 0;
}

unsigned char *plat_between_picture(int *w, int *h) {
    (void)w;
    (void)h;
    return NULL; /* and this */
}

unsigned char *plat_upper_picture(void) {
    return NULL; /* so is this */
}

void plat_upper_model(int x, int y, int w, int h, const unsigned short *pixels) {
    Psyz_3dsDrawAbove(x, y + (240 - PORT_UPPER_H) / 2, w, h, pixels);
}

unsigned short *plat_upper_card(void) {
    static u16 *pixels;
    if (!pixels && log_pixels) {
        pixels = malloc(PORT_UPPER_CARD * PORT_UPPER_CARD * sizeof *pixels);
    }
    return pixels;
}

void plat_upper_card_drawn(void) {
    Psyz_3dsDrawUpper((400 - PORT_UPPER_CARD) / 2, (240 - PORT_UPPER_CARD) / 2, PORT_UPPER_CARD, PORT_UPPER_CARD, plat_upper_card());
}

void ctr_bottom_start(void) {
    if (!port_touch_on) {
        return;
    }
    log_pixels = calloc(PORT_BOTTOM_W * PORT_BOTTOM_H, sizeof *log_pixels);
    if (!log_pixels || Psyz_3dsSetLowerScreen(PSYZ_3DS_LOWER_PANEL) != 0) {
        port_log("no memory for the menu on the lower screen\n");
        port_touch_on = 0;
        return;
    }
    Psyz_3dsSetLogBuffer(log_pixels);
    port_bottom.pressed = -1;
    drawn.pressed = -2; /* nothing is drawn yet */
    plat_bottom_changed();
}

void ctr_bottom_vsync(void) {
    static unsigned int times, since = 4;
    int held;
    touchPosition at;
    if (!log_pixels) {
        return;
    }
    hidTouchRead(&at);
    held = (hidKeysHeld() & KEY_TOUCH) != 0;
    /* A stylus that is down when the console comes back from the HOME Menu has touched something there. */
    if (ctr_rest_times() != times) {
        times = ctr_rest_times();
        since = 0;
    }
    since += since < 3 || !held;
    port_touch_vsync(held && since > 3, at.px, at.py);
    plat_bottom_changed();
    page_shows = page_shows && port_bottom.log;
    if (port_bottom.log) {
        show_log();
    }
}

int ctr_log_rows(void) {
    return log_pixels ? PORT_BOTTOM_STRIP / 8 : PORT_BOTTOM_H / 8;
}

void ctr_bottom_log_only(void) {
    if (!log_pixels) {
        return;
    }
    page_shows = 0;
    Psyz_3dsSetLowerScreen(PSYZ_3DS_LOWER_LOG);
    memset(strip, 0, sizeof strip);
    svcSleepThread(50000000); /* the picture that the GPU may still have */
    show_log();
}
