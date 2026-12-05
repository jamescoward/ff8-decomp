/**
 * @file
 * @brief C for the handwritten asm in src/field/14BD4.s, for the native port: posing and
 * drawing the field's character models.
 *
 * The PS1 build assembles src/field/14BD4.s and never compiles this file (its subsegment is
 * hasm). The port builds this instead (port/tools/gen_build.py). The GTE is driven through
 * the SDK's GTE macros, in the order the asm drives it, since the GTE's registers carry
 * state from one call to the next.
 *
 * The model structures are read at their offsets, as the asm reads them.
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libetc.h"
#include "field/14BD4.h"

#define AT(p, off) ((u8 *)(p) + (off))
#define U8_AT(p, off) (*(u8 *)AT(p, off))
#define S16_AT(p, off) (*(s16 *)AT(p, off))
#define U16_AT(p, off) (*(u16 *)AT(p, off))
#define S32_AT(p, off) (*(s32 *)AT(p, off))

/* The model instances, by slot */
extern u8 *D_800D9630[];
/* The ordering table the models are drawn into */
extern u32 *D_800D61A4;
/* The depth bias of the model being drawn: low nibble for a positive bias, high for a
 * negative one */
extern u8 D_800D8726;
/* Each vertex's screen position and depth, from func_800AD048 */
extern u32 D_800D96B0[];
extern u16 D_800D6720[];
/* sin and cos, 4096 to a turn */
extern u16 D_800C3770[];
extern u16 D_800C3F70[];

extern void func_800A6A80(u32 *ot, MATRIX *view, u8 **slot, s32 arg3);

/* m = rot * m, a column at a time through the GTE. */
int func_800AD6E0(MATRIX *rot, MATRIX *m) {
    s32 i;

    gte_SetRotMatrix(rot);
    for (i = 0; i < 3; i++) {
        gte_ldclmv(&m->m[0][i]);
        gte_rtir();
        gte_stclmv(&m->m[0][i]);
    }
    return 0;
}

/* out's rotation = Rx * Ry * Rz for the angles in angles, built on the scratchpad. */
int func_800AD570(SVECTOR *angles, MATRIX *out) {
    s16 *a = (s16 *)getScratchAddr(0);
    s16 *b = (s16 *)getScratchAddr(5);
    s32 angle;
    s32 s;
    s32 c;

    angle = (u16)angles->vx & 0xFFF;
    s = D_800C3770[angle];
    c = D_800C3F70[angle];
    a[0] = 0x1000;
    a[1] = 0;
    a[2] = 0;
    a[3] = 0;
    a[4] = c;
    a[5] = -s;
    a[6] = 0;
    a[7] = s;
    a[8] = c;

    angle = (u16)angles->vy & 0xFFF;
    s = D_800C3770[angle];
    c = D_800C3F70[angle];
    b[0] = c;
    b[1] = 0;
    b[2] = s;
    b[3] = 0;
    b[4] = 0x1000;
    b[5] = 0;
    b[6] = -s;
    b[7] = 0;
    b[8] = c;
    func_800AD6E0((MATRIX *)a, (MATRIX *)b);

    angle = (u16)angles->vz & 0xFFF;
    s = D_800C3770[angle];
    c = D_800C3F70[angle];
    a[0] = c;
    a[1] = -s;
    a[2] = 0;
    a[3] = s;
    a[4] = c;
    a[5] = 0;
    a[6] = 0;
    a[7] = 0;
    a[8] = 0x1000;
    func_800AD6E0((MATRIX *)b, (MATRIX *)a);

    ((s32 *)out)[0] = ((s32 *)a)[0];
    ((s32 *)out)[1] = ((s32 *)a)[1];
    ((s32 *)out)[2] = ((s32 *)a)[2];
    ((s32 *)out)[3] = ((s32 *)a)[3];
    ((s32 *)out)[4] = ((s32 *)a)[4];
    return 0;
}

/**
 * @brief Poses every model: its bones from the current animation frame, then each bone's
 * matrix from its parent's, and draws it (func_800A6A80).
 */
