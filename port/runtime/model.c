/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * A character as a battle shows them, with their weapon, on the upper screen while a menu is on the lower one
 * (port/include/port_model.h). The battle's own code and models aren't in memory in a menu, and the video memory has the menu's
 * pictures, so this reads the two files from the disc into memory of its own, poses the model as the battle does, and draws
 * it itself into a picture of 15 bits. Nothing of the game's is written.
 *
 * What is done as in the battle's code, by its functions in src/battle/: which files these are (func_800B9BF8, func_800B9F34,
 * func_800BA2D0 and func_800BA640), the steps of an animation (func_800BCA3C), the bones (func_800BC420), and the polygons with
 * their order (func_800BB3F8). Corners have fractions of a pixel here, so that a model that is turned slowly doesn't shake.
 *
 * That a menu shows the battle's model with its weapon, read by the port itself and on the disc's worker, is after ff9-3ds's
 * port/game/model_view.c (https://github.com/maurizi/ff9-3ds, commit c7566b9). FF8's files are others, so none of its code is here.
 */
#include <math.h>
#include <stdlib.h>

#include "runtime.h"

#define CHARACTERS 11
#define ZELL 1 /* he and Kiros have the weapon on their own body: its file has a second part for that */
#define EDEA 7 /* she has none, and a file of another kind */
#define KIROS 9

/* --- the files ------------------------------------------------------------------------------------- */

/* Where the battle's overlay has the sector and the size of each of its files, and for each character a list of the numbers of
 * their bodies and one of their weapons (D_800E19BC, D_800E3E24 and D_800E3E50). */
#define FILES_AT 0x800E19BCu
#define BODIES_AT 0x800E3E24u
#define WEAPONS_AT 0x800E3E50u
#define LISTS_AT 0x800E3DACu /* the lists themselves, up to the pointers to them */
#define LARGEST 0x40000

typedef struct {
    uint32_t lba, size;
} Place;

static Place body_places[CHARACTERS][2], weapon_places[CHARACTERS][8];
static int places_disc; /* the disc that they are of, 0 before they are read, or -1 when it doesn't have them */

/* The last files, so that going back to a character reads nothing. */
#define KEPT 14
typedef struct {
    uint32_t lba, size, sectors, there; /* there: the sectors that have been read, all of them in the end */
    unsigned char *data;
    unsigned age;
} File;
static File files[KEPT];
static unsigned clock_now;

static uint32_t half(const unsigned char *p) {
    return p[0] | (uint32_t)p[1] << 8;
}

static int32_t signed_half(const unsigned char *p) {
    return (int16_t)half(p);
}

static uint32_t word(const unsigned char *p) {
    return half(p) | half(p + 2) << 16;
}

static int read_places(void) {
    const PsxOverlay *battle = psx_overlay_by_name("battle");
    unsigned char lists[WEAPONS_AT + 4 * CHARACTERS - LISTS_AT], entry[8];
    int c, i, weapons;
    if (places_disc == port_disc_number()) {
        return 1;
    }
    if (places_disc == -port_disc_number()) {
        return 0;
    }
    port_zero(body_places, sizeof body_places);
    port_zero(weapon_places, sizeof weapon_places);
    for (i = 0; i < KEPT; i++) { /* they are from another disc */
        free(files[i].data);
        port_zero(&files[i], sizeof files[i]);
    }
    places_disc = -port_disc_number();
    if (!port_overlay_part(battle, LISTS_AT, lists, sizeof lists)) {
        port_log("model: no lists of files in the battle's overlay\n");
        return 0;
    }
    for (c = 0; c < CHARACTERS; c++) {
        for (weapons = 0; weapons < 2; weapons++) {
            /* Each list ends where the next one begins: the bodies, then the weapons, then the next character's. */
            const uint32_t at = word(&lists[(weapons ? WEAPONS_AT : BODIES_AT) - LISTS_AT + 4 * c]);
            const uint32_t own_end = weapons || c == EDEA ? 0 : word(&lists[WEAPONS_AT - LISTS_AT + 4 * c]);
            const uint32_t end = own_end ? own_end : c < CHARACTERS - 1 ? word(&lists[BODIES_AT - LISTS_AT + 4 * (c + 1)]) : BODIES_AT;
            for (i = 0; at >= LISTS_AT && end <= BODIES_AT && i < (weapons ? 8 : 2) && at + 2 * i < end; i++) {
                const uint32_t number = half(&lists[at - LISTS_AT + 2 * i]);
                Place *p = weapons ? &weapon_places[c][i] : &body_places[c][i];
                if (number && port_overlay_part(battle, FILES_AT + 8 * number, entry, sizeof entry)) {
                    p->lba = word(entry);
                    p->size = word(entry + 4) <= LARGEST ? word(entry + 4) : 0;
                }
            }
        }
    }
    places_disc = port_disc_number();
    return 1;
}

/* The file, or NULL while some of it is still to be read: the disc's worker brings a piece for each picture. */
static File *file_of(const Place *place) {
    File *f = &files[0];
    int i;
    for (i = 0; i < KEPT; i++) {
        if (files[i].data && files[i].lba == place->lba) {
            f = &files[i];
            break;
        }
        if (files[i].age < f->age) {
            f = &files[i];
        }
    }
    if (i == KEPT) {
        free(f->data);
        port_zero(f, sizeof *f);
        f->sectors = (place->size + PORT_SECTOR - 1) / PORT_SECTOR;
        f->data = malloc(f->sectors * PORT_SECTOR);
        if (!f->data) {
            return NULL;
        }
        f->lba = place->lba;
        f->size = place->size;
    }
    f->age = ++clock_now;
    if (f->there < f->sectors) {
        f->there += port_disc_aside(f->lba + f->there, f->sectors - f->there, f->data + f->there * PORT_SECTOR);
    }
    return f->there == f->sectors ? f : NULL;
}

/* A file starts with how many parts it has, and where each is. The last one ends where the file does. */
static uint32_t part_of(const File *f, uint32_t i, uint32_t needs) {
    const uint32_t count = f->size >= 4 ? word(f->data) : 0;
    const uint32_t at = i < count && count < 16 ? word(f->data + 4 + 4 * i) : 0;
    return at >= 4 + 4 * count && at < f->size && needs <= f->size - at ? at : 0;
}

/* --- the model ------------------------------------------------------------------------------------- */

#define BONES 64
#define POINTS 1024
#define POLYGONS 1600

typedef struct {
    float m[3][3], t[3];
} Pose;

/* A skeleton with its animation. The body and the weapon have one each, which go through the same steps. */
typedef struct {
    const File *file;
    uint32_t bones_at, steps_at; /* the bones, and the animation's steps, a stream of bits */
    int count, steps, step;
    uint32_t bit;
    int32_t place[3];
    int16_t angle[BONES][3], grown[BONES][3];
    int grows; /* this step has a size for each bone */
    Pose pose[BONES];
} Skeleton;

typedef struct {
    const unsigned char *texels, *colours;
    int x, y, w, h; /* where the polygons expect it, in a page of 256 by 256 */
    unsigned short palette[256];
} Texture;

typedef struct {
    const File *file;
    uint32_t at;
    const Skeleton *bones;
    const Texture *textures;
    int texture_count;
} Mesh;

static struct {
    int character, variant, weapon, whole;
    Skeleton skeletons[2];
    Texture body[2], held[2];
    Mesh meshes[2];
    int mesh_count, skeleton_count;
    int brightness;
} model = {.character = -1};

/* --- its animation --------------------------------------------------------------------------------- */

static int32_t take_bits(Skeleton *s, int count) {
    const uint32_t at = s->steps_at + (s->bit >> 3);
    uint32_t bits;
    if (at + 3 > s->file->size) {
        return 0;
    }
    bits = (half(s->file->data + at) | (uint32_t)s->file->data[at + 2] << 16) >> (s->bit & 7);
    s->bit += (uint32_t)count;
    return (int32_t)(bits << (32 - count)) >> (32 - count);
}

static int32_t take_place(Skeleton *s) {
    static const unsigned char sizes[4] = {3, 6, 9, 16};
    return take_bits(s, sizes[take_bits(s, 2) & 3]);
}

static int32_t take_angle(Skeleton *s) {
    static const unsigned char sizes[4] = {3, 6, 8, 12};
    return take_bits(s, 1) ? take_bits(s, sizes[take_bits(s, 2) & 3]) : 0;
}

static int16_t take_growth(Skeleton *s) {
    return (int16_t)((take_bits(s, 1) ? take_bits(s, 16) : 0) + 0x400);
}

/* The next step of the animation. Each is the difference to the one before, and the first the one to nothing. */
static void next_step(Skeleton *s) {
    int i, j;
    if (s->step == 0 || s->step >= s->steps) {
        s->step = 0;
        s->bit = 8;
        port_zero(s->place, sizeof s->place);
        port_zero(s->angle, sizeof s->angle);
    }
    s->step++;
    for (j = 0; j < 3; j++) {
        s->place[j] = (int16_t)(s->place[j] + take_place(s));
    }
    s->grows = take_bits(s, 1) & 1;
    for (i = 0; i < s->count; i++) {
        for (j = 0; j < 3; j++) {
            s->angle[i][j] = (int16_t)(s->angle[i][j] + take_angle(s));
        }
        for (j = 0; s->grows && j < 3; j++) {
            s->grown[i][j] = take_growth(s);
        }
    }
}

/* Ry * Rx * Rz, as RotMatrixYXZ has it. */
static void turn_matrix(float m[3][3], const int16_t *angle) {
    const float to_radians = 3.14159265f / 2048.0f;
    const float sx = sinf(angle[0] * to_radians), cx = cosf(angle[0] * to_radians);
    const float sy = sinf(angle[1] * to_radians), cy = cosf(angle[1] * to_radians);
    const float sz = sinf(angle[2] * to_radians), cz = cosf(angle[2] * to_radians);
    m[0][0] = cy * cz + sy * sx * sz;
    m[0][1] = sy * sx * cz - cy * sz;
    m[0][2] = sy * cx;
    m[1][0] = cx * sz;
    m[1][1] = cx * cz;
    m[1][2] = -sx;
    m[2][0] = cy * sx * sz - sy * cz;
    m[2][1] = sy * sz + cy * sx * cz;
    m[2][2] = cy * cx;
}

static void multiply(float out[3][3], const float a[3][3], const float b[3][3]) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j];
        }
    }
}

