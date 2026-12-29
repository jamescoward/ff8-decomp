/**
 * @file effect_209.c
 * @brief "Sorceress" Spawn
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "psxsdk/libcd.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/inline_c.h"
#include "effect/lib/emit_common.h"
#include "effect/lib/emit_mode.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u32 unk20;
    /** 0x24 */ u16 unk24;
    /** 0x26 */ u16 unk26;
    /** 0x28 */ u32 unk28;
} func_801A1224_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ u32 unk20;
} func_801A0EFC_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
} func_801A0420_packet;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
} func_801A0138_packet;

extern u8 *D_801AE740;

extern func_800B2A84_List D_801AE72C;

extern func_800B2A84_List D_801AD90C;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} D_801AE72C_Node;

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ u32 unk58;
    /** 0x5C */ u32 unk5C;
} func_801A1E10_arg0;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ EffectPrimUV unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ EffectPrimUV unk18;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ u16 unk1E;
    /** 0x20 */ EffectPrimUV unk20;
    /** 0x24 */ u32 unk24;
} func_801A36C4_prim;

func_801A36C4_prim *func_801A19A8(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A15CC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A1224(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0EFC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0AFC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0760(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0420(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

func_801A36C4_prim *func_801A0138(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3);

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801AD90C_Node;

static s32 func_801A78F8(D_801AD90C_Node *arg0);

extern u8 *D_801AE73C;

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0000);

func_801A36C4_prim *func_801A0138(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTri *tri;
    func_801A0138_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A0138_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    tri = (EffectEmitTri *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[tri->idx2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 6);
        colour = tri->colour;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk10, &prim->unk14);
                gte_avsz3();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk10 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk12 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk18 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)tri;
    return (func_801A36C4_prim *)prim;
}

func_801A36C4_prim *func_801A0420(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitQuad *quad;
    func_801A0420_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A0420_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    quad = (EffectEmitQuad *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, quad++) {
        gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        gte_rtpt();
        setlen(prim, 7);
        colour = quad->colour;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk10, &prim->unk14);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk10 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk12 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->unk18);
                gte_avsz4();
                if (prim->unk18 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (prim->unk1A >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk1C = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)quad;
    return (func_801A36C4_prim *)prim;
}

func_801A36C4_prim *func_801A0760(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitTexTri *tri;
    func_801A36C4_prim *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    tri = (EffectEmitTexTri *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[(u16)tri->idx2uv2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 9);
        colour = tri->colour;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        prim->unk10.word = tri->uv0 + arg0->unk0.unk18;
        prim->unk18.word = tri->uv1 + arg0->unk0.unk18;
        prim->unk20.word = (tri->idx2uv2 >> 16) + arg0->unk0.unk18;
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_ADD) {
                prim->unk18.h.id = prim->unk18.h.id + arg0->unk0.unk10;
            } else if (arg0->unk0.flags & EFFECT_EMIT_TPAGE_SET) {
                prim->unk18.h.id = arg0->unk0.unk10;
            }
            if (arg0->unk0.flags & EFFECT_EMIT_CLUT_ADD) {
                prim->unk10.h.id = prim->unk10.h.id + arg0->unk0.cmd;
            } else if (arg0->unk0.flags & EFFECT_EMIT_CLUT_SET) {
                prim->unk10.h.id = arg0->unk0.cmd;
            }
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk14, &prim->unk1C);
                gte_avsz3();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk1C >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk1E >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_DEPTH_CUE) {
                        gte_ldrgb(&prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk24 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)tri;
    return prim;
}

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A0AFC);

func_801A36C4_prim *func_801A0EFC(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudTri *tri;
    func_801A0EFC_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A0EFC_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    tri = (EffectEmitGouraudTri *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, tri++) {

        do {
            gte_ldv3(&verts[tri->idx0], &verts[tri->idx1], &verts[tri->idx2]);
            gte_rtpt();
            setlen(prim, 8);
            colour = tri->colour0;
            prim->unk8 = colour;
            if (arg0->unk0.flags & EFFECT_EMIT_G_SEMITRANS) {
                prim->unk8 = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->unk0.flags & EFFECT_EMIT_G_OPAQUE) {
                prim->unk8 &= ~EFFECT_PRIM_CODE(2);
            }
            gte_stflg(&arg0->unk0.unk30);
        } while (0);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_G_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk14, &prim->unk1C);
                gte_avsz3();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk1C >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk1E >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                if ((reject & EFFECT_CLIP_TRI_X) != EFFECT_CLIP_TRI_X &&
                    (reject & EFFECT_CLIP_TRI_Y) != EFFECT_CLIP_TRI_Y) {
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&tri->colour1, &tri->colour2, &prim->unk8);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpct();
                        gte_strgb3(&prim->unk10, &prim->unk18, &prim->unk8);
                    } else {
                        prim->unk10 = tri->colour1;
                        prim->unk18 = tri->colour2;
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk20 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)tri;
    return (func_801A36C4_prim *)prim;
}

