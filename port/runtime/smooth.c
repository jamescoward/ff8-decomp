/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Smoother battles: a picture between each two of the game's (port/README.md, "Smoother battles").
 *
 * The battle draws a picture 15 times a second and shows it when the next one is done. So when picture 2 has just been
 * drawn, picture 1 goes on the screen for four vblanks, and there is time to draw what lies between the two and to show it
 * for the last two of them. Nothing is shown later than before.
 *
 * All that is solid, the stage and the fighters among it, goes through the battle's func_800BB1B4, with a matrix for each
 * joint. port_smooth.h calls that function once more, with matrices half-way between those of the last picture and this
 * one's. The packets go to memory of the port's own, so the game's stays as it is without this.
 *
 * What else is in the picture is taken from the game's own list. It stays 15 times a second, but it moves with the camera:
 * the GTE tells how far away each point was that it has put on the screen (port_smooth_catch), and that is enough to say
 * where the camera between the two sees it.
 */
#include <libetc.h>
#include <libgpu.h>
#include <math.h>
#include <psyz/gte.h>
#include <stdlib.h>

#include "runtime.h"

int port_smooth_on, port_smooth_catches;

#define OT_LEN 4386     /* BATTLE_OT_LEN in bc_object14.c */
#define OT_ROOM 64      /* a model's packets can land a few entries beside its part of the table */
#define PACKETS 0x24000 /* as many bytes as the battle has for a picture's */
#define JOINTS 1536
#define MODELS 96
#define FIGHTERS 7
#define END 0xFFFFFF
#define COS_CUT 0.94f /* 20 degrees */
#define FAR 1500
#define PUFF 600.0f  /* how far one of many goes from one picture to the next, at most */
#define LEAP 900.0f /* and a fighter, unless it was as fast before */
#define POINTS 4096 /* a power of two */
#define CELL 16 /* pixels */
#define BESIDE 48 /* pixels: as far as points are kept outside of the PS1's picture, at each side */
#define ABOVE 16
#define CELLS_X ((PORT_BETWEEN_W + 2 * BESIDE) / CELL)
#define CELLS_Y ((PORT_BETWEEN_H + 2 * ABOVE + CELL - 1) / CELL)
#define SMALL 128 /* pixels: what is larger may be a flash or a fade over the whole picture */

typedef struct {
    float m[3][3], t[3];
} Affine;

typedef struct {
    const void *skeleton, *parts;
    float went; /* from the picture before */
    int taken; /* a model of the next picture has been found to be this one */
    int first, count;
    uint32_t from, to;     /* the game's packets */
    int again;             /* it was drawn again, */
    uint32_t mine, my_end; /* into this memory of ours */
} Model;

/* A point that the GTE has put on the screen. */
typedef struct {
    uint32_t xy;
    int z; /* 0: there is none */
} Point;

typedef struct {
    int there;
    int between; /* there is a picture between the one before and this: the camera didn't jump */
    int still;   /* the camera hasn't moved at all */
    MATRIX view;
    int h, ofx, ofy;
    float went;
    Affine from_last, from_now, view_between; /* the first two from each picture's view to the one between */
    float between_h, between_x, between_y;
    int models, joints;
    Model model[MODELS];
    MATRIX joint[JOINTS];
    uint32_t used; /* where the next packet goes */
    uint32_t ot[OT_LEN + 2 * OT_ROOM];
    uint32_t packets[PACKETS / 4];
    int caught;
    Point point[POINTS];
    short cell[CELLS_Y][CELLS_X]; /* the last point there, or -1 */
    int along; /* they go along with the camera, and don't stay where they are in the world */
    struct {
        int there;
        int at[3];
        uint32_t from, to;
        float shift[3]; /* what the picture between has to add, in its view */
    } shadow[FIGHTERS];
    const uint32_t *table; /* the game's */
    int x, y;              /* of its drawing area */
    int shake_x, shake_y;  /* some effects move the whole picture by so much */
    int dither;            /* whether the game has the GPU dither it */
} Picture;

static Picture pictures[2];
static Picture *now = &pictures[0], *last = &pictures[1];
static const MATRIX *camera; /* the game's */
static int due;   /* the last picture's list is there, and what is between hasn't been drawn yet */
static int ready; /* it has */
static unsigned int flipped, shown, period = 4; /* shown: when the game's picture first went to the screen after that */
static int is_shown;
static int at_once; /* the game's picture went to the screen as soon as it was its turn */
static int later;   /* the picture between is drawn, and shows by itself */
static uint32_t projection[3]; /* the GTE's before a model is drawn again: its middle and how far away the screen is */
static int rest; /* so many pictures go without: the game was behind */
#define REST 30 /* 2 seconds: going back and forth every now and then looks worse than either */
#define SOON 16
static int calm = SOON; /* so many pictures ago it was behind before that: one that is late alone is only something being loaded */
#define TOLD_EVERY 150 /* pictures: 10 seconds */
/* What the battle draws over its picture at each vblank, but for the windows that are on the lower screen: a hand at a target. */
static struct {
    uint32_t words[1024];
    int used;
    int seen;  /* there is something to see among it, and not only settings */
    int timed; /* it is a move that is timed, or the pause */
} over;
static struct Told {
    unsigned int pictures, between, cuts, refused, late, slow, models, again; /* slow: it came, but after its time */
    unsigned int worst, us; /* what the second drawing took in one picture at most, and in all of them */
} told;
static const struct Told nothing;
static unsigned int took, off; /* this picture's, and how many pictures went by without any of this */
uint32_t Psyz_OsNowUs(void);

/* --- matrices -------------------------------------------------------------------------------------- */

static void load(Affine *to, const MATRIX *from) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            to->m[i][j] = from->m[i][j] * (1.0f / 4096);
        }
        to->t[i] = (float)from->t[i];
    }
}

static void store(MATRIX *to, const Affine *from) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            to->m[i][j] = (short)lrintf(from->m[i][j] * 4096);
        }
        to->t[i] = lrintf(from->t[i]);
    }
}

static void multiply(Affine *to, const Affine *a, const Affine *b) {
    Affine r;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            r.m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j];
        }
        r.t[i] = a->m[i][0] * b->t[0] + a->m[i][1] * b->t[1] + a->m[i][2] * b->t[2] + a->t[i];
    }
    *to = r;
}