/* Where each bone is. A bone lies along its own z axis, and the next one begins at its end. */
static void pose_bones(Skeleton *s) {
    const unsigned char *head = s->file->data + s->bones_at;
    const float size = (float)signed_half(head + 2) / 4096.0f;
    float own[3][3], bare[BONES][3][3], grown[BONES][3];
    int i, j, k;
    for (i = 0; i < s->count; i++) {
        const unsigned char *bone = head + 16 + 48 * i;
        const int parent = signed_half(bone);
        Pose *p = &s->pose[i];
        turn_matrix(own, s->angle[i]);
        if (parent < 0 || parent >= i) {
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 3; k++) {
                    bare[i][j][k] = own[j][k] * size;
                }
                p->t[j] = (float)s->place[j] * size * 16.0f;
                grown[i][j] = 1.0f;
            }
        } else {
            const Pose *from = &s->pose[parent];
            const float length = (float)signed_half(bone - 48 * (i - parent) + 2);
            multiply(bare[i], bare[parent], own);
            for (j = 0; j < 3; j++) {
                p->t[j] = from->t[j] + from->m[j][2] * length;
                grown[i][j] = grown[parent][j];
            }
        }
        for (k = 0; k < 3; k++) {
            grown[i][k] *= s->grows ? (float)s->grown[i][k] / 1024.0f : 1.0f;
            for (j = 0; j < 3; j++) {
                p->m[j][k] = bare[i][j][k] * grown[i][k];
            }
        }
    }
}

