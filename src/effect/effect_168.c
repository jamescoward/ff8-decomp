/**
 * @file effect_168.c
 * @brief Sleeping Gas
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/emit_mode.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "effect/effect_168.h"

#define D_801CE630_COUNT 1
#define D_801CE650_COUNT 100
#define D_801CDB58_COUNT 122
#define D_801D3550_COUNT 16
#define D_801D3710_COUNT 61
#define D_801D55A0_COUNT 100
#define D_801D5F00_COUNT 50
#define D_801CAD08_COUNT 274

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801CE630_Node;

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
} D_801CE650_Node;

typedef struct {
    /** 0x00 */ SVECTOR *unk0;
    /** 0x04 */ SVECTOR *unk4;
} D_801D3180_Entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} D_801D3550_Entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
} D_801D3710_Entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D55A0_Entry;

#define D_801D55A0_UNK0_FLAG_1 0x1

// Like EffectTexQuad, without its last word.
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 rgb;
    /** 0x08 */ u16 x0;
    /** 0x0A */ u16 y0;
    /** 0x0C */ EffectPrimUV uv0;
    /** 0x10 */ u16 x1;
    /** 0x12 */ u16 y1;
    /** 0x14 */ EffectPrimUV uv1;
    /** 0x18 */ u16 x2;
    /** 0x1A */ u16 y2;
    /** 0x1C */ EffectPrimUV uv2;
    /** 0x20 */ u16 x3;
    /** 0x22 */ u16 y3;
    /** 0x24 */ EffectPrimUV uv3;
} func_801A0128_prim; /* 0x28 */

extern EffectAnimSet *D_801CE620;
extern s32 D_801CE624;
extern s32 D_801CE628;
extern D_801CE630_Node D_801CE630[D_801CE630_COUNT];
extern func_800B2A84_List D_801CE640;
extern D_801CE650_Node D_801CE650[D_801CE650_COUNT];
extern func_800B2A84_List D_801CF460;
extern u8 *D_801CF470;
extern u8 *D_801CF474;
extern SVECTOR D_801CF480[D_801D3550_COUNT][D_801CDB58_COUNT];
extern D_801D3180_Entry D_801D3180[D_801CDB58_COUNT];
extern D_801D3550_Entry D_801D3550[D_801D3550_COUNT];
extern D_801D3710_Entry D_801D3710[D_801D3550_COUNT][D_801D3710_COUNT];
extern SVECTOR D_801D5590;
extern SVECTOR D_801D5598;
extern D_801D55A0_Entry D_801D55A0[D_801D55A0_COUNT];
extern D_801D55A0_Entry D_801D5F00[D_801D5F00_COUNT];
extern SVECTOR D_801D63B0[][D_801CAD08_COUNT];
extern BattleSpriteAnim D_801CAB54;
extern s32 D_801CAD00[];
extern SVECTOR D_801CAD08[D_801CAD08_COUNT];
extern SVECTOR D_801CD2C0[D_801CAD08_COUNT];
extern s32 D_801CDB50[];
extern SVECTOR D_801CDB58[D_801CDB58_COUNT];
extern u8 D_801CE4E8[];
extern VECTOR D_801CE610;
extern u8 D_801A21BC[];

#define D_801A2334_HALF 0x14000

extern u8 D_801A2334[];

static s32 func_801A214C(D_801CE630_Node *arg0);
static s32 func_801A1A34(D_801CE650_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CE630_Node *task;
    D_801CE650_Node *node;
    s32 i;

    D_801CF470 = D_801A2334;
    D_801CE620 = arg0;
    D_801CE624 = arg0->anims->parts->half[0].unk0;
    D_801CE628 = arg0->slot;
    func_800B2A00(&D_801CE640, D_801CE630, sizeof(D_801CE630_Node), D_801CE630_COUNT);
    task = func_800B2A84(&D_801CE640, func_801A214C);
    task->unkC = 0;
    func_800B2A00(&D_801CF460, D_801CE650, sizeof(D_801CE650_Node), D_801CE650_COUNT);
    node = func_800B2A84(&D_801CF460, func_801A1A34);
    node->unkC = 0;
    node->unkE = 0;
    for (i = 0; i < D_801D55A0_COUNT; i++) {
        D_801D55A0[i].unk0 = 0;
    }
    for (i = 0; i < D_801D5F00_COUNT; i++) {
        D_801D5F00[i].unk0 = 0;
    }
    func_800C3BE0(D_801A21BC);
    func_800BB084(D_801A2334);
    return &D_801CE640;
}