/* The game's views are a little off from only turning and moving, by up to half a percent, so this doesn't rely on that. */
static void invert(Affine *to, const Affine *a) {
    float size = 0;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            const int i1 = (i + 1) % 3, i2 = (i + 2) % 3, j1 = (j + 1) % 3, j2 = (j + 2) % 3;
            to->m[j][i] = a->m[i1][j1] * a->m[i2][j2] - a->m[i1][j2] * a->m[i2][j1];
        }
    }
    for (i = 0; i < 3; i++) {
        size += a->m[0][i] * to->m[i][0];
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            to->m[i][j] /= size != 0 ? size : 1;
        }
    }
    for (i = 0; i < 3; i++) {
        to->t[i] = -(to->m[i][0] * a->t[0] + to->m[i][1] * a->t[1] + to->m[i][2] * a->t[2]);
    }
}

static float dot(const float *a, const float *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static int unit(float *v) {
    const float size = sqrtf(dot(v, v));
    int i;
    for (i = 0; i < 3; i++) {
        v[i] /= size > 0 ? size : 1;
    }
    return size > 0.1f;
}

/* The view half-way: the camera's place is in the middle, and its axes are the two views' together. */
static int half_way(Picture *p, const Affine *a, const Affine *b) {
    Affine from_a, from_b, view;
    float eye[3], side;
    int i, j;
    invert(&from_a, a);
    invert(&from_b, b);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            view.m[i][j] = a->m[i][j] + b->m[i][j];
        }
        eye[i] = (from_a.t[i] + from_b.t[i]) / 2;
    }
    if (!unit(view.m[2])) {
        return 0;
    }
    side = dot(view.m[0], view.m[2]);
    for (i = 0; i < 3; i++) {
        view.m[0][i] -= side * view.m[2][i];
    }
    if (!unit(view.m[0])) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        const int j2 = (i + 1) % 3, k = (i + 2) % 3;
        view.m[1][i] = view.m[2][j2] * view.m[0][k] - view.m[2][k] * view.m[0][j2];
    }
    for (i = 0; i < 3; i++) {
        const float size = (sqrtf(dot(a->m[i], a->m[i])) + sqrtf(dot(b->m[i], b->m[i]))) / 2;
        for (j = 0; j < 3; j++) {
            view.m[i][j] *= size;
        }
        view.t[i] = -dot(view.m[i], eye);
    }
    multiply(&p->from_last, &view, &from_a);
    multiply(&p->from_now, &view, &from_b);
    p->view_between = view;
    return 1;
}

/* --- what the game draws ---------------------------------------------------------------------------- */

/* How far the camera turned, as a cosine, and how far it went. */
static void camera_step(const Affine *a, const Affine *b, float *turned, float *went) {
    Affine from_a, from_b;
    float d[3], trace = 0;
    int i;
    invert(&from_a, a);
    invert(&from_b, b);
    for (i = 0; i < 3; i++) {
        d[i] = from_b.t[i] - from_a.t[i];
        trace += dot(a->m[i], b->m[i]);
    }
    *turned = (trace - 1) / 2;
    *went = sqrtf(dot(d, d));
}

static int same_view(const MATRIX *a, const MATRIX *b) {
    int i;
    for (i = 0; i < (int)(sizeof *a / 4); i++) {
        if (((const uint32_t *)a)[i] != ((const uint32_t *)b)[i]) {
            return 0;
        }
    }
    return 1;
}

static void begin_picture(const MATRIX *view) {
    Affine a, b;
    float turned, went;
    int i;
    now->there = 1;
    now->between = now->still = 0;
    now->went = FAR;
    now->view = *view;
    now->h = (int)Psyz_GteCtrlRead(26) & 0xFFFF;
    now->ofx = (int)Psyz_GteCtrlRead(24);
    now->ofy = (int)Psyz_GteCtrlRead(25);
    now->models = now->joints = 0;
    now->used = 0;
    for (i = 0; i < FIGHTERS; i++) {
        now->shadow[i].there = 0;
    }
    calm += calm < SOON;
    if (rest > 0) {
        rest--;
        return;
    }
    if (!last->there) {
        return;
    }
    load(&a, &last->view);
    load(&b, view);
    camera_step(&a, &b, &turned, &went);
    now->went = went;
    /* The battle's camera turns by 8 degrees from one picture to the next at most, and a cut by 30 at least. What only goes
     * somewhere else is a cut when it goes far, and much faster than before. */
    if (turned < COS_CUT || (went > FAR && went > 3 * last->went) || now->h * 4 > last->h * 5 || last->h * 4 > now->h * 5 ||
        !half_way(now, &a, &b)) {
        told.cuts++;
        return;
    }
    now->between = 1;
    now->still = same_view(view, &last->view) && now->h == last->h && now->ofx == last->ofx && now->ofy == last->ofy;
    now->between_h = (float)(last->h + now->h) / 2;
    now->between_x = (float)(last->ofx + now->ofx) / 2 / 65536;
    now->between_y = (float)(last->ofy + now->ofy) / 2 / 65536;
    for (i = 0; i < OT_LEN + 2 * OT_ROOM; i++) {
        now->ot[i] = END;
    }
    if (now->caught) {
        for (i = 0; i < POINTS; i++) {
            now->point[i].z = 0;
        }
        now->caught = 0;
    }
    now->along = 0;
    for (i = 0; i < CELLS_X * CELLS_Y; i++) {
        now->cell[i / CELLS_X][i % CELLS_X] = -1;
    }
    port_smooth_catches = !now->still;
}

/* What was drawn from the same data in the last picture. Puffs of dust are many of one kind, which come and go: then it is
 * the nearest, and none that is far away. */