int func_800ACBD4(u32 *ot, MATRIX *view) {
    u8 **slot = D_800D9630;
    u8 *inst;
    u8 *bone;
    u8 *parent;
    u8 *anim;
    s32 i;
    s32 j;
    s32 boneCount;
    u32 frame;
    u32 index;
    u32 extra;
    s32 flags;
    u8 b3;

    D_800D61A4 = ot;
    for (i = 0; i < 0x20; i++, slot++) {
        inst = *slot;
        if (inst == NULL || S32_AT(inst, 0) == -1) {
            continue;
        }
        flags = U8_AT(inst, 0x60);
        if (flags & 1) {
            continue;
        }
        if (S32_AT(inst, 0x58) != S32_AT(inst, 0x54)) {
            S32_AT(inst, 0x54) = S32_AT(inst, 0x58);
        } else {
            S32_AT(inst, 0x54) = S32_AT(inst, 0x5C);
        }
        if (flags & 8) {
            continue;
        }

        /* The frame's root position, then each bone's rotation. */
        frame = U16_AT(inst, 0x52) >> 4;
        boneCount = U16_AT(inst, 0xE);
        index = frame * boneCount;
        extra = frame * 4;
        if (U8_AT(inst, 0x72) & 4) {
            index *= 2;
            extra = 0;
        }
        anim = AT(S32_AT(inst, 8), index * 4 + extra);
        bone = (u8 *)S32_AT(inst, 4);
        S32_AT(bone, 4) = S32_AT(anim, 0);
        S16_AT(bone, 8) = S16_AT(anim, 4) + S16_AT(inst, 0x62);
        anim += 8;
        bone += 0x40;
        j = 0;
        do {
            flags = U8_AT(inst, 0x60);
            /* A bone that is fixed, or that the instance's flags hold still, keeps its
             * rotation. */
            if (!(S32_AT(bone, 0x34) & 1) && !(j == U8_AT(inst, 0x70) && (flags & 2))
                && !(j == U8_AT(inst, 0x71) && (flags & 4))
                && !(j == U8_AT(inst, 0x73) && (flags & 0x20))) {
                if (U8_AT(inst, 0x72) & 4) {
                    S32_AT(bone, 0xC) = S32_AT(anim, 0);
                    S16_AT(bone, 0x10) = S32_AT(anim, 4);
                    anim += 4;
                } else {
                    /* Three 10-bit angles: a byte each, and two more bits each in the fourth. */
                    b3 = anim[3];
                    S32_AT(bone, 0xC) = (anim[0] << 2) | ((b3 << 10) & 0xC00) | (anim[1] << 18) |
                                        (((u32)b3 << 24) & 0xC000000);
                    S16_AT(bone, 0x10) = (anim[2] << 2) | ((b3 << 6) & 0xC00);
                }
            }
            anim += 4;
            bone += 0x40;
            j++;
        } while (j != boneCount);

        /* The model's matrix, then each bone's from its parent's. */
        gte_SetRotMatrix(view);
        gte_SetTransMatrix(view);
        inst = *slot;
        gte_ldv0(AT(inst, 0x10));
        gte_rtps();
        gte_stlvnl(AT(inst, 0x44));
        func_800AD570((SVECTOR *)AT(inst, 0x18), (MATRIX *)AT(inst, 0x30));
        func_800AD6E0(view, (MATRIX *)AT(inst, 0x30));

        gte_SetRotMatrix(AT(inst, 0x30));
        gte_SetTransMatrix(AT(inst, 0x30));
        bone = (u8 *)S32_AT(inst, 4);
        gte_ldv0(AT(bone, 4));
        gte_mvmva(1, 0, 0, 0, 0);
        gte_stlvnl(AT(bone, 0x28));
        S32_AT(bone, 4) = 0;
        S32_AT(bone, 8) = 0;
        func_800AD570((SVECTOR *)AT(bone, 0xC), (MATRIX *)AT(bone, 0x14));
        func_800AD6E0((MATRIX *)AT(inst, 0x30), (MATRIX *)AT(bone, 0x14));

        j = 1;
        do {
            bone = (u8 *)S32_AT(inst, 4) + j * 0x40;
            parent = (u8 *)S32_AT(inst, 4) + U16_AT(bone, 0) * 0x40;
            gte_SetRotMatrix(AT(parent, 0x14));
            gte_SetTransMatrix(AT(parent, 0x14));
            /* The parent's vector: a bone starts at the end of its parent. */
            gte_ldv0(AT(parent, 4));
            gte_rtps();
            gte_stlvnl(AT(bone, 0x28));
            func_800AD570((SVECTOR *)AT(bone, 0xC), (MATRIX *)AT(bone, 0x14));
            func_800AD6E0((MATRIX *)AT(parent, 0x14), (MATRIX *)AT(bone, 0x14));
            j++;
        } while (j != U16_AT(inst, 0xE));

        D_800D8726 = U8_AT(inst, 0x61);
        /* The asm also loads a halfword from address 0x40 here and never uses it. */
        func_800A6A80(ot, view, slot, 0);
    }
    return 0;
}

