/**
 * @file effect_116.c
 * @brief Quezacotl Summon (Thunder Storm)
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_116.h"
#include "effect/effect_116_30F0.h"

// The mesh stream has one count word for each kind of primitive, and the first six kinds are skipped.
#define FUNC_80190FC0_SKIPPED_COUNTS 6

extern D_801B364C_Struct *D_801B364C;

static void func_801900A0(s32 arg0);

static EffectTri *func_801905E8(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static EffectTri *func_80190A80(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3);

static func_800B2A84_List *func_80190000(EffectAnimSet *arg0) {
    return func_8019B25C(arg0);
}

static void func_80190020(void) {
    func_800C5338(0x1);
}

void func_80190040(void) {
    func_800C5338(0);
}

void func_80190060(D_801B364C_Struct *arg0) {
    D_801B364C = arg0;
    D_801B364C->unk0 = 0;
    D_801B364C->unk1 = 0;
    D_801B364C->unk3 = D_801B364C->unk4 = 0;
    D_801B364C->unk2 = 1;
    D_8019B3C8 = 0;
}

static void func_801900A0(s32 arg0) {
    D_801B364C_Entry *entry = &D_801B364C->unk8[D_801B364C->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B364C->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B364C->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B364C->unk2);
        D_801B364C->unk1 = entry->unk0 - 3;
    } else if (entry->unk0 == 16) {
        func_800BB084(D_801B3648->unk2C6A4);
        func_800BB084(D_801B3648->unk348C4);
        func_800BB084(D_801B3648->unk38AE4);
        D_801B364C->unk1 = 0;
    } else {
        D_801B364C->unk1 = 0;
    }
    D_801B364C->unk4++;
    D_801B364C->unk0 = 0;
}

void func_801901C0(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B364C_Struct *queue = D_801B364C;
    D_801B364C_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801901F8(void) {
    D_801B364C_Entry *entry;

    if (D_801B364C->unk0 == 0) {
        if (D_801B364C->unk4 < D_801B364C->unk3) {
            entry = &D_801B364C->unk8[D_801B364C->unk4];
            if (D_801B364C->unk1 != 0) {
                D_801B364C->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801900A0);
                D_801B364C->unk0 = 1;
            }
        } else if (D_801B364C->unk1 != 0) {
            D_801B364C->unk1--;
        }
    }
}

s32 func_801902A4(void) {
    if (D_801B364C->unk3 != D_801B364C->unk4 || D_801B364C->unk0 != 0 || D_801B364C->unk2 == 0 || D_801B364C->unk1 != 0) {
        func_801901F8();
        func_80190020();
        D_8019B3C8 = 1;
        return 1;
    }
    func_80190040();
    D_8019B3C8 = 0;
    D_801B364C->unk3 = D_801B364C->unk4 = 0;
    D_801B364C->unk2 = 1;
    return 0;
}

s32 func_8019035C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B364C->unk4 && D_801B364C->unk2 != 0 && D_801B364C->unk1 == 0) || arg0 + 1 < D_801B364C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801901F8();
    }
    if (passed != 0) {
        func_80190040();
    } else {
        func_80190020();
    }
    D_8019B3C8 = passed == 0;
    return passed;
}

s32 func_8019041C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B364C->unk4 && D_801B364C->unk2 != 0 && D_801B364C->unk1 == 0) || arg0 + 1 < D_801B364C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801901F8();
    }
    return passed;
}

void func_801904B0(void) {
    s32 i;

    for (i = 0; i < D_801B1770->anims->unk010; i++) {
        D_800EF2D0[D_801B1770->anims->parts[i].half[0].unk0].flags |= BATTLE_SLOT_FLAG_UNK04;
    }
}

void func_8019054C(void) {
    s32 i;

    for (i = 0; i < D_801B1770->anims->unk010; i++) {
        D_800EF2D0[D_801B1770->anims->parts[i].half[0].unk0].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
}

static EffectTri *func_801905E8(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexTri *entry;
    EffectGouraudTexTri *tri;
    EffectGouraudTexTri *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 v0;
    s32 v1;
    s32 v2;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    entry = (EffectEmitGouraudTexTri *)next;
    for (i = 0, tri = (EffectGouraudTexTri *)arg3; i < count; i++, entry++) {
        // The do/while (0) makes gcc count these uses of verts as one loop deeper, so
        // verts is given its register before i, as in the original.
        do {
            gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[(u16)entry->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(tri, 9);
        tri->rgb0 = entry->colour0;
        tri->uv0.word = entry->uv0;
        tri->uv1.word = entry->uv1;
        tri->uv2.word = entry->idx2uv2 >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            reject = 0;
            gte_stsxy3(&tri->x0, &tri->x1, &tri->x2);
            gte_avsz3();
            if (tri->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (tri->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (tri->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (tri->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (tri->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (tri->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                gte_stotz(&arg0->unk30);
                if (arg0->unkC != 0) {
                    gte_ldfcb(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
                    gte_ldrgb3(&entry->colour1, &entry->colour2, &tri->rgb0);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&tri->rgb1, &tri->rgb2, &tri->rgb0);
                } else {
                    tri->rgb1 = entry->colour1;
                    tri->rgb2 = entry->colour2;
                }
                v0 = tri->uv0.byte[1] + arg0->unk12;
                v1 = tri->uv1.byte[1] + arg0->unk12;
                v2 = tri->uv2.byte[1] + arg0->unk12;
                if ((v0 | v1 | v2) > 0xFF) {
                    tri->uv0.byte[1] = v0 - arg0->unk1C.h;
                    tri->uv1.byte[1] = v1 - arg0->unk1C.h;
                    tri->uv2.byte[1] = v2 - arg0->unk1C.h;
                } else {
                    tri->uv0.byte[1] = v0;
                    tri->uv1.byte[1] = v1;
                    tri->uv2.byte[1] = v2;
                }
                ot = &arg1[arg0->unk30 >> arg2];
                prim = tri;
                tri++;
                twin = (DR_TWIN *)tri;
                tri = (EffectGouraudTexTri *)(twin + 1);
                setTexWindow(twin, &arg0->unk14);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)tri;
                tri = (EffectGouraudTexTri *)(twin + 1);
                setTexWindow(twin, &arg0->unk1C);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk24 = (s32 *)entry;
    return (EffectTri *)tri;
}

static EffectTri *func_80190A80(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitGouraudTexQuad *entry;
    EffectGouraudTexQuad *quad;
    EffectGouraudTexQuad *prim;
    DR_TWIN *twin;
    u32 *ot;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    s32 count;
    s32 reject;
    s32 i;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;

    cursor = arg0->unk24;
    verts = arg0->unk4;
    count = cursor[0];
    next = cursor + 1;
    arg0->unk24 = next;
    entry = (EffectEmitGouraudTexQuad *)next;
    for (i = 0, quad = (EffectGouraudTexQuad *)arg3; i < count; i++, entry++) {
        gte_ldv3(&verts[entry->idx0], &verts[entry->idx1], &verts[entry->idx2]);
        gte_rtpt();
        setlen(quad, 12);
        quad->rgb0 = entry->colour0;
        quad->uv0.word = entry->uv0;
        quad->uv1.word = entry->uv1;
        quad->uv2.word = entry->uv23;
        quad->uv3.word = quad->uv2.word >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            reject = 0;
            gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
            gte_ldv0(&verts[entry->idx3]);
            gte_rtps();
            if (quad->x0 >= EFFECT_EMIT_CLIP_X) {
                reject = EFFECT_CLIP_X0;
            }
            if (quad->x1 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X1;
            }
            if (quad->x2 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X2;
            }
            if (quad->y0 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y0;
            }
            if (quad->y1 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y1;
            }
            if (quad->y2 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&quad->x3);
            gte_avsz4();
            if (quad->x3 >= EFFECT_EMIT_CLIP_X) {
                reject |= EFFECT_CLIP_X3;
            }
            if (quad->y3 >= EFFECT_EMIT_CLIP_Y) {
                reject |= EFFECT_CLIP_Y3;
            }
            if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk30);
                if (arg0->unkC != 0) {
                    gte_ldfcb(arg0->unk8.r, arg0->unk8.g, arg0->unk8.b);
                    gte_ldrgb3(&entry->colour1, &entry->colour2, &entry->colour3);
                    gte_lddp(arg0->unkC);
                    gte_dpct();
                    gte_strgb3(&quad->rgb1, &quad->rgb2, &quad->rgb3);
                    gte_ldrgb(&quad->rgb0);
                    gte_dpcs();
                    gte_strgb(&quad->rgb0);
                } else {
                    quad->rgb1 = entry->colour1;
                    quad->rgb2 = entry->colour2;
                    quad->rgb3 = entry->colour3;
                }
                v0 = quad->uv0.byte[1] + arg0->unk12;
                v1 = quad->uv1.byte[1] + arg0->unk12;
                v2 = quad->uv2.byte[1] + arg0->unk12;
                v3 = quad->uv3.byte[1] + arg0->unk12;
                if ((v0 | v1 | v2 | v3) > 0xFF) {
                    quad->uv0.byte[1] = v0 - arg0->unk1C.h;
                    quad->uv1.byte[1] = v1 - arg0->unk1C.h;
                    quad->uv2.byte[1] = v2 - arg0->unk1C.h;
                    quad->uv3.byte[1] = v3 - arg0->unk1C.h;
                } else {
                    quad->uv0.byte[1] = v0;
                    quad->uv1.byte[1] = v1;
                    quad->uv2.byte[1] = v2;
                    quad->uv3.byte[1] = v3;
                }
                ot = &arg1[arg0->unk30 >> arg2];
                prim = quad;
                quad++;
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk14);
                addPrim(ot, twin);
                addPrim(ot, prim);
                twin = (DR_TWIN *)quad;
                quad = (EffectGouraudTexQuad *)(twin + 1);
                setTexWindow(twin, &arg0->unk1C);
                addPrim(ot, twin);
            }
        }
    }
    arg0->unk24 = (s32 *)entry;
    return (EffectTri *)quad;
}

EffectTri *func_80190FC0(func_80190FC0_arg0 *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    arg0->unk24 = (s32 *)((u8 *)arg0->unk0 + *arg0->unk0) + FUNC_80190FC0_SKIPPED_COUNTS;
    arg3 = func_801905E8(arg0, arg1, arg2, arg3);
    return func_80190A80(arg0, arg1, arg2, arg3);
}