static Model *find_before(Model *model) {
    Model *best = NULL;
    float least = 0;
    int i, j, many = 0;
    Affine b;
    load(&b, &now->joint[model->first]);
    multiply(&b, &now->from_now, &b);
    for (i = 0; i < now->models; i++) {
        many += &now->model[i] != model && now->model[i].skeleton == model->skeleton && now->model[i].parts == model->parts;
    }
    for (i = 0; i < last->models; i++) {
        Model *m = &last->model[i];
        Affine a;
        float away = 0, seen = 0;
        if (m->skeleton != model->skeleton || m->parts != model->parts || m->count != model->count) {
            continue;
        }
        many += best != NULL || m->taken;
        if (m->taken) {
            continue;
        }
        load(&a, &last->joint[m->first]);
        multiply(&a, &now->from_last, &a);
        for (j = 0; j < 3; j++) {
            const float along = (float)(last->joint[m->first].t[j] - now->joint[model->first].t[j]);
            away += (a.t[j] - b.t[j]) * (a.t[j] - b.t[j]);
            seen += along * along;
        }
        away = seen < away ? seen : away; /* what goes along with the camera isn't far away */
        if (!best || away < least) {
            best = m;
            least = away;
        }
    }
    if (!best) {
        return NULL;
    }
    model->went = sqrtf(least);
    if (many ? model->went > PUFF : model->went > LEAP && model->went > 3 * best->went) {
        return NULL;
    }
    best->taken = 1;
    return best;
}

/* Whether the GTE projects as for the whole picture. */
static int usual_projection(void) {
    return (int)Psyz_GteCtrlRead(24) == now->ofx && (int)Psyz_GteCtrlRead(25) == now->ofy &&
           ((int)Psyz_GteCtrlRead(26) & 0xFFFF) == now->h;
}

/* Whether the camera is the one that this picture began with. An effect can have one of its own for as long as it lasts, which it
 * puts there before it draws anything. */
static int usual_camera(void) {
    if (same_view(camera, &now->view)) {
        return 1;
    }
    if (now->models || now->caught) {
        return 0;
    }
    begin_picture(camera);
    return 1;
}

int port_smooth_model(const PortSmoothCall *call, PortSmoothAgain *again) {
    Model *model, *before;
    MATRIX *kept;
    int i;
    char *joint = call->joints;
    again->began = Psyz_OsNowUs();
    again->index = -1;
    again->ot = NULL;
    if (!now->there || call->count == 0 || now->models == MODELS || now->joints + call->count > JOINTS ||
        !usual_camera()) {
        return 0;
    }
    model = &now->model[now->models];
    model->skeleton = call->skeleton;
    model->parts = call->parts;
    model->taken = 0;
    model->went = 0;
    model->first = now->joints;
    model->count = call->count;
    model->from = model->to = model->mine = model->my_end = 0;
    model->again = 0;
    kept = &now->joint[model->first];
    for (i = 0; i < call->count; i++) {
        kept[i] = *(const MATRIX *)(joint + i * call->stride);
    }
    again->index = now->models++;
    now->joints += call->count;
    told.models++;
    again->catches = port_smooth_catches;
    port_smooth_catches = 0;
    if (!now->between || call->entry < 0 || call->entry >= OT_LEN || now->used + 0x800 > sizeof now->packets) {
        return 0;
    }
    before = find_before(model);
    if (now->still && (!before || port_memcmp(kept, &last->joint[before->first], (size_t)call->count * sizeof *kept) == 0)) {
        return 0; /* the game's own packets are what we would get */
    }
    for (i = 0; i < call->count; i++) {
        Affine a, b;
        load(&b, &kept[i]);
        multiply(&b, &now->from_now, &b);
        if (before) {
            int j, k;
            load(&a, &last->joint[before->first + i]);
            multiply(&a, &now->from_last, &a);
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 3; k++) {
                    b.m[j][k] = (a.m[j][k] + b.m[j][k]) / 2;
                }
                b.t[j] = (a.t[j] + b.t[j]) / 2;
            }
        }
        store((MATRIX *)(joint + i * call->stride), &b);
    }
    for (i = 0; i < 3; i++) {
        projection[i] = Psyz_GteCtrlRead(24 + i);
    }
    if (usual_projection()) { /* some effects have one of their own, which nothing is known about before this picture */
        Psyz_GteCtrlWrite(24, (uint32_t)((last->ofx + now->ofx) / 2));
        Psyz_GteCtrlWrite(25, (uint32_t)((last->ofy + now->ofy) / 2));
        Psyz_GteCtrlWrite(26, (uint32_t)(last->h + now->h) / 2);
    }
    model->mine = now->used;
    again->ot = &now->ot[OT_ROOM + call->entry];
    again->packets = (char *)now->packets + now->used;
    again->end = (char *)now->packets + sizeof now->packets;
    told.again++;
    return 1;
}

void port_smooth_model_done(const PortSmoothCall *call, const PortSmoothAgain *again, void *end) {
    Model *model = &now->model[again->index];
    char *joint = call->joints;
    int i;
    now->used = (uint32_t)((char *)end - (char *)now->packets);
    model->my_end = now->used;
    for (i = 0; i < model->count; i++) {
        *(MATRIX *)(joint + i * call->stride) = now->joint[model->first + i];
    }
    for (i = 0; i < 3; i++) {
        Psyz_GteCtrlWrite(24 + (unsigned int)i, projection[i]);
    }
    took += Psyz_OsNowUs() - again->began;
}

void port_smooth_model_drawn(const PortSmoothAgain *again, const void *from, const void *to) {
    if (again->index >= 0) {
        Model *model = &now->model[again->index];
        port_smooth_catches = again->catches;
        /* Nothing of it in the picture between is right too: it can be hidden there. */
        model->from = (uint32_t)(uintptr_t)from & END;
        model->to = (uint32_t)(uintptr_t)to & END;
        model->again = again->ot != NULL;
    }
}

int port_smooth_shadow_begin(void) {
    const int before = port_smooth_catches;
    port_smooth_catches = now->there && now->between; /* the fighter may walk while the camera is still */
    return before;
}

void port_smooth_shadow(int fighter, const int *at, const void *from, const void *to, int catches) {
    float away = 0, d[3];
    int i;
    port_smooth_catches = catches;
    if (!now->there || fighter < 0 || fighter >= FIGHTERS || now->shadow[fighter].there) {
        return;
    }
    now->shadow[fighter].there = 1;
    now->shadow[fighter].from = (uint32_t)(uintptr_t)from & END;
    now->shadow[fighter].to = (uint32_t)(uintptr_t)to & END;
    for (i = 0; i < 3; i++) {
        now->shadow[fighter].at[i] = at[i];
        d[i] = (float)(last->shadow[fighter].at[i] - at[i]) / 2;
        away += 4 * d[i] * d[i];
    }
    for (i = 0; i < 3; i++) {
        now->shadow[fighter].shift[i] =
            now->between && last->shadow[fighter].there && away < LEAP * LEAP ? dot(now->view_between.m[i], d) : 0;
    }
}