/* --- drawing --------------------------------------------------------------------------------------- */

typedef struct {
    float x, y, depth;
} Point;

typedef struct {
    float x, y, u, v;
} Corner;

static unsigned short *canvas; /* rows of width; 0 is where nothing is drawn */
static int canvas_x, canvas_y, canvas_w, canvas_h; /* only the part of the picture that the model is in, so that less is copied */

/* The window behind the model, as the game draws it: a grey that gets lighter from left to right, and then stays so. What is
 * see-through mixes with that where nothing else is behind it. Only Edea's veil is. */
static unsigned window_at(int x) {
    const int grey = (x < 56 ? 9 * 56 + 3 * x : 12 * 56) * model.brightness / (56 * 0x1000);
    return (unsigned)(grey | grey << 5 | grey << 10);
}

static void blend(unsigned short *to, unsigned colour, int x) {
    const unsigned under = *to ? *to : window_at(x);
    unsigned r = (under & 31) + (colour & 31), g = (under >> 5 & 31) + (colour >> 5 & 31), b = (under >> 10 & 31) + (colour >> 10 & 31);
    r = r > 31 ? 31 : r;
    g = g > 31 ? 31 : g;
    b = b > 31 ? 31 : b;
    *to = (unsigned short)(0x8000 | r | g << 5 | b << 10);
}

