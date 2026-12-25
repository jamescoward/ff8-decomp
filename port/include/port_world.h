/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The world map's search for the ground under a point (func_800BF024, port/config/patches.txt). It tries the
 * polygons of a block of the map one by one, thousands for a picture where a block has many, and nearly all of them
 * are beside the point. On the PS1 the three sides cost a GTE command each, which is slow in PSY-Z's GTE. This finds out
 * the same with plain integers.
 */
#ifndef PORT_WORLD_H
#define PORT_WORLD_H

/* The sign of the outer product's y, for the side from a to b. The GTE takes the low 16 bits of each number and
 * keeps the low 32 of the result. */
static inline int port_world_beside(const SVECTOR *point, const SVECTOR *a, const SVECTOR *b) {
    const int px = (short)(point->vx - a->vx), pz = (short)(point->vz - a->vz);
    const int sx = (short)(b->vx - a->vx), sz = (short)(b->vz - a->vz);
    return (int)((unsigned)(sx * pz) - (unsigned)(sz * px)) > 0;
}

/* Whether func_800BF024 finds the point outside of the triangle. What the GTE's registers hold then is left
 * out: the next polygon, or whoever uses the GTE next, loads all of them. */
static inline int port_world_outside(const SVECTOR *point, const SVECTOR *v0, const SVECTOR *v1, const SVECTOR *v2) {
    return port_world_beside(point, v2, v0) || port_world_beside(point, v1, v2) || port_world_beside(point, v0, v1);
}

#endif