static EffectTri *func_801A0128(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    EffectEmitTexQuad *quad;
    func_801A0128_prim *prim;
    s32 *cursor;
    s32 *next;
    u32 *verts;
    u32 colour;
    u32 uv;
    s32 count;
    s32 reject;
    s32 i;

    i = 0;
    prim = (func_801A0128_prim *)arg3;
    cursor = arg0->cursor;
    verts = arg0->verts;
    count = cursor[0];
    next = cursor + 1;
    arg0->cursor = next;
    quad = (EffectEmitTexQuad *)next;
    if (count > 0) {
        do {
            gte_ldv3(&verts[quad->idx0], &verts[quad->idx1],
                     &verts[quad->idx2]);
            gte_rtpt();
            setlen(prim, 9);
            colour = quad->colour;
            prim->rgb = colour;
            if (arg0->flags & EFFECT_EMIT_SEMITRANS) {
                prim->rgb = colour | EFFECT_PRIM_CODE(2);
            }
            if (arg0->flags & EFFECT_EMIT_OPAQUE) {
                prim->rgb &= ~EFFECT_PRIM_CODE(2);
            }
            prim->uv0.word = quad->uv0 + arg0->unk018;
            prim->uv1.word = quad->uv1 + arg0->unk018;
            uv = quad->uv23 + (arg0->unk018 + (arg0->unk018 << 16));
            prim->uv2.word = uv;
            prim->uv3.word = uv >> 16;
            gte_stflg(&arg0->gteFlag);
            if (!(arg0->gteFlag & EFFECT_GTE_OUT_OF_RANGE)) {
                gte_nclip();
                if (arg0->flags & EFFECT_EMIT_TPAGE_ADD) {
                    prim->uv1.h.id = prim->uv1.h.id + arg0->tpage;
                } else if (arg0->flags & EFFECT_EMIT_TPAGE_SET) {
                    prim->uv1.h.id = arg0->tpage;
                }
                if (arg0->flags & EFFECT_EMIT_CLUT_ADD) {
                    prim->uv0.h.id = prim->uv0.h.id + arg0->clut;
                } else if (arg0->flags & EFFECT_EMIT_CLUT_SET) {
                    prim->uv0.h.id = arg0->clut;
                }
                reject = 0;
                gte_stopz(&arg0->nclip);
                if (arg0->nclip != 0 &&
                    (arg0->nclip >= 0 || (arg0->flags & EFFECT_EMIT_TWO_SIDED))) {
                    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                    gte_ldv0(&verts[quad->idx3]);
                    gte_rtps();
                    if (prim->x0 >= EFFECT_EMIT_CLIP_X) {
                        reject = EFFECT_CLIP_X0;
                    }
                    if (prim->x1 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X1;
                    }
                    if (prim->x2 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X2;
                    }
                    if (prim->y0 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y0;
                    }
                    if (prim->y1 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y1;
                    }
                    if (prim->y2 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y2;
                    }
                    gte_stsxy(&prim->x3);
                    gte_avsz4();
                    if (prim->x3 >= EFFECT_EMIT_CLIP_X) {
                        reject |= EFFECT_CLIP_X3;
                    }
                    if (prim->y3 >= EFFECT_EMIT_CLIP_Y) {
                        reject |= EFFECT_CLIP_Y3;
                    }
                    if ((reject & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                        (reject & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                        gte_stotz(&arg0->otz);
                        if (arg0->flags & EFFECT_EMIT_DEPTH_CUE) {
                            gte_ldrgb(&prim->rgb);
                            gte_lddp(arg0->depth);
                            gte_dpcs();
                            gte_strgb(&prim->rgb);
                        }
                        addPrim(&arg1[arg0->otz >> arg2], prim);
                        prim++;
                    }
                }
            }
            do {
                i++;
            } while (0);
            quad++;
        } while (i < count);
    }
    arg0->cursor = (s32 *)quad;
    return (EffectTri *)prim;
}

EffectTri *func_801A0514(EffectPrimBuild *arg0, u32 *arg1, s32 arg2, EffectTri *arg3) {
    if (!(arg0->flags & EFFECT_EMIT_UNK2000)) {
        arg0->verts = (u32 *)(arg0->stream + 2);
    }
    arg0->cursor = (s32 *)((u8 *)arg0->stream + arg0->stream[0]);
    if (!(arg0->flags & EFFECT_EMIT_UNK1000)) {
        arg0->unk018 = 0;
    }
    gte_SetFarColor(arg0->r, arg0->g, arg0->b);
    arg0->cursor += 3;
    return func_801A0128(arg0, arg1, arg2, arg3);
}

static void func_801A05AC(void) {
    SVECTOR *from = D_801CDB58;
    SVECTOR *to = D_801CF480[0];
    D_801D3180_Entry *entry = D_801D3180;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < D_801CDB58_COUNT / 2; i++) {
        for (j = 0; j < 2; j++) {
            entry->unk0 = from++;
            entry->unk4 = to++;
            entry++;
        }
    }
    count = D_801CDB58_COUNT;
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (D_801D3180[i].unk0->vz < D_801D3180[j].unk0->vz) {
                // The original swaps the pointers with exclusive ors, as words.
                D_801D3180[i].unk0 = (SVECTOR *)((u32)D_801D3180[i].unk0 ^ (u32)D_801D3180[j].unk0);
                D_801D3180[j].unk0 = (SVECTOR *)((u32)D_801D3180[j].unk0 ^ (u32)D_801D3180[i].unk0);
                D_801D3180[i].unk0 = (SVECTOR *)((u32)D_801D3180[i].unk0 ^ (u32)D_801D3180[j].unk0);
                D_801D3180[i].unk4 = (SVECTOR *)((u32)D_801D3180[i].unk4 ^ (u32)D_801D3180[j].unk4);
                D_801D3180[j].unk4 = (SVECTOR *)((u32)D_801D3180[j].unk4 ^ (u32)D_801D3180[i].unk4);
                D_801D3180[i].unk4 = (SVECTOR *)((u32)D_801D3180[i].unk4 ^ (u32)D_801D3180[j].unk4);
            }
        }
    }
}