/* Whether points are kept there: in the PS1's picture, and beside it when more than that is shown. */
static int in_cells(int x, int y) {
    const int beside = port_wide_on ? BESIDE : 0, above = port_wide_on ? ABOVE : 0;
    return x >= -beside && x < PORT_BETWEEN_W + beside && y >= -above && y < PORT_BETWEEN_H + above;
}

static unsigned int point_place(uint32_t xy) {
    return (xy * 0x9E3779B1u >> 20) & (POINTS - 1);
}

static void catch_point(uint32_t xy, int z) {
    unsigned int at = point_place(xy);
    const int x = (short)xy, y = (short)(xy >> 16);
    if (z <= 0 || now->caught > POINTS * 3 / 4) {
        return;
    }
    while (now->point[at].z && now->point[at].xy != xy) {
        at = (at + 1) & (POINTS - 1);
    }
    now->caught += now->point[at].z == 0;
    now->point[at].xy = xy;
    now->point[at].z = z;
    if (in_cells(x, y)) {
        now->cell[(y + ABOVE) / CELL][(x + BESIDE) / CELL] = (short)at;
    }
}

void port_smooth_catch(int points) {
    if (!usual_projection() || !usual_camera()) {
        return;
    }
    if (points == 3) {
        catch_point(Psyz_GteDataRead(12), (int)Psyz_GteDataRead(17));
        catch_point(Psyz_GteDataRead(13), (int)Psyz_GteDataRead(18));
    }
    catch_point(Psyz_GteDataRead(14), (int)Psyz_GteDataRead(19));
}

/* --- the picture between ---------------------------------------------------------------------------- */

/* What the picture between is drawn from: commands one after the other, which go off as one packet when there is no room. */
#define RUN 252
static uint32_t run[RUN + 1];
static int run_used;

static void flush_run(void) {
    if (run_used) {
        run[0] = (uint32_t)run_used << 24 | END;
        DrawPrim(run);
        run_used = 0;
    }
}

static uint32_t *run_room(int words) {
    if (run_used + words > RUN) {
        flush_run();
    }
    return &run[1 + run_used];
}

/* The words of a GP0 command, or 0 for one that this doesn't know. */
static int command_words(const uint32_t *words, int left) {
    const unsigned int code = words[0] >> 24;
    switch (code >> 5) {
    case 0:
        return code == 2 ? 3 : 1;
    case 1: {
        const int corners = code & 8 ? 4 : 3;
        return 1 + corners + (code & 4 ? corners : 0) + (code & 0x10 ? corners - 1 : 0);
    }
    case 2:
        return code & 8 ? left : code & 0x10 ? 4 : 3;
    case 3:
        return 2 + (code & 4 ? 1 : 0) + ((code & 0x18) == 0 ? 1 : 0);
    case 4:
        return 4;
    case 5:
    case 6:
        return left;
    default:
        return 1;
    }
}

/* A point of a picture as another camera sees it: to is from the picture's view to that one's, whose screen is h away and has its middle
 * at mx, my. shift is a shadow's, or NULL. */
static void project_point(const Picture *p, const Point *point, const Affine *to, const float *shift, float h, float mx, float my,
                          float *x, float *y) {
    const float z = (float)point->z, from_h = (float)p->h;
    float v[3], w[3];
    int i;
    v[0] = ((float)(short)point->xy + 0.5f - (float)p->ofx / 65536) * z / from_h;
    v[1] = ((float)(short)(point->xy >> 16) + 0.5f - (float)p->ofy / 65536) * z / from_h;
    v[2] = z;
    for (i = 0; i < 3; i++) {
        w[i] = dot(to->m[i], v) + to->t[i] + (shift ? shift[i] : 0);
    }
    if (w[2] < h / 2) {
        w[2] = h / 2;
    }
    *x = w[0] * h / w[2] + mx;
    *y = w[1] * h / w[2] + my;
}

/* Where the picture between has it. */
static void move_point(const Point *point, const float *shift, float *x, float *y) {
    project_point(last, point, &last->from_now, shift, last->between_h, last->between_x, last->between_y, x, y);
}

static const Point *find_point(uint32_t xy) {
    unsigned int at = point_place(xy);
    while (last->point[at].z) {
        if (last->point[at].xy == xy) {
            return &last->point[at];
        }
        at = (at + 1) & (POINTS - 1);
    }
    return NULL;
}

/* A picture's point nearest to a place on the screen, in its cell or one beside that. */
static const Point *near_point(const Picture *p, int x, int y) {
    const Point *best = NULL;
    int least = 0, i, j;
    const int row = y / CELL + ABOVE / CELL, column = x / CELL + BESIDE / CELL;
    for (i = row - 1; i <= row + 1; i++) {
        for (j = column - 1; j <= column + 1; j++) {
            if (i >= 0 && i < CELLS_Y && j >= 0 && j < CELLS_X && p->cell[i][j] >= 0) {
                const Point *at = &p->point[p->cell[i][j]];
                const int dx = (short)at->xy - x, dy = (short)(at->xy >> 16) - y;
                if (!best || dx * dx + dy * dy < least) {
                    best = at;
                    least = dx * dx + dy * dy;
                }
            }
        }
    }
    return best;
}

/* How far a place is from the last picture's nearest point that is about as far away, in pixels. */
static int miss(float x, float y, int z) {
    const Point *p = in_cells((int)floorf(x), (int)floorf(y)) ? near_point(last, (int)x, (int)y) : NULL;
    int d;
    if (!p || p->z > z + z / 4 || p->z < z - z / 4) {
        return CELL;
    }
    d = abs((short)p->xy - (int)x) + abs((short)(p->xy >> 16) - (int)y);
    return d < CELL ? d : CELL;
}

/* Most effects stay at their place in the world while the camera moves, but some fly along with it. So look for this picture's points in
 * the last one, where they were in the one case and in the other. */
