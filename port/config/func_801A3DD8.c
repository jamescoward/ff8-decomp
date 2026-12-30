// The C of a function that draws a mesh's triangles and quads, for the effects whose patches.txt entry names it: $1 is the
// function, $2 the pointer to the effect's work area and $3 the pointer to the model's record. The original is handwritten
// and keeps the caller's s0 in the work area at 0xF0, which no C can do (docs/port-requests.md R40). Effect 234 has the
// same C in src/, as func_801A3DD8.
typedef struct {
    /** 0x00 */ u8 pad0[0xD0];
    /** 0xD0 */ u16 unkD0;
    /** 0xD2 */ u16 unkD2;
    /** 0xD4 */ u8 padD4[0xE0 - 0xD4];
    /** 0xE0 */ u32 *unkE0;
    /** 0xE4 */ func_800BB368_out *unkE4;
    /** 0xE8 */ s32 unkE8;
    /** 0xEC */ u8 padEC[0xF0 - 0xEC];
    /** 0xF0 */ void *unkF0;
    /** 0xF4 */ void *unkF4;
    /** 0xF8 */ u8 padF8[0xFC - 0xF8];
    /** 0xFC */ s32 unkFC;
} $1_view;

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ u16 unk8;
    /** 0xA */ u16 unkA;
    /** 0xC */ u16 unkC;
    /** 0xE */ u16 unkE;
} $1_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} $1_quad;

s32 $1(func_800BB1B4_arg1 *arg0, u32 *arg1, s32 arg2, s32 arg3) {
    $1_view *view = ($1_view *)$2;
    func_800BB368_out *verts[4];
    $1_triangle *triangle;
    $1_quad *quad;
    POLY_FT3 *poly3;
    POLY_FT4 *poly4;
    u32 *table;
    s32 xy[4];
    s32 bothSides;
    s32 clip;
    s32 depth;
    s32 count;
    s32 colour;
    u16 uv0;
    u16 uv1;
    u16 uv2;
    u16 uv3;
    u16 page;
    s32 i;

    // What is read and written goes in the original's order: the arguments can lie in the memory it writes.
    view->unkF0 = arg0->unk00;
    view->unkF4 = (void *)arg3;
    bothSides = $3->unkDE;
    view->unkE0 = arg1;
    view->unkFC = bothSides;
    view->unkE4 = arg0->unk04;
    view->unkE8 = ($3->unkCC & 0x2FFFFFF) | 0x24000000;
    view->unkD0 = arg0->unk08;
    view->unkD2 = arg0->unk0A;
    view = ($1_view *)$2;
    poly3 = view->unkF4;
    triangle = view->unkF0;
    table = view->unkE0;
    count = view->unkD0;
    bothSides = view->unkFC;
    // Each loop runs at least once, as in the original.
    do {
        for (i = 0; i < 3; i++) {
            verts[i] = &view->unkE4[triangle->unk0[i] & 0xFFF];
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly3->x0 = xy[0];
        *(s32 *)&poly3->x1 = xy[1];
        *(s32 *)&poly3->x2 = xy[2];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        depth = (u16)verts[0]->unk4 + (u16)verts[1]->unk4 + (u16)verts[2]->unk4;
        setlen(poly3, 7);
        page = triangle->unkE;
        uv1 = triangle->unkA;
        poly3->tpage = page;
        uv0 = triangle->unk8;
        poly3->clut = uv1;
        *(u16 *)&poly3->u0 = uv0;
        uv1 = triangle->unkC;
        uv2 = triangle->unk6;
        colour = view->unkE8;
        *(u16 *)&poly3->u1 = uv1;
        *(u16 *)&poly3->u2 = uv2;
        *(s32 *)&poly3->r0 = colour;
        addPrim(&table[depth / 3 >> 4], poly3);
        poly3 = (POLY_FT3 *)PSX_LINK_ADDR(poly3) + 1;
    } while (triangle++, --count > 0);
    view->unkE8 = (view->unkE8 & 0x2FFFFFF) | 0x2C000000;
    quad = ($1_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    count = view->unkD2;
    do {
        for (i = 0; i < 4; i++) {
            verts[i] = &view->unkE4[quad->unk0[i] & 0xFFF];
            xy[i] = verts[i]->unk0;
        }
        *(s32 *)&poly4->x0 = xy[0];
        *(s32 *)&poly4->x1 = xy[1];
        *(s32 *)&poly4->x2 = xy[2];
        *(s32 *)&poly4->x3 = xy[3];
        if (!bothSides) {
            gte_ldsxy3(xy[0], xy[1], xy[2]);
            gte_nclip();
            gte_stopz(&clip);
            if (clip < 0) {
                continue;
            }
        }
        depth = (u16)verts[0]->unk4 + (u16)verts[1]->unk4 + (u16)verts[2]->unk4 + (u16)verts[3]->unk4;
        setlen(poly4, 9);
        page = quad->unkE;
        uv1 = quad->unkA;
        poly4->tpage = page;
        poly4->clut = uv1;
        uv0 = quad->unk8;
        uv1 = quad->unkC;
        uv2 = quad->unk10;
        uv3 = quad->unk12;
        colour = view->unkE8;
        *(u16 *)&poly4->u0 = uv0;
        *(u16 *)&poly4->u1 = uv1;
        *(u16 *)&poly4->u2 = uv2;
        *(u16 *)&poly4->u3 = uv3;
        *(s32 *)&poly4->r0 = colour;
        addPrim(&table[depth >> 6], poly4);
        poly4 = (POLY_FT4 *)PSX_LINK_ADDR(poly4) + 1;
    } while (quad++, --count > 0);
    view->unkF4 = poly4;
    view->unkF0 = quad;
    return (s32)poly4;
}