static void func_801A06C8(s32 arg0) {
    D_801D3710_Entry *out = D_801D3710[arg0];
    D_801D3550_Entry *entry = &D_801D3550[arg0];
    s32 reachX;
    s32 reachZ;
    s32 i;

    reachX = entry->unkE;
    reachZ = entry->unk18;
    entry->unkC = entry->unk8;
    entry->unk16 = entry->unk12;
    for (i = 0; i < D_801D3710_COUNT; i++) {
        out->unk0 = rsin(entry->unk8) * reachX >> 12;
        reachX += entry->unk10;
        entry->unk8 += entry->unkA;
        entry->unkA -= entry->unkA >> 5;
        out->unk4 = rsin(entry->unk12) * reachZ >> 12;
        reachZ += entry->unk14;
        out++;
    }
    entry->unk8 = entry->unkC + 100;
    entry->unk12 = entry->unk16;
}

static s32 func_801A07E8(D_801CE650_Node *arg0) {
    SVECTOR shift;
    D_801D3180_Entry *entry;
    D_801D3710_Entry *wave;
    SVECTOR *out;
    s32 index;
    s32 count;
    s32 offset;
    s32 i;
    s32 j;

    entry = D_801D3180;
    index = arg0->unkE;
    count = D_801D3550[index].unk0;
    offset = index * D_801CDB58_COUNT;
    wave = D_801D3710[index];
    for (i = 0; i < count; i++) {
        shift.vx = wave[i].unk0;
        shift.vz = wave[i].unk4;
        for (j = 0; j < 2; j++) {
            out = &entry->unk4[offset];
            out->vx = entry->unk0->vx + shift.vx;
            out->vy = entry->unk0->vy + (shift.vx >> 1);
            out->vz = entry->unk0->vz + shift.vz;
            entry++;
        }
    }
    shift = *out;
    for (; i < D_801D3710_COUNT; i++) {
        for (j = 0; j < 2; j++) {
            out = &entry->unk4[offset];
            *out = shift;
            entry++;
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    D_801D3550[index].unk0 += D_801D3550[index].unk4;
    if (D_801D3550[index].unk0 > D_801D3710_COUNT) {
        D_801D3550[index].unk0 = D_801D3710_COUNT;
    }
    return 0;
}

static s32 func_801A09B4(D_801CE650_Node *arg0) {
    SVECTOR unused;
    MATRIX m;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 length;
    s16 size;

    func_801A06C8(arg0->unkE);
    func_801A07E8(arg0);
    dir.vx = arg0->unk10.vx - D_801D5590.vx;
    dir.vy = arg0->unk10.vy - D_801D5590.vy;
    dir.vz = arg0->unk10.vz - D_801D5590.vz;
    length = SquareRoot0(VectorNormal(&dir, &dir));
    func_800C6F88(func_800C6EAC(&D_801CE610, &dir, &axis), &m, &axis);
    m.t[0] = D_801D5590.vx;
    m.t[1] = D_801D5590.vy;
    m.t[2] = D_801D5590.vz;
    size = arg0->unk1C;
    scale.vx = scale.vy = size;
    scale.vy += size >> 1;
    scale.vz = length * ONE / 1600;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CDB50;
    prim->unk04 = (s32 *)D_801CF480[arg0->unkE];
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC < 24) {
        prim->depth = ONE - arg0->unkC * 170;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 52) {
        prim->depth = (arg0->unkC - 52) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CF474 = (u8 *)func_801A0514((EffectPrimBuild *)prim, D_800FA5E8->ot, 2, (EffectTri *)D_801CF474);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

static s32 func_801A0C2C(D_801CE650_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unk20 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk20--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 24) {
        prim->depth = (arg0->unkC - 24) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CF474 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CF474);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    arg0->unkC++;
    return (arg0->unkC > 31) * 2;
}

static s32 func_801A0E10(D_801CE650_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    SVECTOR *from;
    SVECTOR *to;
    s32 weight;
    s32 index;
    s32 i;

    if (arg0->unk20 > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk20--;
        return 0;
    }
    rot.vx = 0;
    rot.vy = arg0->unk18;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CAD00;
    prim->unk08.word = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    if (arg0->unkC < 4) {
        prim->depth = ONE - (arg0->unkC << 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 24) {
        prim->depth = (arg0->unkC - 24) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    weight = rsin(arg0->unkC << 5);
    from = D_801CAD08;
    to = D_801CD2C0;
    index = arg0->unkE;
    for (i = 0; i < D_801CAD08_COUNT; i++, from++, to++) {
        D_801D63B0[index][i].vx = from->vx + ((to->vx - from->vx) * weight >> 12);
        D_801D63B0[index][i].vy = from->vy + ((to->vy - from->vy) * weight >> 12);
        D_801D63B0[index][i].vz = from->vz + ((to->vz - from->vz) * weight >> 12);
    }
    prim->unk04 = (s32 *)D_801D63B0[index];
    D_801CF474 = (u8 *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CF474);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 16;
    arg0->unkC++;
    return (arg0->unkC > 31) * 2;
}

static s32 func_801A1108(D_801CE650_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CAB54;
    active = 0;
    for (i = 0; i < D_801D55A0_COUNT; i++) {
        if (D_801D55A0[i].unk0 & arg0->unkE) {
            prim->frame = D_801D55A0[i].unk4;
            if (D_801D55A0[i].unk8.pad != 0) {
                if (arg0->unkC < D_801D55A0[i].unk10.pad) {
                    j = 128 / D_801D55A0[i].unk10.pad * arg0->unkC;
                    prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
                    j |= (j << 16) | (j << 8);
                    *(s32 *)&prim->colour = j;
                } else {
                    D_801D55A0[i].unk8.pad = 0;
                    prim->flags = 0;
                }
            } else {
                prim->flags = 0;
            }
            func_800C96E4(&D_801D55A0[i].unk8, D_801D55A0[i].unk6, -(D_801D55A0[i].unk6 >> 4));
            D_801CF474 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF474);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D55A0[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D55A0[i].unk0 = 0;
                } else {
                    active++;
                    D_801D55A0[i].unk8.vx += D_801D55A0[i].unk10.vx;
                    D_801D55A0[i].unk8.vy += D_801D55A0[i].unk10.vy;
                    D_801D55A0[i].unk8.vz += D_801D55A0[i].unk10.vz;
                    D_801D55A0[i].unk10.vy -= D_801D55A0[i].unk10.vy >> 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 2 && arg0->unkC < 35) {
        dir.vx = arg0->unk10.vx - D_801D5590.vx;
        dir.vy = arg0->unk10.vy - D_801D5590.vy;
        dir.vz = arg0->unk10.vz - D_801D5590.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801D55A0_COUNT; j++) {
                if (D_801D55A0[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D55A0_COUNT) {
                break;
            }
            D_801D55A0[j].unk0 = arg0->unkE;
            D_801D55A0[j].unk4 = 0;
            D_801D55A0[j].unk6 = rand() % 2560 + 0x600;
            D_801D55A0[j].unk8.vx = arg0->unk10.vx + (rand() % 1000 - 500);
            D_801D55A0[j].unk8.vy = arg0->unk10.vy - rand() % 300;
            D_801D55A0[j].unk8.vz = arg0->unk10.vz + (rand() % 1000 - 500);
            D_801D55A0[j].unk10.vy = -(rand() % 70 + 50);
            if (arg0->unkC < 16) {
                D_801D55A0[j].unk8.pad = 1;
                D_801D55A0[j].unk10.pad = 16 - arg0->unkC;
            } else {
                D_801D55A0[j].unk8.pad = 0;
            }
            speed = rand() % 20 + 20;
            D_801D55A0[j].unk10.vx = speed * dir.vx >> 12;
            D_801D55A0[j].unk10.vz = speed * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1614(D_801CE650_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 speed;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CAB54;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801D5F00_COUNT; i++) {
        if (D_801D5F00[i].unk0 & D_801D55A0_UNK0_FLAG_1) {
            prim->frame = D_801D5F00[i].unk4;
            func_800C96E4(&D_801D5F00[i].unk8, D_801D5F00[i].unk6, -(D_801D5F00[i].unk6 >> 3));
            D_801CF474 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF474);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D5F00[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D5F00[i].unk0 = 0;
                } else {
                    active++;
                    D_801D5F00[i].unk8.vx += D_801D5F00[i].unk10.vx;
                    D_801D5F00[i].unk8.vy--;
                    D_801D5F00[i].unk8.vz += D_801D5F00[i].unk10.vz;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 51) {
        func_800B3960(&D_800EF2D0[D_801CE628], 0xF0, 0x1000, &arg0->unk10);
        arg0->unk10.vy -= 160;
        dir.vx = D_801D5598.vx - arg0->unk10.vx;
        dir.vy = D_801D5598.vy - arg0->unk10.vy;
        dir.vz = D_801D5598.vz - arg0->unk10.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801D5F00_COUNT; j++) {
                if (D_801D5F00[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D5F00_COUNT) {
                break;
            }
            D_801D5F00[j].unk0 = D_801D55A0_UNK0_FLAG_1;
            D_801D5F00[j].unk4 = 0;
            D_801D5F00[j].unk6 = rand() % 2048 + 0x600;
            D_801D5F00[j].unk8 = arg0->unk10;
            D_801D5F00[j].unk8.vx += rand() % 100 - 50;
            D_801D5F00[j].unk8.vy += rand() % 100 - 50;
            D_801D5F00[j].unk8.vz += rand() % 100 - 50;
            speed = rand() % 25 + 15;
            D_801D5F00[j].unk10.vx = speed * dir.vx >> 12;
            D_801D5F00[j].unk10.vz = speed * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1A34(D_801CE650_Node *arg0) {
    VECTOR dir;
    D_801CE650_Node *node;
    D_801CE650_Node *cloud;
    s32 target;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801CE628], 0xF0, 0x1000, &D_801D5590);
        D_801D5590.vy -= 160;
        func_800B37E0(D_801CE620->unk002, &D_801D5598);
        dir.vx = D_801D5598.vx - D_801D5590.vx;
        dir.vy = D_801D5598.vy - D_801D5590.vy;
        dir.vz = D_801D5598.vz - D_801D5590.vz;
        i = SquareRoot0(VectorNormal(&dir, &dir));
        target = i * 3328 >> 12;
        D_801D5598.vx = D_801D5590.vx + (target * dir.vx >> 12);
        D_801D5598.vy = D_801D5590.vy + (target * dir.vy >> 12);
        D_801D5598.vz = D_801D5590.vz + (target * dir.vz >> 12);
        func_801A05AC();
    }
    if (arg0->unkC >= 6 && arg0->unkC < 12) {
        for (i = 0; i < 2; i++) {
            node = func_800B2A84(&D_801CF460, func_801A09B4);
            node->unkC = 0;
            node->unkE = arg0->unkE;
            node->unk10 = D_801D5598;
            node->unk10.vx += rand() % 5000 - 2500;
            node->unk10.vy = -(rand() % 1700 + 200);
            node->unk10.vz += rand() % 2500 - 1250;
            node->unk1C = rand() % 3328 + 0x500;
            D_801D3550[node->unkE].unk0 = D_801D3550[node->unkE].unk4 = 2;
            D_801D3550[node->unkE].unk8 = rand() % 4096;
            D_801D3550[node->unkE].unkA = rand() % 160 + 150;
            D_801D3550[node->unkE].unkE = 0;
            D_801D3550[node->unkE].unk10 = rand() % 20 + 5;
            D_801D3550[node->unkE].unk12 = 0x800;
            D_801D3550[node->unkE].unk14 = (rand() % 1024 + 1600) / D_801D3710_COUNT;
            D_801D3550[node->unkE].unk18 = rand() % 600 + 900;
            arg0->unkE++;
        }
    }
    if (arg0->unkC == 23) {
        for (i = 0; i < D_801CE620->anims->unk010; i++) {
            target = D_801CE620->anims->parts[i].half[0].unk0;
            cloud = func_800B2A84(&D_801CF460, func_801A1108);
            cloud->unkC = 0;
            cloud->unkE = 1 << i;
            func_800B3960(&D_800EF2D0[target], 0xF1, 0, &cloud->unk10);
            cloud->unk10.vy = D_800EF2D0[target].unk03C;
        }
    }
    if (arg0->unkC == 4) {
        node = func_800B2A84(&D_801CF460, func_801A1614);
        node->unkC = 0;
    }
    if (arg0->unkC == 60) {
        func_800C00D8(D_801CE620->anims->parts, D_801CE620->anims->unk010);
    }
    if (arg0->unkC >= 4 && arg0->unkC < 13) {
        func_800C6DB4((arg0->unkC - 4) * 192, 0x302060);
    } else if (arg0->unkC >= 62) {
        func_800C6DB4(0x600 - (arg0->unkC - 62) * 192, 0x302060);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801CE4E8, 0, 0x80);
    }
    arg0->unkC++;
    if (arg0->unkC < 71) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static s32 func_801A214C(D_801CE630_Node *arg0) {
    s32 done;

    D_801CF474 = (arg0->unkC & 1) ? D_801CF470 + D_801A2334_HALF : D_801CF470;
    done = (func_800B2B68(&D_801CF460) == 0) * 2;
    arg0->unkC++;
    return done;
}