/* The texture doesn't follow the perspective, as on the PS1. */
static void draw_triangle(const Corner *a, const Corner *b, const Corner *c, const Texture *t, int glows) {
    const Corner *swap;
    float across, dudx, dvdx, dudy, dvdy;
    int y, last;
    if (b->y < a->y) {
        swap = a, a = b, b = swap;
    }
    if (c->y < a->y) {
        swap = a, a = c, c = swap;
    }
    if (c->y < b->y) {
        swap = b, b = c, c = swap;
    }
    across = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (across > -0.0001f && across < 0.0001f) {
        return;
    }
    dudx = ((b->u - a->u) * (c->y - a->y) - (c->u - a->u) * (b->y - a->y)) / across;
    dvdx = ((b->v - a->v) * (c->y - a->y) - (c->v - a->v) * (b->y - a->y)) / across;
    dudy = ((c->u - a->u) * (b->x - a->x) - (b->u - a->u) * (c->x - a->x)) / across;
    dvdy = ((c->v - a->v) * (b->x - a->x) - (b->v - a->v) * (c->x - a->x)) / across;
    y = a->y <= 0.5f ? 0 : (int)(a->y + 0.4999f);
    last = c->y >= (float)canvas_h ? canvas_h - 1 : (int)(c->y + 0.4999f) - 1;
    for (; y <= last; y++) {
        const float at = (float)y + 0.5f, down = at - a->y;
        const float side = a->x + (c->x - a->x) * down / (c->y - a->y);
        const float other = at < b->y ? a->x + (b->x - a->x) * down / (b->y - a->y) : b->x + (c->x - b->x) * (at - b->y) / (c->y - b->y);
        const float left = side < other ? side : other, right = side < other ? other : side;
        int x = left <= 0.5f ? 0 : (int)(left + 0.4999f);
        const int end = right >= (float)canvas_w ? canvas_w : (int)(right + 0.4999f);
        unsigned short *to = canvas + y * canvas_w;
        const float from = (float)x + 0.5f - a->x;
        /* 16 bits of fraction, and a little more, so that rounding doesn't reach the texel before */
        int32_t u = (int32_t)((a->u + dudx * from + dudy * down) * 65536.0f) + 512;
        int32_t v = (int32_t)((a->v + dvdx * from + dvdy * down) * 65536.0f) + 512;
        const int32_t du = (int32_t)(dudx * 65536.0f), dv = (int32_t)(dvdx * 65536.0f);
        for (; x < end; x++, u += du, v += dv) {
            const int tu = u >> 16, tv = v >> 16;
            if ((unsigned)tu < (unsigned)t->w && (unsigned)tv < (unsigned)t->h) {
                const unsigned colour = t->palette[t->texels[tv * t->w + tu]];
                if (colour) {
                    if (glows && colour & 0x8000) {
                        blend(&to[x], colour, canvas_x + x);
                    } else {
                        to[x] = (unsigned short)(colour | 0x8000);
                    }
                }
            }
        }
    }
}

/* What the battle's camera is to a member of the party, but nearer: the view goes along z, and y is down. */
#define CAMERA_H 1024.0f
#define TALL 1250.0f /* so much of the battle's world fills the picture from top to bottom, or more for who needs more room */
#define FLOOR 15.0f  /* their feet are there, */
#define BELOW 12.0f  /* so many pixels above the picture's lower edge */
#define EDGE 6.0f

typedef struct {
    float turned[3][3];
    float middle, far;     /* how high the camera is, and how far away */
    float centre_x, centre_y;
} View;

static struct {
    Point points[POINTS];
    struct {
        const unsigned char *at;
        const Mesh *mesh;
        const Point *points;
        short next, quad;
    } polygons[POLYGONS];
    int count;
} drawing;
#define ORDERS 1024
static short orders[ORDERS]; /* the battle's ordering table: the last polygon with each depth, which is drawn first */

static int place_points(const Mesh *m, const View *view, int first, uint32_t *polygons_at) {
    const unsigned char *data = m->file->data;
    const uint32_t size = m->file->size;
    uint32_t at = m->at + 2;
    int groups = signed_half(data + m->at), points = first, i, j, k;
    while (groups-- > 0) {
        const Skeleton *s = m->bones;
        int bone, count;
        float whole[3][3], t[3];
        if (at + 4 > size) {
            return -1;
        }
        bone = signed_half(data + at);
        count = signed_half(data + at + 2);
        at += 4;
        if (bone < 0 || bone >= s->count || count < 0 || count > POINTS - points || at + 6 * (uint32_t)count > size) {
            return -1;
        }
        multiply(whole, view->turned, s->pose[bone].m);
        for (j = 0; j < 3; j++) {
            const float *p = s->pose[bone].t;
            t[j] = view->turned[j][0] * p[0] + view->turned[j][1] * (p[1] - view->middle) + view->turned[j][2] * p[2];
        }
        t[2] += view->far;
        for (i = 0; i < count; i++, points++, at += 6) {
            float in[3], out[3];
            for (k = 0; k < 3; k++) {
                in[k] = (float)signed_half(data + at + 2 * k);
            }
            for (j = 0; j < 3; j++) {
                out[j] = whole[j][0] * in[0] + whole[j][1] * in[1] + whole[j][2] * in[2] + t[j];
            }
            if (out[2] < 1.0f) {
                out[2] = 1.0f;
            }
            drawing.points[points].x = view->centre_x + out[0] * CAMERA_H / out[2];
            drawing.points[points].y = view->centre_y + out[1] * CAMERA_H / out[2];
            drawing.points[points].depth = out[2];
        }
    }
    *polygons_at = (at + 3) & ~3u;
    return points;
}