static int go_along(void) {
    Affine back;
    int i, world = 0, screen = 0, moved = 0;
    if (now->still || !now->between || !last->between) {
        return 0; /* or the last picture's points weren't caught */
    }
    invert(&back, &now->from_last);
    multiply(&back, &back, &now->from_now);
    for (i = 0; i < CELLS_X * CELLS_Y; i++) {
        const int at = now->cell[i / CELLS_X][i % CELLS_X];
        const Point *p = &now->point[at < 0 ? 0 : at];
        float x, y;
        if (at < 0) {
            continue;
        }
        project_point(now, p, &back, NULL, (float)last->h, (float)last->ofx / 65536, (float)last->ofy / 65536, &x, &y);
        if (fabsf(x - (float)(short)p->xy) + fabsf(y - (float)(short)(p->xy >> 16)) < 4) {
            continue; /* it says nothing */
        }
        moved++;
        world += miss(x, y, p->z);
        screen += miss((float)(short)p->xy, (float)(short)(p->xy >> 16), p->z);
    }
    /* The points of one that stays miss by about as much either way, or by less where they were. */
    return moved >= 30 && screen * 100 < world * (last->along ? 85 : 76);
}

static uint32_t at_screen(float x, float y) {
    const int ix = (int)floorf(x), iy = (int)floorf(y);
    return (uint32_t)(iy < -1024 ? -1024 : iy > 1023 ? 1023 : iy) << 16 | ((uint32_t)(ix < -1024 ? -1024 : ix > 1023 ? 1023 : ix) & 0xFFFF);
}

/* Corners that the GTE didn't put on the screen itself, and how far each has gone. The pieces of a lightning bolt or a trail share theirs with the
 * next piece, and come apart when it goes another way. */
#define CORNERS 2048 /* a power of two */
static struct {
    uint32_t xy;
    int picture; /* the one it is from */
    float dx, dy;
} moved_corner[CORNERS];
static int corner_picture, corner_count;

static int corner_place(uint32_t xy, int *place) {
    unsigned int at = (xy * 0x9E3779B1u >> 16) & (CORNERS - 1);
    while (moved_corner[at].picture == corner_picture && moved_corner[at].xy != xy) {
        at = (at + 1) & (CORNERS - 1);
    }
    *place = (int)at;
    return moved_corner[at].picture == corner_picture;
}

static void move_corner(uint32_t *at, float dx, float dy) {
    const uint32_t xy = *at;
    int place;
    if (corner_place(xy, &place)) {
        dx = moved_corner[place].dx;
        dy = moved_corner[place].dy;
    } else if (corner_count < CORNERS * 3 / 4) {
        corner_count++;
        moved_corner[place].xy = xy;
        moved_corner[place].picture = corner_picture;
        moved_corner[place].dx = dx;
        moved_corner[place].dy = dy;
    }
    *at = at_screen((float)(short)xy + 0.5f + dx, (float)(short)(xy >> 16) + 0.5f + dy);
}

/* The point in the middle of a bolt's two corners at one end, which are as far from it on either side. */
static const Point *point_between(uint32_t a, uint32_t b) {
    const int x = (short)a + (short)b, y = (short)(a >> 16) + (short)(b >> 16);
    return (x | y) & 1 ? NULL : find_point((uint32_t)(y / 2) << 16 | ((uint32_t)(x / 2) & 0xFFFF));
}

/* Moves the corners of a primitive to where the picture between has them. A corner that the GTE didn't put there itself goes
 * with the point that it is beside, or with the others. When there is none of them, as with a sprite around a point, all go with the nearest point. */
static void move_corners(uint32_t *words, const float *shift) {
    const unsigned int code = words[0] >> 24;
    const int kind = code >> 5;
    const int corners = kind == 3 ? 1 : kind == 2 ? 2 : code & 8 ? 4 : 3;
    const int stride = kind == 3 ? 1 : 1 + (kind == 1 && code & 4 ? 1 : 0) + (code & 0x10 ? 1 : 0);
    int i, found = 0, there[4], left = 1024, right = -1024, top = 1024, bottom = -1024;
    uint32_t from[4];
    float dx = 0, dy = 0;
    if (kind == 2 && code & 8) {
        return;
    }
    if (kind == 3 && (code & 0x18) == 0) {
        /* One corner and a size. A flash over the whole picture can be 54 of these, 160 by 8, and has nothing to do with any point. */
        const uint32_t size = words[code & 4 ? 3 : 2];
        if ((size & 0x3FF) >= SMALL || (size >> 16 & 0x1FF) >= SMALL) {
            return;
        }
    }
    for (i = 0; i < corners; i++) {
        from[i] = words[1 + i * stride];
        there[i] = 0;
    }
    for (i = 0; i < corners; i++) {
        const Point *point = find_point(from[i]);
        const int x = (short)from[i], y = (short)(from[i] >> 16);
        left = x < left ? x : left;
        right = x > right ? x : right;
        top = y < top ? y : top;
        bottom = y > bottom ? y : bottom;
        if (point) {
            float to_x, to_y;
            move_point(point, shift, &to_x, &to_y);
            dx += to_x - ((float)x + 0.5f);
            dy += to_y - ((float)y + 0.5f);
            words[1 + i * stride] = at_screen(to_x, to_y);
            there[i] = 1;
            found++;
        }
    }
    for (i = 0; i < 4 && corners == 4 && found < 4; i += 2) {
        const Point *point = there[i] || there[i + 1] ? NULL : point_between(from[i], from[i + 1]);
        if (point) {
            float to_x, to_y;
            move_point(point, shift, &to_x, &to_y);
            to_x -= (float)(short)point->xy + 0.5f;
            to_y -= (float)(short)(point->xy >> 16) + 0.5f;
            move_corner(&words[1 + i * stride], to_x, to_y);
            move_corner(&words[1 + (i + 1) * stride], to_x, to_y);
            there[i] = there[i + 1] = 1;
            dx += 2 * to_x;
            dy += 2 * to_y;
            found += 2;
        }
    }
    if (found == corners) {
        return;
    }
    if (found) {
        dx /= (float)found;
        dy /= (float)found;
    } else {
        const Point *point = right - left < SMALL && bottom - top < SMALL ? near_point(last, (left + right) / 2, (top + bottom) / 2) : NULL;
        if (!point) {
            return;
        }
        move_point(point, shift, &dx, &dy);
        dx -= (float)(short)point->xy + 0.5f;
        dy -= (float)(short)(point->xy >> 16) + 0.5f;
    }
    for (i = 0; i < corners; i++) {
        if (!there[i]) {
            move_corner(&words[1 + i * stride], dx, dy);
        }
    }
}