func_801A36C4_prim *func_801A1224(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    EffectEmitGouraudQuad *quad;
    func_801A1224_packet *prim;
    s32 *cursor;
    s32 *verts;
    u32 colour;
    s32 count;
    s32 reject;
    s32 i;

    cursor = arg0->unk0.unk20;
    verts = arg0->unk0.unk04;
    prim = (func_801A1224_packet *)arg3;
    count = cursor[0];
    arg0->unk0.unk20 = cursor + 1;

    quad = (EffectEmitGouraudQuad *)arg0->unk0.unk20;
    for (i = 0; i < count; i++, quad++) {

        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1], &verts[quad->idx2]);
        } while (0);
        gte_rtpt();
        setlen(prim, 10);
        colour = quad->colour0;
        prim->unk8 = colour;
        if (arg0->unk0.flags & EFFECT_EMIT_G_SEMITRANS) {
            prim->unk8 = colour | EFFECT_PRIM_CODE(2);
        }
        if (arg0->unk0.flags & EFFECT_EMIT_G_OPAQUE) {
            prim->unk8 &= ~EFFECT_PRIM_CODE(2);
        }
        gte_stflg(&arg0->unk0.unk30);
        if (!(arg0->unk0.unk30 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            gte_nclip();
            reject = 0;
            gte_stopz(&arg0->unk0.unk24);
            if (arg0->unk0.unk24 != 0 && (arg0->unk0.unk24 >= 0 || (arg0->unk0.flags & EFFECT_EMIT_G_TWO_SIDED))) {
                gte_stsxy3(&prim->unkC, &prim->unk14, &prim->unk1C);
                gte_ldv0(&verts[quad->idx3]);
                gte_rtps();
                if (prim->unkC >= EFFECT_EMIT_CLIP_X) {
                    reject = EFFECT_CLIP_X0;
                }
                if (prim->unk14 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X1;
                }
                if (prim->unk1C >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X2;
                }
                if (prim->unkE >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y0;
                }
                if (prim->unk16 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y1;
                }
                if (prim->unk1E >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y2;
                }
                gte_stsxy(&prim->unk24);
                gte_avsz4();
                if (prim->unk24 >= EFFECT_EMIT_CLIP_X) {
                    reject |= EFFECT_CLIP_X3;
                }
                if (prim->unk26 >= EFFECT_EMIT_CLIP_Y) {
                    reject |= EFFECT_CLIP_Y3;
                }
                if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                    (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                    gte_stotz(&arg0->unk0.unk2C);
                    if (arg0->unk0.flags & EFFECT_EMIT_G_DEPTH_CUE) {
                        gte_ldrgb3(&quad->colour1, &quad->colour2, &quad->colour3);
                        gte_lddp(arg0->unk0.depth);
                        gte_dpct();
                        gte_strgb3(&prim->unk10, &prim->unk18, &prim->unk20);
                        gte_ldrgb(&prim->unk8);
                        gte_dpcs();
                        gte_strgb(&prim->unk8);
                    } else {
                        prim->unk10 = quad->colour1;
                        prim->unk18 = quad->colour2;
                        prim->unk20 = quad->colour3;
                    }
                    prim->unk4 = arg0->unk58;
                    prim->unk28 = arg0->unk5C;
                    addPrim(&arg1[arg0->unk0.unk2C >> arg2], prim);
                    prim++;
                }
            }
        }
    }
    arg0->unk0.unk20 = (s32 *)quad;
    return (func_801A36C4_prim *)prim;
}

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A15CC);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A19A8);

static func_801A36C4_prim *func_801A1E10(func_801A1E10_arg0 *arg0, u32 *arg1, s32 arg2, func_801A36C4_prim *arg3) {
    arg0->unk0.unk04 = arg0->unk0.dispatch + 2;
    arg0->unk0.unk20 = (s32 *)((u8 *)arg0->unk0.dispatch + *arg0->unk0.dispatch);
    if (!(arg0->unk0.flags & BATTLE_EFFECT_PRIM_FLAG_UNK1000)) {
        arg0->unk0.unk18 = 0;
    }
    gte_ldfcb(arg0->unk0.unk08.bytes.bgR, arg0->unk0.unk08.bytes.bgG, arg0->unk0.unk08.bytes.bgB);
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0138(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0420(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0760(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0AFC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A0EFC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A1224(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A15CC(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    if (*arg0->unk0.unk20 != 0) {
        arg3 = func_801A19A8(arg0, arg1, arg2, arg3);
    } else {
        arg0->unk0.unk20++;
    }
    return arg3;
}

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A254C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A2B50);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A31E0);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A3A00);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A3C98);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A47E4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A4A90);

void func_801A4CE4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A4D14(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

static void func_801A4D48(CVECTOR arg0) {
    s32 i;

    D_800E3E80 = arg0;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].unk02C.cv = arg0;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A4DB4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A5068);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A51CC);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A53C4);

static void func_801A5658(MATRIX *arg0) {
    // The first eight elements are cleared as four packed words.
    *(s32 *)&arg0->m[0][0] = *(s32 *)&arg0->m[0][2] = *(s32 *)&arg0->m[1][1] = *(s32 *)&arg0->m[2][0] = 0;
    arg0->m[0][0] = arg0->m[1][1] = arg0->m[2][2] = ONE;
}

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A567C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A582C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A58A8);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A59D0);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A5E1C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A5FC4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A61D4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A63E4);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A659C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A6788);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A692C);

INCLUDE_ASM("asm/ovl/effect_209/nonmatchings/effect_209", func_801A709C);

static s32 func_801A78F8(D_801AD90C_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801AE73C, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A7950(D_801AE72C_Node *arg0) {
    D_801AE72C_Node *task;
    s32 count;

    D_801AE740 = (arg0->unkC & 1) ? D_801AE73C + 0x10000 : D_801AE73C;
    count = func_800B2B68(&D_801AE72C);
    if (count == 0) {
        task = func_800B2A84(&D_801AD90C, func_801A78F8);
        task->unkC = 0;
        task->unkE = 0;
    }
    arg0->unkC++;
    return (count == 0) * 2;
}