/* Triangles are 16 bytes and quads 20: the corners' numbers, then the texture's. The first number has the four bits that move the
 * polygon in the battle's order, for what lies on a face, such as the eyes. */
static void sort_polygons(const Mesh *m, uint32_t at, const Point *points, int count) {
    const unsigned char *data = m->file->data;
    int kind, i, j;
    uint32_t p = at + 12;
    if (p > m->file->size) {
        return;
    }
    for (kind = 0; kind < 2; kind++) {
        const int corners = 3 + kind, polygons = signed_half(data + at + 2 * kind);
        const uint32_t size = kind ? 20 : 16;
        for (i = 0; i < polygons && p + size <= m->file->size && drawing.count < POLYGONS; i++, p += size) {
            const Point *c[4];
            float depth = 0, turns;
            int order;
            for (j = 0; j < corners; j++) {
                const int n = (int)half(data + p + 2 * j) & 0xFFF;
                if (n >= count) {
                    return;
                }
                c[j] = &points[n];
                depth += c[j]->depth;
            }
            turns = (c[1]->x - c[0]->x) * (c[2]->y - c[0]->y) - (c[2]->x - c[0]->x) * (c[1]->y - c[0]->y);
            if (turns <= 0) {
                continue;
            }
            order = (int)(depth / (float)(16 * corners)) + (int)(half(data + p) >> 12) - 8;
            order = order < 0 ? 0 : order >= ORDERS ? ORDERS - 1 : order;
            drawing.polygons[drawing.count].at = data + p;
            drawing.polygons[drawing.count].mesh = m;
            drawing.polygons[drawing.count].points = points;
            drawing.polygons[drawing.count].quad = (short)kind;
            drawing.polygons[drawing.count].next = orders[order];
            orders[order] = (short)drawing.count++;
        }
    }
}

static void draw_polygon(int number) {
    const unsigned char *p = drawing.polygons[number].at;
    const Mesh *m = drawing.polygons[number].mesh;
    const int quad = drawing.polygons[number].quad;
    const int palette = (int)(half(p + 10) >> 6) - 0xE0;
    const int glows = (half(p + 14) >> 9) != 0;
    const unsigned char *uv[4];
    const Texture *t;
    Corner c[4];
    int i;
    if (palette < 0 || palette >= m->texture_count) {
        return;
    }
    t = &m->textures[palette];
    uv[0] = p + 8;
    uv[1] = p + 12;
    uv[2] = quad ? p + 16 : p + 6;
    uv[3] = p + 18;
    for (i = 0; i < 3 + quad; i++) {
        const Point *at = &drawing.polygons[number].points[half(p + 2 * i) & 0xFFF];
        c[i].x = at->x;
        c[i].y = at->y;
        c[i].u = (float)(uv[i][0] - t->x);
        c[i].v = (float)((uv[i][1] & 0x7F) - t->y);
    }
    draw_triangle(&c[0], &c[1], &c[2], t, glows);
    if (quad) {
        draw_triangle(&c[1], &c[2], &c[3], t, glows);
    }
}

/* How far the model ever reaches in its animation: the point furthest to each side, all the way around, and the highest one, not turned,
 * from the middle of the floor. */
#define SIDES 16
static float reach[SIDES + 1][3];

static void measure_step(float *furthest) {
    static const int16_t straight[3];
    static float along[SIDES][2];
    View view;
    int i, j, points = 0;
    uint32_t polygons;
    if (along[0][0] == 0) {
        for (i = 0; i < SIDES; i++) {
            along[i][0] = cosf((float)i * 6.2831853f / SIDES);
            along[i][1] = sinf((float)i * 6.2831853f / SIDES);
        }
    }
    turn_matrix(view.turned, straight);
    view.middle = FLOOR;
    view.centre_x = view.centre_y = 0;
    view.far = 0x10000;
    for (i = 0; i < model.mesh_count && points >= 0; i++) {
        const int first = points;
        points = place_points(&model.meshes[i], &view, points, &polygons);
        for (j = first; j < points; j++) {
            const Point *p = &drawing.points[j];
            const float x = p->x * p->depth / CAMERA_H, y = p->y * p->depth / CAMERA_H, z = p->depth - view.far;
            int side;
            for (side = 0; side <= SIDES; side++) {
                const float far = side < SIDES ? x * along[side][0] + z * along[side][1] : -y;
                if (far > furthest[side]) {
                    furthest[side] = far;
                    reach[side][0] = x;
                    reach[side][1] = y;
                    reach[side][2] = z;
                }
            }
        }
    }
}