/* Moves a primitive's corners by whole pixels. */
static void add_offset(uint32_t *words, int x, int y) {
    const unsigned int code = words[0] >> 24;
    const int kind = code >> 5;
    const int corners = kind == 3 ? 1 : kind == 2 ? 2 : code & 8 ? 4 : 3;
    const int stride = kind == 3 ? 1 : 1 + (kind == 1 && code & 4 ? 1 : 0) + (code & 0x10 ? 1 : 0);
    int i;
    for (i = 0; i < corners; i++) {
        uint32_t *at = &words[1 + i * stride];
        *at = (uint32_t)((short)(*at >> 16) + y) << 16 | ((uint32_t)((short)*at + x) & 0xFFFF);
    }
}

/* What a window or a shaking picture has set for the packets after it. */
static int offset_x, offset_y;

static int signed_11(uint32_t value) {
    return (int)((value & 0x7FF) ^ 0x400) - 0x400;
}

static int own_page;            /* sprites have their texture from where the picture itself is drawn */

/* Whether a texture page is in the drawing area at x: a fade draws the picture again, darker, from there (fade_strip). The picture between
 * isn't there, but in a layer. */
static int is_own_page(uint32_t page, int x) {
    const int left = (int)(page & 15) * 64, wide = 64 << (page >> 7 & 3 ? page >> 7 & 3 : 0);
    return !(page & 0x10) && left < x + PORT_BETWEEN_W && left + (wide > 256 ? 256 : wide) > x;
}

/* A battle's picture comes out of the dark at the start, and goes back at some ends: the last thing in its list is the picture itself once
 * more, in strips, each at its own place and all in one grey. That makes everything before it darker by the same share. The
 * picture between gets that without a copy: whatever mixes colors on the PS1 does it in proportion, so darker primitives make the same picture. */
#define LIGHT 128 /* the grey that changes nothing */
#define LOOKS 3 /* pictures */
static int shade = LIGHT;            /* of what is drawn now */
static int faded;                    /* the strips have been there */
static int look_for_fade;            /* in so many pictures more: there was one, or something was refused */
static int fade_before, fade_picture; /* the last picture's grey, 0 when nobody knows, and in which one that was */

/* The grey of a strip, or 0 when the command is something else. */
static int fade_strip(const uint32_t *words, int x, int y) {
    const uint32_t page = words[4] >> 16;
    const int grey = (int)(words[0] & 0xFF);
    int i;
    if (words[0] >> 24 != 0x2C || (words[0] & 0xFFFFFF) != (uint32_t)grey * 0x10101 || (page & 0x180) != 0x100 || grey > LIGHT) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        const uint32_t at = words[1 + i * 2], from = words[2 + i * 2];
        if ((int)((page & 15) * 64 + (from & 0xFF)) != x + (short)at || (int)((page & 0x10) * 16 + (from >> 8 & 0xFF)) != y + (short)(at >> 16)) {
            return 0;
        }
    }
    return grey;
}

/* The grey that the last picture's list ends with, LIGHT when it has no fade, or 0 when the strips aren't the whole picture's or not all the same. */
static int find_fade(void) {
    const uint32_t first = (uint32_t)(uintptr_t)last->table & END;
    uint32_t tag = first + (OT_LEN - 1) * 4;
    int grey = 0, covered = 0, steps;
    for (steps = 0; tag != END && steps < 0x10000; steps++) {
        const uint32_t *packet = (const uint32_t *)(psx_ram + (tag & (PSX_RAM_SIZE - 1)));
        const int one = packet[0] >> 24 == 9 ? fade_strip(&packet[1], last->x, last->y) : 0;
        if (one) {
            if (grey && one != grey) {
                return 0;
            }
            grey = one;
            covered += ((short)packet[4] - (short)packet[2]) * ((short)(packet[6] >> 16) - (short)(packet[2] >> 16));
        }
        tag = packet[0] & END;
    }
    return !grey ? LIGHT : covered == PORT_BETWEEN_W * PORT_BETWEEN_H ? grey : 0;
}

/* Half-way between the last picture's and the one's before. */
static void begin_fade(void) {
    static int count;
    int grey = LIGHT;
    faded = 0;
    count++;
    if (look_for_fade > 0) {
        look_for_fade--;
        grey = find_fade();
        if (grey && grey < LIGHT) {
            look_for_fade = LOOKS;
        }
    }
    shade = !grey ? LIGHT : fade_picture == count - 1 && fade_before ? (grey + fade_before) / 2 : grey;
    fade_before = grey;
    fade_picture = count;
}

/* In the game's picture the colors have been rounded down to one of 32 steps before the strips make them darker, and are again after that. Here
 * it is only once. The first time takes half a step off, which the strips make smaller too. So take that off here: a quad in
 * a grey that dithering makes a step of at some of the points, and nothing at the others. */
static void lose_step(void) {
    static const uint32_t corners[4] = {0, PORT_BETWEEN_W, PORT_BETWEEN_H << 16, PORT_BETWEEN_H << 16 | PORT_BETWEEN_W};
    uint32_t *to;
    const uint32_t grey = 4 + (uint32_t)(4 * shade + LIGHT / 2) / LIGHT;
    int i;
    if (!last->dither) {
        return;
    }
    to = run_room(9);
    to[0] = 0xE1000000 | 1 << 9 | 2 << 5; /* dithered, and what is there less the new */
    for (i = 0; i < 4; i++) {
        to[1 + i * 2] = grey * 0x10101 | (i ? 0 : 0x3Au << 24);
        to[2 + i * 2] = corners[i];
    }
    run_used += 9;
}