/* Projects count vertices, three at a time: screen positions to sxy, depths to sz. */
int func_800AD048(SVECTOR *v, u32 *sxy, s16 *sz, s32 count) {
    s32 i;
    s32 z1;
    s32 z2;
    s32 z3;

    for (i = 0; i - count < 0; i += 3) {
        gte_ldv3c(v);
        gte_rtpt();
        gte_stsxy3c(sxy);
        gte_stsz3(&z1, &z2, &z3);
        sz[0] = z1;
        sz[1] = z2;
        sz[2] = z3;
        v += 3;
        sxy += 3;
        sz += 3;
    }
    return 0;
}

/* The depth of a primitive moved by its bias byte (0x7F: none) and D_800D8726's scale, then
 * the primitive linked into the ordering table at that depth. The depth goes in *order, or 0
 * when the primitive isn't drawn. */
static void linkAtDepth(u8 *prim, u16 *order, s32 otz) {
    s32 bias = S16_AT(prim, 0x1E) - 0x7F;
    s32 scale = D_800D8726;
    u32 *entry;
    u32 head;

    if (bias != 0) {
        otz -= (bias * (bias > 0 ? scale & 0xF : scale >> 4)) >> 4;
    }
    if (otz <= 0 || otz - 0xFFA >= 0) {
        return;
    }
    *order = otz;
    entry = D_800D61A4 + otz;
    head = *entry;
    S32_AT(prim, 0) = (S32_AT(prim, 0) & 0xFF000000) | (head & 0xFFFFFF);
    *entry = (head & 0xFF000000) | ((u32)prim & 0xFFFFFF);
}

/* Fills and links a POLY_FT3 (0x20 bytes) for each front-facing triangle (0x18 bytes: three
 * vertex indices first). */
int func_800AD0E8(u8 *prim, s16 *tri, u16 *order, s32 count) {
    s32 nclip;
    s32 otz;
    u32 a;
    u32 b;
    u32 c;

    for (; --count >= 0; prim += 0x20, tri = (s16 *)AT(tri, 0x18), order++) {
        a = D_800D96B0[tri[0]];
        b = D_800D96B0[tri[1]];
        c = D_800D96B0[tri[2]];
        gte_ldsxy3(a, b, c);
        gte_nclip();
        *order = 0;
        gte_stopz(&nclip);
        if (nclip <= 0) {
            continue;
        }
        gte_ldsz3((s16)D_800D6720[tri[0]], (s16)D_800D6720[tri[1]], (s16)D_800D6720[tri[2]]);
        S32_AT(prim, 0x8) = a;
        S32_AT(prim, 0x10) = b;
        gte_avsz3();
        S32_AT(prim, 0x18) = c;
        gte_stotz(&otz);
        linkAtDepth(prim, order, otz);
    }
    return 0;
}

/* The same for POLY_FT4s (0x28 bytes) and quads (0x1C bytes: four vertex indices first). A
 * quad is drawn unless both its halves face away. */
int func_800AD300(u8 *prim, s16 *quad, u16 *order, s32 count) {
    s32 nclip0;
    s32 nclip1;
    s32 otz;
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    for (; --count >= 0; prim += 0x28, quad = (s16 *)AT(quad, 0x1C), order++) {
        a = D_800D96B0[quad[0]];
        b = D_800D96B0[quad[1]];
        c = D_800D96B0[quad[2]];
        d = D_800D96B0[quad[3]];
        gte_ldsxy3(a, b, c);
        gte_nclip();
        gte_stopz(&nclip0);
        gte_ldsxy3(b, d, c);
        gte_nclip();
        gte_stopz(&nclip1);
        *order = 0;
        if ((nclip0 & nclip1) < 0) {
            continue;
        }
        S32_AT(prim, 0x8) = a;
        S32_AT(prim, 0x10) = b;
        S32_AT(prim, 0x18) = c;
        S32_AT(prim, 0x20) = d;
        gte_ldsz4((s16)D_800D6720[quad[0]], (s16)D_800D6720[quad[1]], (s16)D_800D6720[quad[2]],
                  (s16)D_800D6720[quad[3]]);
        gte_avsz4();
        gte_stotz(&otz);
        linkAtDepth(prim, order, otz);
    }
    return 0;
}