/* The camera goes a little to the side, or away, when a weapon or a veil would not be in the picture. That depends on how the model is turned,
 * and not on the step of its animation, or the picture would shake. */
static void look_at_model(View *view, int w, int h) {
    const float room = (float)w - 2 * EDGE, above = (float)h - BELOW - EDGE;
    float left = 0, right = 0, top, more;
    int i, again;
    view->far = CAMERA_H * TALL / (float)h;
    for (again = 0; again < 3; again++) {
        left = right = top = 0;
        for (i = 0; i <= SIDES; i++) {
            const float *p = reach[i], z = view->turned[2][0] * p[0] + view->turned[2][2] * p[2];
            const float x = (view->turned[0][0] * p[0] + view->turned[0][2] * p[2]) * CAMERA_H / (view->far + z);
            const float y = p[1] * CAMERA_H / (view->far + z);
            top = y < top ? y : top;
            left = x < left ? x : left;
            right = x > right ? x : right;
        }
        more = (right - left) / room > -top / above ? (right - left) / room : -top / above;
        if (more <= 1) {
            break;
        }
        view->far *= more;
    }
    view->middle = FLOOR; /* the camera is as high as that, but looks straight ahead */
    view->centre_x = (float)w / 2;
    view->centre_y = (float)h - BELOW;
    if (view->centre_x + left < EDGE) {
        view->centre_x = EDGE - left;
    } else if (view->centre_x + right > (float)w - EDGE) {
        view->centre_x = (float)w - EDGE - right;
    }
}

/* The part of a picture w by h that all the points are in. */
static void find_canvas(int w, int h, int points) {
    float left = (float)w, top = (float)h, right = 0, bottom = 0;
    int i;
    for (i = 0; i < points; i++) {
        const Point *p = &drawing.points[i];
        left = p->x < left ? p->x : left;
        right = p->x > right ? p->x : right;
        top = p->y < top ? p->y : top;
        bottom = p->y > bottom ? p->y : bottom;
    }
    canvas_x = left > 0 ? (int)left : 0;
    canvas_y = top > 0 ? (int)top : 0;
    canvas_w = (right < (float)w ? (int)right + 1 : w) - canvas_x;
    canvas_h = (bottom < (float)h ? (int)bottom + 1 : h) - canvas_y;
    for (i = 0; i < points; i++) {
        drawing.points[i].x -= (float)canvas_x;
        drawing.points[i].y -= (float)canvas_y;
    }
}

/* Returns 0 when nothing is in the picture. */
static int draw_model(unsigned short *pixels, int w, int h, int turned) {
    const int16_t angle[3] = {0, (int16_t)turned, 0};
    uint32_t polygons_at[sizeof model.meshes / sizeof *model.meshes];
    int first[sizeof model.meshes / sizeof *model.meshes + 1] = {0};
    View view;
    int i, count;
    turn_matrix(view.turned, angle);
    look_at_model(&view, w, h);
    for (count = 0; count < model.mesh_count; count++) {
        first[count + 1] = place_points(&model.meshes[count], &view, first[count], &polygons_at[count]);
        if (first[count + 1] < 0) {
            break;
        }
    }
    find_canvas(w, h, first[count]);
    if (canvas_w <= 0 || canvas_h <= 0) {
        return 0;
    }
    canvas = pixels;
    port_zero(pixels, (size_t)(canvas_w * canvas_h) * sizeof *pixels);
    for (i = 0; i < ORDERS; i++) {
        orders[i] = -1;
    }
    drawing.count = 0;
    for (i = 0; i < count; i++) {
        sort_polygons(&model.meshes[i], polygons_at[i], &drawing.points[first[i]], first[i + 1] - first[i]);
    }
    for (i = ORDERS - 1; i >= 0; i--) {
        int p;
        for (p = orders[i]; p >= 0; p = drawing.polygons[p].next) {
            draw_polygon(p);
        }
    }
    return 1;
}

/* --- showing it ------------------------------------------------------------------------------------ */