/* Makes a command's colors darker. A texture that is drawn as it is gets a color for that. */
static void darken(uint32_t *words) {
    const unsigned int code = words[0] >> 24;
    const int kind = code >> 5, textured = kind != 2 && code & 4;
    const int corners = kind == 1 ? (code & 8 ? 4 : 3) : kind == 2 ? 2 : 1;
    const int stride = code & 0x10 && kind != 3 ? 2 + (textured ? 1 : 0) : 0;
    int i, c;
    if (textured && code & 1) {
        words[0] = (code & ~1u) << 24 | LIGHT * 0x10101u;
    }
    for (i = 0; i < (stride ? corners : 1); i++) {
        uint32_t color = words[i * stride] & 0xFF000000;
        for (c = 0; c < 24; c += 8) {
            color |= (words[i * stride] >> c & 0xFF) * (uint32_t)shade / LIGHT << c;
        }
        words[i * stride] = color;
    }
}

/* Draws one of the game's own packets. moves: with the camera. Returns 0 when the picture between can't have it. */
static int draw_theirs(const uint32_t *packet, int x, int y, int moves, const float *shift) {
    const int count = (int)(packet[0] >> 24);
    int at, i, n;
    for (at = 1; at <= count; at += n) {
        const uint32_t *words = &packet[at];
        const unsigned int code = words[0] >> 24;
        uint32_t *copy;
        n = command_words(words, count - at + 1);
        if (at + n > count + 1 || code == 0x02) {
            return 0;
        }
        if (code >= 0x80 && code < 0xE0) {
            /* What is moved about in the video memory has been moved already, but the picture itself is another one. */
            const uint32_t to = words[code < 0xA0 ? 2 : 1];
            if ((to & 0x3FF) < 640 && (to >> 16 & 0x1FF) < PORT_BETWEEN_H) {
                return 0;
            }
            continue;
        }
        if (n > RUN) {
            return 0;
        }
        copy = run_room(n);
        for (i = 0; i < n; i++) {
            copy[i] = words[i];
        }
        if (code == 0xE3 || code == 0xE4) {
            const int ax = (int)(words[0] & 0x3FF) - x, ay = (int)(words[0] >> 10 & 0x1FF) - y;
            if (ax < 0 || ax >= PORT_BETWEEN_W || ay < 0 || ay > 239) {
                return 0;
            }
            copy[0] = code << 24 | (uint32_t)ay << 10 | (uint32_t)(ax + plat_between_x());
        } else if (code == 0xE5) {
            offset_x = signed_11(words[0]) - x;
            offset_y = signed_11(words[0] >> 11) - y;
            continue;
        } else if (code == 0xE1) {
            own_page = is_own_page(words[0], x);
        } else if (code >= 0x20 && code < 0x80) {
            const int page = code < 0x40 && code & 4;
            if (page ? is_own_page(words[code & 0x10 ? 5 : 4] >> 16, x) : (code & 0x64) == 0x64 && own_page) {
                const int grey = n == 9 ? fade_strip(words, x, y) : 0;
                if (grey && grey == fade_before) {
                    if (!faded) {
                        lose_step();
                    }
                    faded = 1;
                    shade = LIGHT; /* for what comes after the fade */
                    continue;
                }
                fade_before = grey; /* it may have just begun: the next picture then knows */
                return 0;
            }
            if (shade < LIGHT) {
                darken(copy);
            }
            if (moves && (shift ? !last->still || shift[0] != 0 || shift[1] != 0 || shift[2] != 0 : !last->still && !last->along)) {
                move_corners(copy, shift);
            }
            if (offset_x || offset_y) {
                add_offset(copy, offset_x, offset_y);
            }
        }
        run_used += n;
    }
    return 1;
}

static const Model *model_at(uint32_t address, int mine) {
    static const Model *guess = pictures[0].model;
    int i;
    for (i = -1; i < last->models; i++) {
        const Model *m = i < 0 ? guess : &last->model[i];
        if (m >= last->model && m < last->model + last->models && m->again &&
            (mine ? address >= m->mine && address < m->my_end : address >= m->from && address < m->to)) {
            return guess = m;
        }
    }
    return NULL;
}

/* Our packets in one entry of the table, down to those that the game drew before the address. */
static uint32_t draw_mine(uint32_t tag, uint32_t down_to) {
    const uint32_t base = (uint32_t)(uintptr_t)last->packets & END;
    while (tag != END) {
        const uint32_t at = (tag - base) & END;
        const uint32_t *packet = &last->packets[at / 4];
        const Model *m = model_at(at, 1);
        const int count = (int)(packet[0] >> 24);
        uint32_t *copy;
        int i;
        if (!m || m->from < down_to) {
            break;
        }
        if (offset_x || offset_y || shade < LIGHT) {
            draw_theirs(packet, last->x, last->y, 0, NULL);
        } else {
            copy = run_room(count);
            for (i = 0; i < count; i++) {
                copy[i] = packet[1 + i];
            }
            run_used += count;
        }
        tag = packet[0] & END;
    }
    return tag;
}

static int draw_all(void) {
    const uint32_t first = (uint32_t)(uintptr_t)last->table & END;
    uint32_t tag = first + (OT_LEN - 1) * 4, mine = END, from = END, to = 0;
    int i, steps;
    begin_fade();
    if (!fade_before) {
        return 0;
    }
    /* The game's list begins with the GPU's state from its drawing environment, which a layer doesn't have. */
    *run_room(1) = 0xE1000000 | (uint32_t)last->dither << 9;
    run_used++;
    offset_x = last->shake_x;
    offset_y = last->shake_y;
    own_page = 0;
    corner_picture++;
    corner_count = 0;
    /* The packets that the scene is made of are between those of its first model and its last. The windows' are elsewhere. */
    for (i = 0; i < last->models; i++) {
        from = last->model[i].from < from ? last->model[i].from : from;
    }
    from &= ~0x3FFFu;
    to = from + PACKETS;
    for (steps = 0; tag != END && steps < 0x10000; steps++) {
        const uint32_t *packet = (const uint32_t *)(psx_ram + (tag & (PSX_RAM_SIZE - 1)));
        if (tag - first < OT_LEN * 4) {
            draw_mine(mine, 0);
            mine = last->ot[OT_ROOM + (tag - first) / 4] & END;
        }
        if (packet[0] >> 24 && !model_at(tag, 0)) {
            const float *shift = NULL;
            const int scene = tag >= from && tag < to;
            for (i = 0; i < FIGHTERS && scene; i++) {
                if (last->shadow[i].there && tag >= last->shadow[i].from && tag < last->shadow[i].to) {
                    shift = last->shadow[i].shift;
                }
            }
            if (mine != END && scene) {
                mine = draw_mine(mine, tag);
            }
            if (!draw_theirs(packet, last->x, last->y, scene, shift)) {
                return 0;
            }
        }
        tag = packet[0] & END;
    }
    draw_mine(mine, 0);
    offset_x = offset_y = 0;
    for (i = 0; i < over.used; i += (int)(over.words[i] >> 24) + 1) {
        draw_theirs(&over.words[i], 0, 0, 0, NULL); /* all but the areas it sets for the next picture */
    }
    return 1;
}