/* Which parts a file has for what: a body's TIMs are its sixth, Edea's ninth, a weapon's seventh, and Zell's and Kiros's weapons' fifth. */
static int load_textures(Texture *to, const File *f, int part) {
    const uint32_t base = part_of(f, (uint32_t)part, 8);
    uint32_t at = base ? base + word(f->data + base + 4) : 0;
    int i, count = base ? (int)word(f->data + base) : 0;
    count = count > 2 ? 2 : count;
    for (i = 0; i < count; i++) {
        uint32_t image;
        if (at + 20 + 512 > f->size || word(f->data + at) != 0x10 || word(f->data + at + 4) != 9 || half(f->data + at + 16) != 256) {
            return 0;
        }
        to[i].colours = f->data + at + 20;
        image = at + 8 + word(f->data + at + 8);
        if (image + 12 > f->size) {
            return 0;
        }
        to[i].x = (int)(half(f->data + image + 4) & 0x3F) * 2;
        to[i].y = (int)half(f->data + image + 6) & 0x7F;
        to[i].w = (int)half(f->data + image + 8) * 2;
        to[i].h = (int)half(f->data + image + 10);
        to[i].texels = f->data + image + 12;
        if ((uint32_t)(to[i].w * to[i].h) > f->size - image - 12) {
            return 0;
        }
        at = image + word(f->data + image);
    }
    return count;
}

static int load_skeleton(Skeleton *s, const File *f) {
    const uint32_t bones = part_of(f, 0, 16), steps = part_of(f, 2, 8);
    s->file = f;
    s->bones_at = bones;
    s->count = bones ? f->data[bones] : 0;
    if (!steps || !s->count || s->count > BONES || bones + 16 + 48 * (uint32_t)s->count > f->size || steps + word(f->data + steps + 4) >= f->size) {
        return 0;
    }
    s->steps_at = steps + word(f->data + steps + 4); /* the first animation is how they stand and wait */
    s->steps = f->data[s->steps_at];
    s->step = 0;
    return s->steps > 0;
}

static void add_mesh(const File *f, uint32_t at, const Skeleton *s, const Texture *t, int count) {
    Mesh *m = &model.meshes[model.mesh_count++];
    m->file = f;
    m->at = at;
    m->bones = s;
    m->textures = t;
    m->texture_count = count;
}

/* Returns 1 when it is whole, 0 while something is still to be read, and -1 when there is no such model. */
static int load_model(int character, int variant, int weapon) {
    const int own_body = character == ZELL || character == KIROS;
    const File *body, *held = NULL;
    const Place *body_place, *held_place;
    uint32_t mesh;
    int count;
    if (character < 0 || character >= CHARACTERS || !read_places()) {
        return -1;
    }
    body_place = &body_places[character][variant == 1 && body_places[character][1].size ? 1 : 0];
    held_place = &weapon_places[character][weapon & 7];
    if (!body_place->size) {
        return -1;
    }
    body = file_of(body_place);
    if (!body) {
        return 0;
    }
    if (character != EDEA && held_place->size) {
        held = file_of(held_place);
        if (!held) {
            return 0;
        }
    }
    model.mesh_count = model.skeleton_count = 0;
    port_zero(model.body, sizeof model.body); /* they point into files that may be gone */
    port_zero(model.held, sizeof model.held);
    count = load_textures(model.body, body, character == EDEA ? 8 : 5);
    mesh = part_of(body, 1, 8);
    if (!count || !mesh || word(body->data + mesh + 4) >= body->size - mesh || !load_skeleton(&model.skeletons[0], body)) {
        return -1;
    }
    model.skeleton_count = 1;
    add_mesh(body, mesh + word(body->data + mesh + 4), &model.skeletons[0], model.body, count);
    if (held && own_body) {
        mesh = part_of(held, 0, 16);
        count = load_textures(model.held, held, 4);
        if (mesh && count) {
            add_mesh(held, mesh + 8, &model.skeletons[0], model.held, count);
        }
    } else if (held) {
        mesh = part_of(held, 1, 8);
        count = load_textures(model.held, held, 6);
        if (mesh && count && word(held->data + mesh + 4) < held->size - mesh && load_skeleton(&model.skeletons[1], held)) {
            model.skeleton_count = 2;
            add_mesh(held, mesh + word(held->data + mesh + 4), &model.skeletons[1], model.held, count);
        }
    }
    return 1;
}