static void draw_for_later(void);

void port_smooth_picture(const void *table, const short *corner, const short *offset, const void *view) {
    Picture *swap = last;
    uint32_t began;
    due = ready = 0;
    port_smooth_catches = 0;
    if (!port_smooth_on || !port_battle_below() || port_speed_fast()) {
        now->there = last->there = 0;
        if (++off == TOLD_EVERY) {
            port_log("smooth: off, %u pictures\n", off);
            off = 0;
        }
        return;
    }
    if (now->there) {
        now->table = table;
        now->x = corner[0];
        now->y = corner[1];
        now->dither = ((const DRAWENV *)corner)->dtd != 0; /* the corner is the first thing in the game's DRAWENV */
        now->shake_x = offset[0] - corner[0];
        now->shake_y = offset[1] - corner[1];
        now->along = go_along();
        due = now->between;
        told.pictures++;
    }
    last = now;
    now = swap;
    camera = view;
    began = Psyz_OsNowUs();
    draw_for_later();
    took += Psyz_OsNowUs() - began;
    begin_picture(camera);
    told.us += took;
    told.worst = took > told.worst ? took : told.worst;
    took = 0;
    if (told.pictures == TOLD_EVERY) {
        port_log("smooth: on, %u pictures, %u between, %u cuts, %u refused, %u late, %u slow, %u of %u models, %u.%u ms each, worst %u.%u\n",
                 told.pictures, told.between, told.cuts, told.refused, told.late, told.slow, told.again, told.models,
                 told.us / told.pictures / 1000, told.us / told.pictures / 100 % 10, told.worst / 1000, told.worst / 100 % 10);
        told = nothing;
    }
}

void port_smooth_over(const void *table, int x, int y) {
    const uint32_t *packet = table;
    int i, steps;
    over.used = over.seen = 0;
    if (!last->there) {
        return;
    }
    for (steps = 0; steps < 1000; steps++) {
        const int count = (int)(packet[0] >> 24);
        const unsigned int code = packet[1] >> 24;
        /* What is moved is only what the hand had covered. */
        if (count && code >= 0x20 && code != 0xE5 && (code < 0x80 || code >= 0xE0) &&
            over.used + count < (int)(sizeof over.words / sizeof *over.words)) {
            uint32_t *to = &over.words[over.used];
            to[0] = (uint32_t)count << 24 | END;
            for (i = 1; i <= count; i++) {
                to[i] = packet[i] - (packet[i] >> 24 == 0xE3 || packet[i] >> 24 == 0xE4 ? (uint32_t)(y << 10 | x) : 0);
            }
            over.used += count + 1;
            over.seen |= code < 0x80;
        }
        if ((packet[0] & END) == END) {
            break;
        }
        packet = (const uint32_t *)(psx_ram + (packet[0] & (PSX_RAM_SIZE - 1)));
    }
}

void port_smooth_timed(int on) {
    over.timed = on;
}

void port_smooth_flipped(int vblanks) {
    if (later) {
        const int after = plat_forget_later();
        told.late += after < 0;
        told.slow += after > 0;
    }
    told.late += due != 0;
    /* A scripted run is always behind on the console: there the vblanks that pass while the game works don't count. */
    if (!port_script_repeats() && (unsigned int)VSync(-1) - flipped > period) {
        if (calm < SOON) {
            rest = REST;
        } else if ((unsigned int)VSync(-1) - flipped > period + 1) {
            rest = 1;
        }
        calm = 0;
    }
    flipped = (unsigned int)VSync(-1);
    period = (unsigned int)vblanks;
    due = ready = is_shown = at_once = later = 0;
}

/* The picture between, into its layer. */
static int draw_between(void) {
    int drawn = 0;
    due = 0;
    if (plat_layer_begin(PORT_LAYER_BETWEEN, NULL, NULL) == 0) {
        drawn = draw_all();
        flush_run();
        plat_layer_end();
        told.refused += !drawn;
        look_for_fade = drawn ? look_for_fade : LOOKS;
        told.between += drawn;
    }
    return drawn;
}

void port_smooth_waited(void) {
    if (!port_speed_fast() && plat_present_now() == 0) {
        at_once = is_shown = 1;
        shown = (unsigned int)VSync(-1) - flipped;
    }
}

/* What the game does for its next picture can take longer than the last one is there alone. So the one between is drawn first, and
 * the console shows it when it is time. A hand at a target moves at each vblank, and there is little to do then: with one, the picture
 * between is drawn as late as possible. */
static void draw_for_later(void) {
    if (due && at_once && period >= 4 && !over.seen && !over.timed) {
        later = draw_between() && plat_present_later(PORT_LAYER_BETWEEN, flipped + shown + period / 2 + 1) == 0;
    }
}

int port_smooth_shows(void) {
    return ready;
}

/* Before a vblank's picture goes on the screen. */
void port_smooth_vsync(void) {
    const unsigned int since = (unsigned int)VSync(-1) - flipped;
    if (!is_shown) {
        is_shown = 1;
        shown = since;
    }
    if (over.timed || !port_battle_below() || since > period + 4) {
        if (later) {
            later = 0;
            plat_forget_later();
        }
        due = ready = 0; /* the move that is timed has the PS1's 60 pictures a second only over the game's own picture */
    }
    /* The game has worked on the next picture before this one gets to the screen. So half of the time is counted from there, but
     * the picture between has to be there before the next flip. */
    if (due && period >= 4 && since < period && (since - shown >= period / 2 || since == period - 1)) {
        const uint32_t began = Psyz_OsNowUs();
        ready = draw_between();
        took += Psyz_OsNowUs() - began;
    }
}