static void set_palettes(Texture *t, int brightness) {
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; t[i].colours && j < 256; j++) {
            const unsigned colour = half(t[i].colours + 2 * j);
            unsigned lit = 0;
            int k;
            for (k = 0; k < 15; k += 5) {
                lit |= (unsigned)((int)(colour >> k & 31) * brightness >> 12) << k;
            }
            t[i].palette[j] = (unsigned short)(colour ? lit | (colour & 0x8000) | (lit ? 0 : 0x8000) : 0);
        }
    }
}

/* The body goes round its steps, and the weapon begins again with it. */
static void step_model(void) {
    if (model.skeletons[0].step >= model.skeletons[0].steps) {
        model.skeletons[0].step = model.skeletons[1].step = 0;
    }
    next_step(&model.skeletons[0]);
    if (model.skeleton_count > 1 && model.skeletons[1].step < model.skeletons[1].steps) {
        next_step(&model.skeletons[1]);
    }
}

static void pose_model(void) {
    int i;
    for (i = 0; i < model.skeleton_count; i++) {
        pose_bones(&model.skeletons[i]);
    }
}

/* Once around for its size, at a few of its steps, and then to where it is to begin. */
#define MEASURED 5
static void begin_model(int step) {
    float furthest[SIDES + 1] = {0};
    const int apart = model.skeletons[0].steps / MEASURED + 1;
    port_zero(reach, sizeof reach);
    do {
        step_model();
        if (model.skeletons[0].step % apart == 1 % apart) {
            pose_model();
            measure_step(furthest);
        }
    } while (model.skeletons[0].step < model.skeletons[0].steps);
    do {
        step_model();
    } while (model.skeletons[0].step < step);
    pose_model();
}

#define STEP_VBLANKS 4 /* a battle shows 15 pictures a second */
#define START_ANGLE 350 /* from here every weapon shows well */

static int turned = START_ANGLE, turned_drawn;
static unsigned int stepped_at, asked_at;
static int step_kept; /* where the animation was with the weapon before */

void port_model_turn(int by) {
    turned = (turned + by) & 0xFFF;
}

int port_model_turned(void) {
    return turned;
}

int port_model_step(void) {
    return model.whole > 0 ? model.skeletons[0].step : 0;
}

static int shown, shown_age; /* the picture is there, and nobody has asked for it for so many pictures */

void port_model_frame(void) {
    if (shown && ++shown_age > 2) {
        shown = 0;
        plat_upper_model(0, 0, 0, 0, NULL);
    }
}

int port_model_show(int character, int variant, int weapon, int x, int y, int w, int h, int brightness) {
    static unsigned short *pixels;
    const unsigned int now = port_touch_vblanks;
    int new_picture = 0;
    shown_age = 0;
    if (character != model.character || variant != model.variant || weapon != model.weapon) {
        if (character != model.character) { /* another weapon takes the place of the one before once it is read */
            turned = START_ANGLE;
            shown = step_kept = 0;
            plat_upper_model(0, 0, 0, 0, NULL);
        } else if (model.whole > 0) {
            step_kept = model.skeletons[0].step;
        }
        model.character = character;
        model.variant = variant;
        model.weapon = weapon;
        model.whole = 0;
        asked_at = now;
    }
    if (model.whole == 0) {
        model.whole = load_model(character, variant, weapon);
        if (model.whole > 0) {
            model.brightness = -1;
            begin_model(step_kept);
            stepped_at = now;
            port_log("model: character %d with weapon %d, %u vblanks after it was asked for\n", character, weapon, now - asked_at);
        } else if (model.whole < 0) {
            port_log("model: character %d has none for weapon %d\n", character, weapon);
        }
        return model.whole < 0 ? -1 : 0; /* it is drawn for the next picture, which spreads the work */
    }
    if (!pixels) {
        pixels = malloc(PORT_MODEL_W * PORT_MODEL_H * sizeof *pixels);
    }
    if (model.whole <= 0 || !pixels || w > PORT_MODEL_W || h > PORT_MODEL_H) {
        return model.whole < 0 ? -1 : 0;
    }
    if (brightness != model.brightness) {
        set_palettes(model.body, brightness);
        set_palettes(model.held, brightness);
        model.brightness = brightness;
        new_picture = 1;
    }
    if (now - stepped_at >= STEP_VBLANKS) {
        stepped_at = now - stepped_at < 2 * STEP_VBLANKS ? stepped_at + STEP_VBLANKS : now;
        step_model();
        pose_model();
        new_picture = 1;
    }
    if (new_picture || turned != turned_drawn || !shown) {
        turned_drawn = turned;
        if (draw_model(pixels, w, h, turned)) {
            plat_upper_model(x + canvas_x, y + canvas_y, canvas_w, canvas_h, pixels);
            shown = 1;
        }
    }
    return 1;
}
