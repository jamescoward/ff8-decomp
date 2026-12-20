#include "common.h"
#include "world.h"
#include "world/we_object6.h"
#include "world/we_object10.h"
#include "world/we_object9.h"
#include "world/we_object7.h"
#include "world/we_object5.h"
#include "psxsdk/libc.h"
#include "psxsdk/inline_c.h"
#include "world/we_object1.h"
#include "world/we_object4.h"
#include "world/we_object11.h"
#include "world/we_object2.h"
#include "world/we_object0.h"

#define SCRIPT_OP_FF01 0xFF01
#define SCRIPT_OP_FF02 0xFF02
#define SCRIPT_OP_FF03 0xFF03
#define SCRIPT_OP_FF04 0xFF04
#define SCRIPT_OP_FF05 0xFF05
#define SCRIPT_OP_FF06 0xFF06
#define SCRIPT_OP_FF07 0xFF07
#define SCRIPT_OP_FF09 0xFF09
#define SCRIPT_OP_FF0A 0xFF0A
#define SCRIPT_OP_FF0B 0xFF0B
#define SCRIPT_OP_FF0C 0xFF0C
#define SCRIPT_OP_FF0D 0xFF0D
#define SCRIPT_OP_FF0E 0xFF0E
#define SCRIPT_OP_FF0F 0xFF0F
#define SCRIPT_OP_FF10 0xFF10
#define SCRIPT_OP_FF11 0xFF11
#define SCRIPT_OP_FF12 0xFF12
#define SCRIPT_OP_FF16 0xFF16
#define SCRIPT_OP_FF17 0xFF17
#define SCRIPT_OP_FF18 0xFF18
#define SCRIPT_OP_FF19 0xFF19
#define SCRIPT_OP_FF1A 0xFF1A
#define SCRIPT_OP_FF1B 0xFF1B
#define SCRIPT_OP_FF1C 0xFF1C
#define SCRIPT_OP_FF1D 0xFF1D
#define SCRIPT_OP_FF1E 0xFF1E
#define SCRIPT_OP_FF20 0xFF20
#define SCRIPT_OP_FF21 0xFF21
#define SCRIPT_OP_FF22 0xFF22
#define SCRIPT_OP_FF25 0xFF25
#define SCRIPT_OP_FF27 0xFF27
#define SCRIPT_OP_FF29 0xFF29
#define SCRIPT_OP_FF2A 0xFF2A
#define SCRIPT_OP_FF2C 0xFF2C
#define SCRIPT_OP_FF2D 0xFF2D
#define SCRIPT_OP_FF2F 0xFF2F
#define SCRIPT_OP_FF30 0xFF30
#define SCRIPT_OP_FF31 0xFF31
#define SCRIPT_OP_FF32 0xFF32
#define SCRIPT_OP_FF33 0xFF33
#define SCRIPT_OP_FF34 0xFF34
#define SCRIPT_OP_FF35 0xFF35
#define SCRIPT_OP_FF38 0xFF38
#define SCRIPT_OP_FF39 0xFF39

#define FUNC_800AF004_STATE_0 0
#define FUNC_800AF004_STATE_1 1
#define FUNC_800AF004_STATE_2 2
#define FUNC_800AF004_MODE_1 1
#define FUNC_800AF004_MODE_2 2
#define FUNC_800AF004_MODE_3 3
#define FUNC_800AF004_MODE_4 4
#define FUNC_800AF004_MODE_5 5
#define FUNC_800AF004_MODE_6 6

#define FUNC_800AE0C8_UNK_5C 0x5C
#define FUNC_800AE0C8_UNK_5E 0x5E
#define FUNC_800B164C_UNK_3E 0x3E
#define FUNC_800B164C_UNK_1 1
#define FUNC_800B164C_UNK_2 2
#define FUNC_800B164C_UNK_3 3
#define FUNC_800B164C_UNK_4 4

#define FUNC_800B01A0_STATUS_UNSET -1 // the cell distance test passed, the screen test still decides
#define FUNC_800B01A0_MAX_CELL_DIST 6
#define FUNC_800B01A0_SCREEN_MIN_X -199
#define FUNC_800B01A0_SCREEN_MAX_X 520
#define FUNC_800B01A0_SCREEN_MIN_Y -29

#define FUNC_800AE31C_ACTOR_COUNT 2
#define FUNC_800AE31C_MODE_NONE 0xFF

#define FUNC_800B04CC_TYPE_LIMIT 6
#define FUNC_800B04CC_UNK11_4_VX 0x312
#define FUNC_800B04CC_SCR_Y_OFFSET 0x92

#define FUNC_800AF28C_SLOT_DIST_SQ_MAX (3000 * 3000)
#define FUNC_800AF28C_SLOT_ANGLE_MAX 0x200
#define FUNC_800AF28C_AXIS_LIMIT 46
#define FUNC_800AF28C_PARAM_SPECIAL_FFFF 0xFFFF
#define FUNC_800AF28C_PARAM_UNK30 0x30
#define FUNC_800AF28C_PARAM_UNK32 0x32
#define FUNC_800AF28C_UNK81_COUNT 2
#define FUNC_800AF28C_TRAIN_COUNT 7
#define FUNC_800B1BCC_ON_FOOT_COUNT 10
#define FUNC_800B1BCC_AMOUNT 3000
#define FUNC_800B1BCC_STR_4 4
#define FUNC_800B1BCC_STR_5 5
#define FUNC_800B1BCC_STR_6 6
#define FUNC_800B1BCC_STR_7 7
#define FUNC_800B1BCC_STR_8 8
#define FUNC_800B1BCC_STR_9 9
#define FUNC_800B1BCC_STR_10 10
#define FUNC_800B1BCC_SLOT_9 9
// The coordinate tests below look at groups of 4 by 4 world cells, 32 groups to a row.
#define FUNC_800AF28C_GROUP_CELLS 4
#define FUNC_800AF28C_GROUP_COLS 32
#define FUNC_800AF28C_GROUP_SIZE (WORLD_CELL_SIZE * FUNC_800AF28C_GROUP_CELLS)
#define FUNC_800B2B6C_SIZE_DEFAULT 32
#define FUNC_800B2B6C_SIZE_LARGE 64
#define FUNC_800B2B6C_SIZE_RAGNAROK 256
#define FUNC_800B28C8_SHAPE_1 1 // value 1 of the kind func_800B5974 and func_800B5ADC return
#define FUNC_800B28C8_SHAPE_4 4 // value 4 of the kind func_800B5974 and func_800B5ADC return
#define FUNC_800B28C8_DIST_MAX 0x3FFFFF
#define FUNC_800B21EC_SHAPE_POINTS 4

/**
 * POLY_GT3 as func_800ACDC4 fills it: the texture coordinates and the clut
 * or tpage beside them are written as one word per vertex.
 */
typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u8 r0, g0, b0, code;
    /** 0x08 */ s16 x0, y0;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u8 r1, g1, b1, pad1;
    /** 0x14 */ s16 x1, y1;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u8 r2, g2, b2, pad2;
    /** 0x20 */ s16 x2, y2;
    /** 0x24 */ u32 unk24;
} func_800ACDC4_prim;

typedef union {
    u8 byte;
    u32 word;
} func_800AE31C_word;

typedef struct {
    /** 0x000 */ func_800AE31C_word unk00[3];
    /** 0x00C */ u8 unk0C[0x800 - 0x0C];
} func_800AE31C_block;

/**
 * Stack buffer of func_800AF28C. Opcode 0xFF1D writes a whole VECTOR at its
 * start, over the SVECTOR and the first half of the VECTOR that the other
 * opcodes use separately. Locals scoped to each opcode get slots of their own
 * with this compiler, so only a union gives the overlap the match needs.
 */
typedef union {
    struct {
        /** 0x00 */ SVECTOR sv;
        /** 0x08 */ VECTOR v;
    } pair;
    /** 0x00 */ VECTOR v;
} func_800AF28C_buf;

extern SlotEntry D_800C5B5C[];
void func_800B0EAC(s8 arg0, MATRIX *arg1, SVECTOR *arg2, SVECTOR *arg3, WorldPrimBank *arg4);
#define D_800D243F_FLAG_40 0x40
extern u8 D_800D243F[]; // func_800AE518's match needs an array here, not a single u8.

#define FUNC_800B0EAC_MODEL_YXZ 0x10 // this model is rotated in Y, X, Z order, the others in X, Y, Z
#define FUNC_800B0EAC_SCREEN_W 320
#define FUNC_800B0EAC_SCREEN_H 240
#define FUNC_800B0EAC_SCRATCH_VERTS 0x80 // at most this many projected vertices fit in the scratchpad
#define FUNC_800B0EAC_VERT_X_ON_SCREEN 0x1
#define FUNC_800B0EAC_VERT_Y_ON_SCREEN 0x100
#define FUNC_800B0EAC_FACE_SEMI_TRANS 0x1
#define FUNC_800B0EAC_OTZ_LIMIT 0x2000

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
} func_800B0EAC_xy;

typedef union {
    /** 0x00 */ s32 word;
    /** 0x00 */ func_800B0EAC_xy half;
} func_800B0EAC_sxy;

typedef struct {
    /** 0x00 */ func_800B0EAC_sxy unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
} func_800B0EAC_vert;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
} func_800B0EAC_tri;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_800B0EAC_quad;

/** The model's triangles follow its header, then its quads, then its vertices. */
typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ func_800B0EAC_tri unk8[1];
} func_800B0EAC_model;

static POLY_FT3 *func_800B1174(func_800B0EAC_model *model, func_800B0EAC_vert *verts, POLY_FT3 *prim, POLY_FT3 *end);
static POLY_FT4 *func_800B13B8(func_800B0EAC_model *model, func_800B0EAC_vert *verts, POLY_FT4 *prim, POLY_FT4 *end);

void func_800ACC68(MATRIX *outMat, SVECTOR *angles, SVECTOR *rotBuf, SVECTOR *offset) {
    MATRIX m;
    VECTOR t;
    s32 flag;

    RotMatrixYXZ(angles, &m);
    SetRotMatrix(&m);
    t.vx = rotBuf->vx;
    t.vy = rotBuf->vy;
    t.vz = rotBuf->vz;
    TransMatrix(&m, &t);
    SetTransMatrix(&m);
    RotTrans(offset, (VECTOR *)m.t, &flag);
    TransposeMatrix(&m, outMat);
    ApplyMatrixLV(outMat, (VECTOR *)m.t, (VECTOR *)outMat->t);
    outMat->t[0] = -outMat->t[0];
    outMat->t[1] = -outMat->t[1];
    outMat->t[2] = -outMat->t[2];
}

/**
 * @brief Snapshot @c D_800D2390.tail with an angle-adjusted @c angle
 *        halfword, then forward to @c func_800ACC68.
 *
 * Steps:
 *  1. Compute @c delta = @c getAngleDelta(@c D_800C977A,
 *     @c D_800D2390.tail.vy) @c >> @c 1 — half the signed result.
 *  2. Snapshot @c D_800D2390.tail into a local SVECTOR via
 *     @c memcpy. The source is cast to @c (u8 @c *) so the compiler
 *     emits @c lwl / @c lwr (matching the target's byte-granular 8-byte
 *     copy).
 *  3. Add @c delta to the @c angle of the local copy.
 *  4. Forward @c (arg, @c &buf, @c D_800C97F8, @c &D_800D2390) to
 *     @c func_800ACC68.
 *
 * @note Purpose uncertain — appears to apply an angle correction to a
 *       cached transform/rotation payload before dispatching world-render
 *       work.
 *
 * @param outMat Destination matrix, forwarded to @c func_800ACC68.
 */
void func_800ACD38(MATRIX *outMat) {
    SVECTOR buf;
    s32 delta;

    delta = getAngleDelta(D_800C977A, D_800D2390.tail.vy) >> 1;

    memcpy(&buf, (u8 *)&D_800D2390.tail, sizeof(buf));

    buf.vy += delta;

    func_800ACC68(outMat, &buf, D_800C97F8, &D_800D2390.head);
}

#ifdef NON_MATCHING
void func_800ACDC4(GlyphHeader *p, BattleSceneCtx *ctx, WorldPrimBank *pools) {
    CVECTOR col = {0x80, 0x80, 0x80, 0x34};
    VECTOR tr;
    u8 slots[4];
    ImageCoord tpages[4];
    ImageCoord cluts[4];
    SVECTOR verts[3];
    u32 sz3[3];
    s32 side[3];
    s32 sz;
    s32 opz;
    func_800ACDC4_prim *prim;
    SVECTOR *pos;
    SVECTOR *nrm;
    u8 *idx;
    CmdDesc *entry;
    s32 i;
    s32 j;
    s32 dy;
    s32 otz;
    u8 flags;
    u8 tex;
    u8 slot;
    u8 shade;
    s32 lvl;
    u32 mask;

    entry = p->entries;
    prim = (func_800ACDC4_prim *)pools->gt3.base;
    pos = (SVECTOR *)&entry[p->count];
    nrm = &pos[p->id];
    for (i = 0; i < 4; i++) {
        slots[i] = D_800C5398[i];
        tpages[i] = D_800C5378[i];
        cluts[i] = D_800C5388[i];
    }
    gte_sttr(&tr);
    gte_ldtr(0, 0, 0);
    gte_ldrgb(&col);

    for (i = 0; i < p->count; i++, entry++) {
        idx = entry->unk_00;
        for (j = 0; j < 3; j++, idx++) {
            verts[j].vx = pos[*idx].vx + tr.vx;
            verts[j].vy = pos[*idx].vy + tr.vy;
            verts[j].vz = pos[*idx].vz + tr.vz;
            gte_ldv0(&verts[j]);
            gte_rtps();
            if (j != 0 && sz >= 0) {
                dy = (verts[j - 1].vy - tr.vy) * (0x1000 - sz);
                sz >>= 6;
                verts[j - 1].vy = (dy >> 12) + tr.vy + sz * sz;
            }
            gte_stsz(&sz);
            sz = (sz >> 2) - D_800C4D30;
        }
        if (sz >= 0) {
            dy = (verts[j - 1].vy - tr.vy) * (0x1000 - sz);
            sz >>= 6;
            verts[j - 1].vy = (dy >> 12) + tr.vy + sz * sz;
        }
        gte_ldv3c(verts);
        gte_rtpt();
        tex = entry->unkC;
        gte_nclip();
        gte_stsxy3_gt3(prim);
        if ((u16)prim->x0 > 320 && (u16)prim->x1 > 320 && (u16)prim->x2 > 320) {
            continue;
        }
        if ((u16)prim->y0 > 240 && (u16)prim->y1 > 240 && (u16)prim->y2 > 240) {
            continue;
        }
        gte_stopz(&opz);
        if (opz <= 0) {
            continue;
        }
        flags = entry->flag;
        gte_stsz3c(sz3);
        if (sz3[1] < sz3[0]) {
            otz = (sz3[2] < sz3[0]) ? sz3[0] >> 2 : sz3[2] >> 2;
        } else {
            otz = (sz3[2] < sz3[1]) ? sz3[1] >> 2 : sz3[2] >> 2;
        }
        if ((u32)otz >= 0x2000) {
            continue;
        }
        gte_ldv3(&nrm[entry->unk_00[3]], &nrm[entry->unk_00[4]], &nrm[entry->unk_00[5]]);
        switch (flags & 3) {
        case 1:
            shade = 100;
            break;
        case 2:
            shade = 90;
            break;
        case 3:
            shade = 80;
            break;
        default:
            shade = 0x80;
            break;
        }
        col.b = shade;
        col.g = shade;
        col.r = shade;
        gte_ldrgb(&col);
        gte_ncct();
        if (flags & CMDDESC_FLAG_UNK20) {
            prim->unkC = (D_800D2270[tex].unk2 << 16) | entry->unk6;
            prim->unk18 = (D_800D2270[tex].unk0 << 16) | entry->unk8;
            prim->unk24 = entry->unkA;
        } else if (flags & CMDDESC_FLAG_UNK40) {
            prim->unkC = ((tex | 0x3FC0) << 16) | entry->unk6;
            prim->unk18 = entry->unk8 | 0x1C0000;
            prim->unk24 = entry->unkA;
        } else {
            slot = 0;
            if (slots[0] != tex >> 5) {
                slot = -1;
                if (slots[2] == tex >> 5) {
                    slot = 2;
                }
            }
            if (slot != 0xFF && D_800C4D38 != 0x32 && otz <= D_800C53EC[3] * 2) {
                lvl = (otz >= D_800C53EC[0] * 2) + (otz >= D_800C53EC[1] * 2) +
                      (otz >= D_800C53EC[2] * 2);
                if (tex & CMDDESC_UNKC_FLAG_UNK10) {
                    slot++;
                }
                prim->unkC = getClut(cluts[slot].x + lvl * 64, cluts[slot].y + (tex & 0xF)) << 16 |
                             entry->unk6;
                prim->unk18 = getTPage(1, 0, tpages[slot].x, tpages[slot].y) << 16 | entry->unk8;
                prim->unk24 = entry->unkA;
            } else {
                mask = ((tex & CMDDESC_UNKC_FLAG_UNK10) << 3) | ((tex & CMDDESC_UNKC_FLAG_UNK20) << 10);
                prim->unkC = ((((tex >> 4) + 0xE0) << 6 | (tex & 0xF)) << 16) | ((entry->unk6 & 0xFEFE) >> 1) | mask;
                prim->unk18 = (((tex >> 6) | 0x10) << 16) | ((entry->unk8 & 0xFEFE) >> 1) | mask;
                prim->unk24 = mask | ((entry->unkA & 0xFEFE) >> 1);
            }
        }
        if (D_800D2448 == 0 && otz < D_800C9FD4) {
            side[0] = prim->x0 > 160;
            side[1] = prim->x1 > 160;
            side[2] = prim->x2 > 160;
            if (side[0] != side[1] || side[0] != side[2]) {
                side[0] = prim->y0 > 180;
                side[1] = prim->y1 > 180;
                side[2] = prim->y2 > 180;
                if (side[0] != side[1] || side[0] != side[2]) {
                    D_800D2448 = 1;
                }
            }
        }
        addPrim(&ctx->primList[otz >> 1], prim);
        gte_strgb3_gt3(prim);
        setSemiTrans(prim, flags & CMDDESC_FLAG_UNK10);
        prim++;
        pools->gt3.base = (POLY_GT3 *)prim;
        if (prim >= (func_800ACDC4_prim *)pools->gt3.end) {
            break;
        }
    }
    gte_SetTransVector(&tr);
    if (pools->gt3.base > pools->gt3.end) {
        func_8009C528(100);
    }
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800ACDC4);
#endif

void func_800AD688(void) {
}

void func_800AD690(void) {
}

void func_800AD698(SceneState *st, WorldObjList *worldObjList) {
    VECTOR vec;
    SVECTOR svec;
    s32 i;
    u32 vehicle;
    for (i = 0; i < 2; i++) {
        worldObjList->unk2[i] = -1;
    }
    for (i = 0; i < 64; i++) {
        worldObjList->ids[i] = -1;
    }
    D_800C5C18 = -1;
    D_800C5C1C = -1;
    D_800C5C20 = -1;
    D_800C5C24 = -1;
    D_800C5C28 = -1;
    D_800C5C2C = -1;
    D_800C5C30 = -1;
    D_800C5C34 = -1;
    func_800BD918(worldObjList);
    func_800ADE24(worldObjList, &D_800DBFB8[D_800C5B50], D_800D226C);
    func_800AE0C8(worldObjList, &D_800DBFB8[D_800C5B50], D_800D226C, st);
    func_800B83B4(worldObjList);
    for (i = 0; i < 3; i++) {
        if (D_800D23D8[102] >> i & 1) {
            s32 rot_z;
            vec = *(VECTOR *)&D_800D2128[i + 31];
            svec.vy = D_800D2128[i + 31].rot_y;
            rot_z = D_800D2128[i + 31].rot_z;
            svec.vz = rot_z;
            svec.vx = 0;
            func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], 79, 0, &svec, &vec);
            D_800C5B50++;
            func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], 80, 4, &svec, &vec);
            D_800C5B50++;
        }
    }
    vehicle = (u8)st->vehicle;
    if (vehicle < 10 || vehicle == 128) {
        D_800C5C18 = func_800BD6EC(st->vehicle);
    } else {
        for (i = 0; i < D_800C5B50; i++) {
            if (
                (func_800B00D8(D_800DBFB8[i].marker) >= 0 && func_800B00D8(D_800DBFB8[i].marker) < 10)
                || func_800B00D8(D_800DBFB8[i].marker) == 128
            ) {
                D_800C5C18 = i;
                break;
            }
        }
    }
    D_800C5C1C = func_800BD754(2);
    D_800C5C20 = func_800BD754(3);
    D_800C5C24 = func_800BD754(1);
    D_800C5C2C = func_800BD754(64);
    D_800C5C30 = func_800BD754(65);
    if (st->mode == 0) {
        if ((u8)st->vehicle - 16 < 7U && (u8)st->param.entrance.entranceIndex - 64 < 4U) {
            worldObjList->header[0] = 3;
            for (i = 0; i < D_800C5B50; i++) {
                if (
                    (func_800B00D8(D_800DBFB8[i].marker) >= 0 && func_800B00D8(D_800DBFB8[i].marker) < 10) 
                    || func_800B00D8(D_800DBFB8[i].marker) == 128
                ) {
                    worldObjList->header[1] = func_800B00D8(D_800DBFB8[i].marker);
                    D_800C5C18 = i;
                    break;
                }
            }
            worldObjList->unk2[0] = (u8)st->param.entrance.entranceIndex - 64 >= 2U;
            worldObjList->unk4[1] = st->param.entrance.entranceIndex & 1 ? -1 : 1;
            worldObjList->unk2[1] = D_800D243F[0] & 1 ? -1 : worldObjList->unk2[0] == 0;
            worldObjList->unk4[0] = st->param.entrance.facingDirection;
        } else if (
            st->mode == 0 && (
                ((u8)st->vehicle - 64 < 3U || (u8)st->vehicle - 32 < 9U || (u8)st->vehicle == 132)
                && st->param.entrance.entranceIndex != -1
                && st->param.entrance.facingDirection != -1
            )
        ) {
            worldObjList->header[0] = 1;
            worldObjList->header[1] = st->vehicle;
            worldObjList->unk2[0] = st->param.entrance.entranceIndex % 14;
            worldObjList->unk4[1] = st->param.entrance.entranceIndex >= 14 ? -1 : 1;
            worldObjList->unk2[1] = -1;
            worldObjList->unk4[0] = st->param.entrance.facingDirection;
        } else if (
            st->mode == 0
            && (u8)st->vehicle - 16 < 7U
            && st->param.entrance.entranceIndex != -1
            && st->param.entrance.facingDirection != -1
        ) {
            worldObjList->header[0] = 2;
            worldObjList->header[1] = st->vehicle;
            worldObjList->unk2[0] = st->param.entrance.entranceIndex % 14;
            worldObjList->unk4[1] = st->param.entrance.entranceIndex >= 14 ? -1 : 1;
            worldObjList->unk2[1] = -1;
            worldObjList->unk4[0] = st->param.entrance.facingDirection;
        } else {
            worldObjList->header[0] = 0;
            worldObjList->header[1] = st->vehicle;
            if (!(D_800D243F[0] & 1)) {
                worldObjList->unk2[0] = 0;
                worldObjList->unk2[1] = 1;
            }
        }
    } else {
        worldObjList->header[0] = 0;
        worldObjList->header[1] = st->vehicle;
        if (!(D_800D243F[0] & 1)) {
            worldObjList->unk2[0] = 0;
            worldObjList->unk2[1] = 1;
        }
    }
    if (worldObjList->header[0] == 1) {
        if (worldObjList->header[1] - 64 < 3U) {
            worldObjList++; worldObjList--;
            func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], func_800B0010(worldObjList->header[1]), 0, NULL, NULL);
            D_800C5B50++;
        }
        D_800C5C18 = func_800BD6EC(st->vehicle);
    } else {
        for (i = 0; worldObjList->unk2[i] != 255 && i < 2; i++) {
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk0[0], 0, NULL, NULL);
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk0[1], 0, NULL, NULL);
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk0[1], 0, NULL, NULL);
            func_800BD82C(worldObjList, NULL, D_800C5984[worldObjList->unk2[0]].unk0[0], 0, NULL, NULL);
        }
    }
    for (i = 0; i < D_800C5B58; i++) {
        func_800BD82C(worldObjList, &D_800C5B5C[i], D_800C5B5C[i].marker, -1, NULL, NULL);
    }
    func_800BD540(worldObjList);
}

/**
 * @brief Walk the placement script and emit slot entries for FF13/FF14 ops.
 *
 * Reads the script returned by @c func_800AF004 (base @c D_800D2288) and
 * dispatches each FF13/FF14 placement opcode to @c func_800BD82C, building
 * the rotation/translation pair from one of:
 *   - @c ctx track A (low byte 0x01)
 *   - @c ctx track B (low byte 0x40 / 0x41)
 *   - @c D_800D2128 entry indexed by the high byte (when high byte >= 0)
 *   - all-zero defaults (when high byte < 0)
 *
 * @param actor Opaque marker buffer with a 0x40-byte slot table at offset 6.
 * @param slot  First @c SlotEntry; advances by one entry per emitted slot.
 * @param ctx   Slot context holding two transform tracks at +0x18 and +0x24.
 * @return 1 if at least one slot was emitted, 0 otherwise.
 */
s32 func_800ADE24(u8 *actor, SlotEntry *slot, Slot *ctx) {
    SVECTOR rot;
    s32 didWork;
    VECTOR trans;
    ScriptOp *p;

    didWork = 0;
    p = func_800AF004(D_800D2288, 0);
    if (p == 0) return didWork;

    while (1) {
        u16 op = p->op;
        if (op == 0xFF05) break;

        if (op == 0xFF0E) {
            p = (ScriptOp *)(D_800D2288 + p->param);
            continue;
        }

        if (op == 0xFF13 || op == 0xFF14) {
            u16 paramVal = p->param;
            s32 lowByte = *(u8 *)&p->param;
            s32 highByte = paramVal >> 8;

            if (lowByte != 3 || func_800BEFC4() != 0) {
                if (lowByte == 1) {
                    rot.vz = 0;
                    rot.vx = 0;
                    rot.vy = ctx->tracks[2].rot_y;
                    trans.vx = ctx->tracks[2].trans_x;
                    trans.vy = ctx->tracks[2].trans_y;
                    trans.vz = -ctx->tracks[2].trans_z;
                    func_800BD82C(actor, slot, 1, 0, &rot, &trans);
                } else if (lowByte == 0x40) {
                    rot.vz = 0;
                    rot.vx = 0;
                    rot.vy = ctx->tracks[3].rot_y;
                    trans.vx = ctx->tracks[3].trans_x;
                    trans.vy = ctx->tracks[3].trans_y;
                    trans.vz = -ctx->tracks[3].trans_z;
                    func_800BD82C(actor, slot, 0x40, 0, &rot, &trans);
                } else if (lowByte == 0x41) {
                    rot.vz = 0;
                    rot.vx = 0;
                    rot.vy = ctx->tracks[3].rot_y;
                    trans.vx = ctx->tracks[3].trans_x;
                    trans.vy = ctx->tracks[3].trans_y;
                    trans.vz = -ctx->tracks[3].trans_z;
                    func_800BD82C(actor, slot, 0x41, 2, &rot, &trans);
                } else if ((s8)highByte >= 0) {
                    s32 rz;
                    trans = *(VECTOR *)&D_800D2128[(s8)highByte];
                    rot.vy = D_800D2128[(s8)highByte].rot_y;
                    rz = D_800D2128[(s8)highByte].rot_z;
                    rot.vz = rz;
                    rot.vx = 0;
                    func_800BD82C(actor, slot, lowByte, (lowByte == 0x50) ? 4 : 0, &rot, &trans);
                } else {
                    rot.vz = 0;
                    rot.vy = 0;
                    rot.vx = 0;
                    func_800BD82C(actor, slot, lowByte, 0, &rot, NULL);
                }

                slot++;
                D_800C5B50++;
                didWork = 1;
            }
        }

        p++;
    }

    return didWork;
}

void func_800AE0C8(WorldObjList *worldObjList, SlotEntry *slot, Slot *ctx, SceneState *st) {
    GameState *gs;
    SVECTOR rot;
    VECTOR trans;
    u8 vehicle;
    s8 marker;
    Track *track;
    u8 trackIdx; // indexing the array with the ternary directly doesn't match

    gs = &g_gameState;

    if (func_800BD754(FUNC_800AE0C8_UNK_5C) >= 0) {
        if (D_800C971C != 0) {
            ctx->unk63 = -1;
        } else {
            ctx->unk62 = -1;
        }
    } else if (st->mode == 0) {
        vehicle = st->vehicle;
        if ((vehicle >= VEHICLE_CAR && vehicle <= VEHICLE_UNK28) || vehicle == VEHICLE_UNK84) {
            if (D_800C971C != 0) {
                ctx->unk63 = func_800B0010(st->vehicle);
            } else {
                ctx->unk62 = func_800B0010(st->vehicle);
            }
        }
    }

    marker = D_800C971C != 0 ? ctx->unk63 : ctx->unk62;

    if ((func_800B00D8(marker) >= VEHICLE_CAR && func_800B00D8(marker) <= VEHICLE_UNK28) || func_800B00D8(marker) == VEHICLE_UNK84) {
        trackIdx = D_800C971C != 0 ? 5 : 4;
        track = &ctx->tracks[trackIdx];
        rot.vz = 0;
        rot.vx = 0;
        rot.vy = track->rot_y;
        trans.vx = track->trans_x;
        trans.vy = track->trans_y;
        trans.vz = -track->trans_z;
        func_800BD82C(worldObjList, slot, marker, 0, &rot, &trans);
        D_800C5C28 = D_800C5B50++;
    }

    if (!(gs->gfs[13].exists & GF_EXISTS)) {
        func_800BD82C(worldObjList, &D_800DBFB8[D_800C5B50], FUNC_800AE0C8_UNK_5E, 0, NULL, &D_800C5C08);
        D_800C5C34 = D_800C5B50++;
    }
}

void func_800AE31C(WorldFlags *flags) {
    TrackEntry *entry;
    ActorRecord *actor;
    func_800AE31C_word *header;
    s32 i;
    s32 j;

    entry = D_800DD6F0;
    for (i = 0, actor = D_800DD6A8; i < FUNC_800AE31C_ACTOR_COUNT; i++, actor++) {
        if (flags->actorMode[i] == FUNC_800AE31C_MODE_NONE) {
            continue;
        }
        // Stepping a byte pointer by whole blocks, rather than indexing a block array, is what keeps the header reads walking for the match.
        header = (func_800AE31C_word *)(D_800C9E74 + i * sizeof(func_800AE31C_block));
        actor->unk01 = header->byte;
        actor->unk00 = header++->word >> 8;
        actor->unk04.word = header++->word;
        actor->unk08.word = header++->word;
        actor->unk0C = (VECTOR *)header; // the data that follows the header, taken from the walked pointer because the match needs it
        actor->unk18 = entry;
        if (flags->opParam == 1) {
            actor->unk10 = 80;
        } else {
            actor->unk10 = 100;
        }
        actor->unk1C = 30;
        actor->unk14 = 0;
        actor->unk1F = 0;
        actor->unk20 = -1;
        if (flags->opParam >= 1 && flags->opParam <= 4) {
            actor->flag1E = flags->actorMode[3];
        } else {
            actor->flag1E = 1;
        }
        if (flags->opParam == 1) {
            actor->unk02 = 3;
        } else {
            actor->unk02 = 5;
        }
        for (j = 0; j < actor->unk02; j++, entry++) {
            if (flags->opParam == 1) {
                if (j == 1) {
                    entry->targetIdx = (actor->flag1E == j) ? 1 : -1;
                } else {
                    entry->targetIdx = 0;
                }
            } else if (j == 2) {
                entry->targetIdx = 0;
            } else if (j < 2) {
                entry->targetIdx = 1;
            } else {
                entry->targetIdx = -1;
            }
            entry->unk28 = 0;
            entry->unk20 = func_800B7080(i, j);
            func_800AEB58(entry, actor);
        }
    }
}

s32 func_800AE518(WorldFlags *flags) {
    s16 height;
    s32 ret;
    ActorRecord *actor;
    TrackEntry *entry;
    s32 i;
    s32 j;
    u32 sq;
    u32 remain;
    u32 denom;
    u32 speed;
    u8 *list;
    s32 k;
    s32 best;
    s32 dist;
    s32 level;
    TrackEntry *last;
    s32 found;
    s32 clamped;
    s32 result;
    s32 side;
    s32 idx; // counts like j, but reusing j for the last loop breaks the match

    ret = 0;
    for (i = 0, actor = D_800DD6A8; flags->actorMode[i] != FUNC_800AE31C_MODE_NONE; i++, actor++) {
        if (i >= FUNC_800AE31C_ACTOR_COUNT) {
            break;
        }
        if (actor->unk1C > 0) {
            actor->unk1C--;
        }
        if (actor->unk1C != 0) {
            continue;
        }
        if (actor->unk14 == 0) {
            actor->unk14 = 16;
        }
        actor->unk14 += 4;
        if (actor->unk14 >= 9 && !(D_800D23D8[0] >= D_800D23D8_RANGE_1_4_FIRST && D_800D23D8[0] <= D_800D23D8_RANGE_1_4_LAST) && actor->unk20 < 0x800000) {
            func_800B5974(func_800B0010(D_800C4D38), &height, NULL, 0);
            sq = height * height;
            denom = 0x800000 - sq;
            if (sq < actor->unk20) {
                remain = actor->unk20 - sq;
            } else {
                remain = 0;
            }
            // Two statements instead of one, because the match needs them.
            speed = actor->unk10 * remain / denom;
            speed *= 8;
            if (actor->unk10 < speed) {
                speed = actor->unk10;
            }
            actor->unk14 = CLAMP(actor->unk14, 32, speed);
        } else {
            side = actor->flag1E;
            last = actor->unk18;
            if (side == 1) {
                list = actor->unk08.bytes;
            } else {
                last = &last[actor->unk02 - 1];
                list = actor->unk04.bytes;
            }
            if (side == 1) {
                level = last->unk28;
            } else {
                level = actor->unk01 - 1 - last->unk28;
            }
            best = 0x7FFFFFFF;
            for (k = 0; k < actor->unk00; k++) {
                if (side == 1) {
                    dist = list[k] - level;
                } else {
                    dist = level - list[k];
                }
                if (dist > 0 && dist < best) {
                    best = dist;
                }
            }
            if (side == 1) {
                dist = actor->unk01 - level;
            } else {
                dist = level - actor->unk01;
            }
            if (dist > 0 && dist < best) {
                best = dist;
            }
            if (best < 4) {
                clamped = actor->unk10 - (3 - best) * 20;
                if (clamped < 10) {
                    clamped = 10;
                }
                if (clamped < actor->unk14) {
                    actor->unk14 = clamped;
                }
            }
        }
        for (j = 0, entry = actor->unk18; j < actor->unk02; j++, entry++) {
            clamped = 0;
            if (actor->unk14 >= 0) {
                clamped = min(actor->unk14, actor->unk10);
            }
            actor->unk14 = clamped;
            entry->unk2A = entry->unk28;
            entry->unk24 = entry->unk20;
            entry->unk20 += actor->unk14 * D_800D2264 >> 1;
        }
    }

    for (i = 0, actor = D_800DD6A8; flags->actorMode[i] != FUNC_800AE31C_MODE_NONE; i++, actor++) {
        if (i >= FUNC_800AE31C_ACTOR_COUNT) {
            break;
        }
        found = 0;
        if (actor->unk1C == 0) {
            actor->unk03 = 0;
        }
        for (j = 0, entry = actor->unk18; j < actor->unk02; j++, entry++) {
            result = func_800AEB58(entry, actor);
            if (result == 2) {
                actor->unk03 = 2;
                found = 1;
            } else if (result == 1) {
                actor->unk03 = 1;
                found = 1;
            }
        }
        func_800B3868((TrackObj *)actor); // func_800B3868 reads the same record through its own type
        if (func_800B3AB8(actor, 0) != 0 && actor->unk1C == 0) {
            func_800BE69C(actor);
            actor->unk1C = 15;
            actor->unk14 = 0;
            if (!(D_800D243F[0] & D_800D243F_FLAG_40) && func_800BE720(actor) == 0) {
                func_800B73A4(actor);
            }
        }
        if (actor->unk03 == 1 && found && actor->unk1C > 0 && flags->actorMode[actor - D_800DD6A8] == 1) {
            func_800B7530(actor);
        }
        func_800B3868((TrackObj *)actor);
        if (actor->unk1C == 0 && actor->unk03 == 2) {
            actor->flag1E = -actor->flag1E;
            ret |= 1 << i;
            if (D_800D243F[0] & D_800D243F_FLAG_40) {
                actor->unk1C = -1;
            } else {
                actor->unk1C = 30;
            }
            actor->unk14 = 0;
            actor->unk1F = 0;
            for (idx = 0, entry = actor->unk18; idx < actor->unk02; idx++, entry++) {
                entry->unk28 = 0;
                if (flags->opParam == 1) {
                    entry->unk20 = func_800B7080(i, idx);
                    if (entry->targetIdx != 0) {
                        entry->targetIdx = -entry->targetIdx;
                    }
                } else {
                    entry->unk20 = func_800B7080(i, idx);
                }
                func_800AEB58(entry, actor);
            }
        }
    }
    return ret;
}

s32 func_800AEB58(TrackEntry *entry, ActorRecord *group) {
    SVECTOR diff;
    VECTOR sq;
    VECTOR *pts;
    u8 *list;
    u32 dist;
    s32 ret;
    s32 idx;
    s32 n;
    s32 k;
    s32 i;
    s32 t;
    s32 d;
    s8 mode;
    u8 umode;

    ret = 0;
    pts = group->unk0C;
    umode = group->flag1E;
    mode = group->flag1E;
    while (1) {
        if (mode == 1) {
            idx = entry->unk28;
        } else {
            n = entry->unk28 + 1;
            idx = group->unk01 - n;
        }
        diff.vx = pts[idx + mode].vx - pts[idx].vx;
        diff.vy = pts[idx + mode].vy - pts[idx].vy;
        diff.vz = pts[idx + mode].vz - pts[idx].vz;
        gte_ldsv(&diff);
        gte_SQR(0);
        gte_stlvnl(&sq);
        dist = SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (entry->unk20 < dist) {
            break;
        }
        entry->unk28++;
        entry->unk20 -= dist;
        if (group->unk1C == 0) {
            k = entry - group->unk18;
            if (mode != 1 ? group->unk02 - 1 == k : k == 0) {
                list = group->unk04.bytes;
                if (mode == 1) {
                    list = group->unk08.bytes;
                }
                if (group->flag1E == 1) {
                    idx = entry->unk28;
                } else {
                    n = entry->unk28 + 1;
                    idx = group->unk01 - n;
                }
                for (i = 0; i < group->unk00; i++) {
                    if (list[i] == idx) {
                        ret = 1;
                        group->unk1C = 30;
                        group->unk14 = 0;
                        group->unk1F++;
                    }
                }
            }
        }
        if (entry->unk28 >= group->unk01 - 1) {
            group->unk1F++;
            return 2;
        }
    }
    // The match needs this copy kept unsigned and converted at each use.
    if ((s8)umode == 1) {
        idx = entry->unk28;
    } else {
        n = entry->unk28 + 1;
        idx = group->unk01 - n;
    }
    t = entry->unk20 >> 3;
    d = dist >> 3;
    entry->pos.vx = pts[idx].vx + (pts[idx + (s8)umode].vx - pts[idx].vx) * t / d;
    entry->pos.vy = pts[idx].vy + (pts[idx + (s8)umode].vy - pts[idx].vy) * t / d;
    entry->pos.vz = pts[idx].vz + (pts[idx + (s8)umode].vz - pts[idx].vz) * t / d;
    return ret;
}

void func_800AEEB0(WorldFlags *arg0, D_800D2290_Struct *arg1, D_800D2130_Struct *arg2, s8 *arg3) {
    s32 i;
    s32 j;
    s32 outIndex;
    u8 kind;
    s32 signedKind;

    D_800DD668 = 0;
    outIndex = 0;
    for (i = 0; i < 64; i++) {
        kind = arg0->unk6[i];
        if (kind == 0xFF) {
            return;
        }
        if (kind < 64) {
            arg3[D_800DD668] = kind;
            signedKind = (s8)kind; // The signed copy is only for the match; kind is below 64.
            for (j = 0; j < D_800DD668; j++) {
                if (arg3[j] == signedKind) {
                    // A goto matches here; a found flag or a second test of j does not.
                    goto next;
                }
            }
            for (j = 0; j < 4; j++) {
                if (D_800C5968[signedKind][j] == -1) {
                    break;
                }
                arg1[outIndex].half.unk0 = D_800C5928[D_800C5968[signedKind][j]].unk0;
                arg1[outIndex].half.unk2 = D_800C5928[D_800C5968[signedKind][j]].unk2;
                arg2[outIndex].half.unk0 = D_800C5928[D_800C5968[signedKind][j]].unk4;
                arg2[outIndex].half.unk2 = D_800C5928[D_800C5968[signedKind][j]].unk6;
                outIndex++;
            }
        next:
            D_800DD668++;
        }
    }
}

ScriptOp *func_800AF004(u8 *arg0, s32 arg1) {
    ScriptOp *p;
    ScriptOp *result;
    s32 i;
    u32 *table; // byte offsets from arg0, ending with a zero
    u32 start;
    s32 state;
    s32 mode;
    u16 op;
    s32 r;

    result = NULL;
    table = (u32 *)arg0;
    for (i = 0; (start = table[i]) != 0; i++) {
        p = (ScriptOp *)(arg0 + start);
        state = FUNC_800AF004_STATE_0;
        // result is always NULL here; the test is only there for the match.
        while (result == NULL) {
            op = p->op;
            if (op == SCRIPT_OP_FF01) {
                state = FUNC_800AF004_STATE_1;
            } else if (op == SCRIPT_OP_FF04) {
                state = FUNC_800AF004_STATE_2;
                mode = FUNC_800AF004_MODE_3;
            } else if (state == FUNC_800AF004_STATE_0) {
                // Nothing counts before the first marker.
            } else if (state == FUNC_800AF004_STATE_1) {
                r = func_800AF28C(p);
                if (r < 0) {
                    break;
                }
                if (r == 0 && p->op == SCRIPT_OP_FF0E) {
                    p = (ScriptOp *)(arg0 + p->param);
                    continue;
                }
            } else if (state == FUNC_800AF004_STATE_2) {
                if (op == SCRIPT_OP_FF16) {
                    if (arg1 != 0) {
                        break;
                    }
                    return result;
                } else if (op == SCRIPT_OP_FF05) {
                    if (mode != FUNC_800AF004_MODE_2 && mode != FUNC_800AF004_MODE_5) {
                        break;
                    }
                } else if (op == SCRIPT_OP_FF0A) {
                    mode = FUNC_800AF004_MODE_1;
                } else if (op == SCRIPT_OP_FF0B) {
                    if (mode == FUNC_800AF004_MODE_1) {
                        state = FUNC_800AF004_STATE_2;
                        mode = FUNC_800AF004_MODE_3;
                    } else if (mode == FUNC_800AF004_MODE_4) {
                        mode = FUNC_800AF004_MODE_3;
                    }
                } else if (op == SCRIPT_OP_FF0C) {
                    if (mode == FUNC_800AF004_MODE_2 || mode == FUNC_800AF004_MODE_5) {
                        mode = FUNC_800AF004_MODE_4;
                    }
                } else if (op == SCRIPT_OP_FF0D) {
                    if (mode == FUNC_800AF004_MODE_2 || mode == FUNC_800AF004_MODE_5) {
                        mode = FUNC_800AF004_MODE_6;
                    }
                } else if (mode == FUNC_800AF004_MODE_1 || mode == FUNC_800AF004_MODE_4) {
                    r = func_800AF28C(p);
                    if (r < 0) {
                        if (mode == FUNC_800AF004_MODE_1) {
                            mode = FUNC_800AF004_MODE_2;
                        } else if (mode == FUNC_800AF004_MODE_4) {
                            mode = FUNC_800AF004_MODE_5;
                        }
                    } else if (r == 0 && p->op == SCRIPT_OP_FF0E) {
                        p = (ScriptOp *)(arg0 + p->param);
                        continue;
                    }
                } else if (mode == FUNC_800AF004_MODE_3 || mode == FUNC_800AF004_MODE_6) {
                    if (p->op == SCRIPT_OP_FF0E) {
                        p = (ScriptOp *)(arg0 + p->param);
                        continue;
                    }
                    result = p;
                    goto done; // returning p here instead breaks the match
                }
            }
            p++;
        }
    }
done:
    return result;
}

s32 func_800AF28C(ScriptOp *p) {
    s32 result;
    s32 i;
    SlotEntry *entry;
    WorldFlags *flags;
    VECTOR pos;
    func_800AF28C_buf buf;
    s32 lo;
    s32 hi;
    s16 angle;
    s8 axis0;
    s8 axis1;
    s8 axis2;
    s8 axis3;
    s32 moved;

    result = 1;
    switch (p->op) {
    case SCRIPT_OP_FF02:
        flags = (WorldFlags *)D_800D23D8;
        if ((flags->unk6E | (flags->unk6F << 8)) < p->param) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF03:
        flags = (WorldFlags *)D_800D23D8;
        if (!((flags->unk6E | (flags->unk6F << 8)) < p->param)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF06:
        if (D_800C4DAC != 0) {
            if (p->param != D_800C4DA0 / FUNC_800AF28C_GROUP_CELLS + (D_800C4DA4 / FUNC_800AF28C_GROUP_CELLS) * FUNC_800AF28C_GROUP_COLS) {
                result = -1;
            }
        } else if (p->param != func_800A5E40(D_800C9868.vx, D_800C9868.vy)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF07:
        if (p->param != ((D_800C9868.vx + WORLD_SPAN_X + WORLD_SPAN_X / 2) % WORLD_SPAN_X) / WORLD_CELL_SIZE +
                          (((D_800C9868.vy + WORLD_SPAN_Z + WORLD_SPAN_Z / 2) % WORLD_SPAN_Z) / WORLD_CELL_SIZE) * WORLD_GRID_COLS) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF09:
        if (D_800C4DA8 == 0) {
            // The unsigned compares on D_800C4D38 below are needed for the match.
            switch (p->param) {
            case VEHICLE_UNK80:
                if ((u32)D_800C4D38 > VEHICLE_UNK09 && D_800C4D38 != VEHICLE_UNK80) {
                    result = -1;
                }
                break;
            case VEHICLE_UNK81:
                if (!((u32)D_800C4D38 < FUNC_800AF28C_UNK81_COUNT)) {
                    result = -1;
                }
                break;
            case VEHICLE_UNK82:
                if (!((u32)(D_800C4D38 - VEHICLE_UNK08) <= VEHICLE_UNK09 - VEHICLE_UNK08)) {
                    result = -1;
                }
                break;
            case VEHICLE_UNK83:
                if (!((u32)(D_800C4D38 - VEHICLE_TRAIN) < FUNC_800AF28C_TRAIN_COUNT)) {
                    result = -1;
                }
                break;
            case VEHICLE_UNK85:
                if (!((u32)(D_800C4D38 - VEHICLE_UNK22) <= VEHICLE_UNK28 - VEHICLE_UNK22)) {
                    result = -1;
                }
                break;
            case VEHICLE_UNK21:
                if (D_800C4D38 != VEHICLE_UNK21) {
                    result = -1;
                }
                break;
            case VEHICLE_UNK84:
                if (!((u32)(D_800C4D38 - VEHICLE_CAR) <= VEHICLE_UNK28 - VEHICLE_CAR) && D_800C4D38 != VEHICLE_UNK84) {
                    result = -1;
                }
                break;
            case VEHICLE_BALAMB_GARDEN:
                if (D_800C4D38 != VEHICLE_BALAMB_GARDEN) {
                    result = -1;
                }
                break;
            case VEHICLE_CHOCOBO:
                if (D_800C4D38 != VEHICLE_CHOCOBO) {
                    result = -1;
                }
                break;
            case VEHICLE_RAGNAROK:
                if (D_800C4D38 != VEHICLE_RAGNAROK) {
                    result = -1;
                }
                break;
            }
        }
        break;
    case SCRIPT_OP_FF0F:
        if (D_800C4DAC != 0) {
            if (p->param <= ((D_800C4DA0 % FUNC_800AF28C_GROUP_CELLS) * WORLD_CELL_SIZE)) {
                result = -1;
            }
        } else if (!(((D_800C9868.vx + WORLD_SPAN_X) & (FUNC_800AF28C_GROUP_SIZE - 1)) < p->param)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF10:
        if (D_800C4DAC != 0) {
            if (p->param <= ((D_800C4DA4 % FUNC_800AF28C_GROUP_CELLS) * WORLD_CELL_SIZE)) {
                result = -1;
            }
        } else if (!(((D_800C9868.vy + WORLD_SPAN_Z) & (FUNC_800AF28C_GROUP_SIZE - 1)) < p->param)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF11:
        if (D_800C4DAC != 0) {
            if (!(p->param < ((D_800C4DA0 % FUNC_800AF28C_GROUP_CELLS) * WORLD_CELL_SIZE))) {
                result = -1;
            }
        } else if (!(p->param < ((D_800C9868.vx + WORLD_SPAN_X) & (FUNC_800AF28C_GROUP_SIZE - 1)))) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF12:
        if (D_800C4DAC != 0) {
            if (!(p->param < ((D_800C4DA4 % FUNC_800AF28C_GROUP_CELLS) * WORLD_CELL_SIZE))) {
                result = -1;
            }
        } else if (!(p->param < ((D_800C9868.vy + WORLD_SPAN_Z) & (FUNC_800AF28C_GROUP_SIZE - 1)))) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF17:
        i = 0;
        while (1) {
            i = func_800BC688(p->param, i + 1);
            if (i == -1) {
                result = -1;
                break;
            }
            if (i < 0) {
                continue;
            }
            entry = &D_800DBFB8[i];
            if (entry->unk13 != 1 || entry->unk24 != entry->unk13) {
                continue;
            }
            func_800BC544(&D_800C9868, &pos);
            buf.pair.sv.vx = entry->position.vx - pos.vx;
            buf.pair.sv.vy = entry->position.vy - pos.vy;
            buf.pair.sv.vz = entry->position.vz - pos.vz;
            gte_ldsv(&buf.pair.sv);
            gte_SQR(0);
            gte_stlvnl(&pos);
            if (pos.vx + pos.vz <= FUNC_800AF28C_SLOT_DIST_SQ_MAX) {
                return result;
            }
        }
        break;
    case SCRIPT_OP_FF1A:
        if (D_800C4D78 < 0) {
            result = -1;
        } else if (p->param != D_800DBFB8[D_800C4D78].marker) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF1B:
        if (D_800C4D78 < 0 || p->param != D_800DBFB8[D_800C4D78].marker || D_800C5C18 == D_800C4D78 ||
            D_800C5C1C == D_800C4D78 || D_800C5C20 == D_800C4D78 || D_800C5C24 == D_800C4D78 ||
            D_800C5C28 == D_800C4D78 || D_800C5C2C == D_800C4D78 || D_800C5C30 == D_800C4D78) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF1C:
        if (D_800C4D7C < 0 || p->param != D_800DBFB8[D_800C4D7C].marker) {
            result = -1;
            break;
        }
        func_800BC544(&D_800C9868, &buf.pair.v);
        pos.vx = D_800DBFB8[D_800C4D7C].position.vx - buf.pair.v.vx;
        pos.vy = D_800DBFB8[D_800C4D7C].position.vy - buf.pair.v.vy;
        pos.vz = D_800DBFB8[D_800C4D7C].position.vz - buf.pair.v.vz;
        angle = ratan2(-pos.vz, pos.vx);
        angle = getAngleDelta(angle, D_800C977A);
        if (!(angle <= FUNC_800AF28C_SLOT_ANGLE_MAX)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF1D:
        if (D_800C4D7C < 0 || p->param != D_800DBFB8[D_800C4D7C].marker || D_800C5C18 == D_800C4D7C ||
            D_800C5C1C == D_800C4D7C || D_800C5C20 == D_800C4D7C || D_800C5C24 == D_800C4D7C ||
            D_800C5C28 == D_800C4D7C || D_800C5C2C == D_800C4D7C || D_800C5C30 == D_800C4D7C) {
            result = -1;
            break;
        }
        func_800BC544(&D_800C9868, &buf.v);
        pos.vx = D_800DBFB8[D_800C4D7C].position.vx - buf.v.vx;
        pos.vy = D_800DBFB8[D_800C4D7C].position.vy - buf.v.vy;
        pos.vz = D_800DBFB8[D_800C4D7C].position.vz - buf.v.vz;
        angle = ratan2(-pos.vz, pos.vx);
        angle = getAngleDelta(angle, D_800C977A);
        if (!(angle <= FUNC_800AF28C_SLOT_ANGLE_MAX)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF1E:
        result = -1;
        break;
    case SCRIPT_OP_FF20:
        if (D_800C4DB4 != 0) {
            break;
        }
        if (p->param == FUNC_800AF28C_PARAM_SPECIAL_FFFF) {
            axis0 = D_800C96D8[0] != -1 ? D_800C96D8[0] - 128 : 0;
            axis1 = D_800C96D8[1] != -1 ? D_800C96D8[1] - 128 : 0;
            axis2 = D_800C96D8[2] != -1 ? D_800C96D8[2] - 128 : 0;
            axis3 = D_800C96D8[3] != -1 ? D_800C96D8[3] - 128 : 0;
            moved = 0;
            if (abs(axis0) >= FUNC_800AF28C_AXIS_LIMIT ||
                abs(axis1) >= FUNC_800AF28C_AXIS_LIMIT ||
                abs(axis2) >= FUNC_800AF28C_AXIS_LIMIT ||
                abs(axis3) >= FUNC_800AF28C_AXIS_LIMIT) {
                moved = 1;
            }
            if (D_800C4DBC != 0) {
                result = -1;
            } else if (!(D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % 2]) & p->param) && !moved) {
                result = -1;
            }
        } else if (D_800C4DBC != 0) {
            result = -1;
        } else if (!(D_800D2278[D_800C4D04] & (D_800D2278[D_800C4D04] ^ D_800D2278[(D_800C4D04 + 1) % 2]) & p->param)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF18:
        if (p->param == FUNC_800AF28C_PARAM_UNK32) {
            if (D_800D23D8[0] != D_800D23D8_STATE_6) {
                result = -1;
            }
        } else if (p->param == FUNC_800AF28C_PARAM_UNK30) {
            if (D_800D23D8[0] != D_800D23D8_STATE_9) {
                result = -1;
            }
        } else {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF19:
        if (p->param == FUNC_800AF28C_PARAM_UNK32) {
            if (D_800D23D8[0] != D_800D23D8_STATE_5) {
                result = -1;
            }
        } else if (p->param == FUNC_800AF28C_PARAM_UNK30) {
            if (D_800D23D8[0] != D_800D23D8_STATE_8) {
                result = -1;
            }
        } else {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF21:
        if (D_800C4DB0 == 0 && p->param != ((D_800D226C->unk6C.word & SLOT_FLAG_CMD_MIRROR) != 0)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF22:
        if (p->param != D_800C4D64 - D_800C97A0->unk04) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF25:
        if (D_800D23D8[0] != p->param) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF27:
        if ((s16)p->param >> 8 != ((D_800D226C->flags[(s8)p->param >= 32] >> ((s8)p->param & 0x1F)) & 1)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF29:
        D_800C97A4 = func_8009D864(p->param);
        if (D_800C97A4 < 0) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF2A:
        if (p->param != D_800C97A4) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF2C:
        if ((s16)p->param >> 8 != func_8009D9C8((s8)p->param)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF2D:
        if (D_800D226C->bytes[(s8)p->param] != p->param >> 8) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF2F:
        lo = func_8009CC3C();
        hi = func_8009CC3C();
        if (!((u16)(lo | (hi << 8)) < p->param)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF30:
        if (!(D_800D226C->bytes[(s8)p->param] < p->param >> 8)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF31:
        if (!(p->param >> 8 < D_800D226C->bytes[(s8)p->param])) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF32:
        if (p->param == !(D_800C4D64->flag & CMDDESC_FLAG_UNK8)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF33:
        if ((u8)p->param != D_800C4D64->type) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF34:
        if (p->param != g_battleConfig.battleSceneId) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF35:
        if (p->param != (g_battleConfig.result == BATTLE_RESULT_WIN)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF38:
        if (p->param != (D_800C4D50 != 0)) {
            result = -1;
        }
        break;
    case SCRIPT_OP_FF39:
        if (p->param != g_gameState.mainData.fieldCF0) {
            result = -1;
        }
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/**
 * @brief Inverse of @c func_800B00D8 — map a marker code back to raw kind.
 *
 * Accepts @p kind in @c [0, 0x84); returns the compact marker byte used
 * by surrounding slot code. Out-of-range or unmapped kinds return @c -1.
 */
s32 func_800B0010(u32 kind) {
    s32 out = -1;
    if (kind < 0x84) {
        switch (kind) {
            case 0x01: out = 4;    break;
            case 0x02: out = 5;    break;
            case 0x06: out = 6;    break;
            case 0x00:
            case 0x03:
            case 0x04:
            case 0x05:
            case 0x07:
            case 0x08:
            case 0x09: out = 0;    break;
            case 0x83: out = 0x46; break;
            case 0x22: out = 0x51; break;
            case 0x23: out = 0x52; break;
            case 0x24: out = 0x53; break;
            case 0x25: out = 0x54; break;
            case 0x26: out = 0x55; break;
            case 0x27: out = 0x56; break;
            case 0x28: out = 0x57; break;
            case 0x20: out = 0x4A; break;
            case 0x30: out = 0x40; break;
            case 0x31: out = 2;    break;
            case 0x32: out = 1;    break;
            case 0x41: out = 0x4D; break;
            case 0x42: out = 0x4E; break;
            case 0x21: out = 0x49; break;
        }
    }
    return out;
}

/**
 * @brief Remap a raw slot-kind byte into a compact marker code.
 *
 * Lookup helper used by world-engine slot classifiers. Accepts an 8-bit
 * @p kind; returns @c -1 for values >= @c 0x58 or for cases left blank in
 * the table. Covered cases (partial): menu items @c 0x00-0x06, level
 * markers @c 0x40/0x41, string groups @c 0x49-0x4E, and the @c 0x51-0x57
 * command row.
 */
s32 func_800B00D8(u32 kind) {
    s32 out = -1;
    if (kind < 0x58) {
        switch (kind) {
            case 0x00: out = 0;    break;
            case 0x04: out = 1;    break;
            case 0x05: out = 2;    break;
            case 0x06: out = 6;    break;
            case 0x46: out = 0x83; break;
            case 0x51: out = 0x22; break;
            case 0x52: out = 0x23; break;
            case 0x53: out = 0x24; break;
            case 0x54: out = 0x25; break;
            case 0x55: out = 0x26; break;
            case 0x56: out = 0x27; break;
            case 0x57: out = 0x28; break;
            case 0x4A:
            case 0x4B: out = 0x20; break;
            case 0x40:
            case 0x41: out = 0x30; break;
            case 0x02:
            case 0x03: out = 0x31; break;
            case 0x01: out = 0x32; break;
            case 0x4D: out = 0x41; break;
            case 0x4E: out = 0x42; break;
            case 0x49: out = 0x21; break;
        }
    }
    return out;
}

s32 func_800B01A0(s16 arg0, s16 arg1, VECTOR *arg2, SVECTOR *arg3, s8 *arg4, s16 *arg5) {
    SVECTOR vec;
    DVECTOR scr;
    SVECTOR cell;
    SVECTOR delta;
    VECTOR savedTrans;
    s32 depth;
    s16 cellId;
    s32 status;

    status = FUNC_800B01A0_STATUS_UNSET;
    gte_sttr(&savedTrans);
    gte_ldtr(0, 0, 0);

    cellId = worldPosToCell(arg2, &cell);
    // ABS from common.h tests x <= 0 and doesn't match, the original tests x > 0
    if (!((func_800A4700(cellId, arg1) > 0 ? func_800A4700(cellId, arg1) : -func_800A4700(cellId, arg1)) < FUNC_800B01A0_MAX_CELL_DIST &&
          (func_800A475C(cellId, arg1) > 0 ? func_800A475C(cellId, arg1) : -func_800A475C(cellId, arg1)) < FUNC_800B01A0_MAX_CELL_DIST)) {
        status = 0;
        if (arg4 != NULL) {
            *arg4 = 0;
        }
    } else {
        if (arg4 != NULL) {
            *arg4 = 1;
        }
    }

    func_800AC9F4(&delta, arg0, cellId);
    vec.vx = D_800DB0E8.vx + delta.vx + cell.vx;
    vec.vy = D_800DB0E8.vy + delta.vy + cell.vy;
    vec.vz = D_800DB0E8.vz + delta.vz + cell.vz;

    gte_ldv0(&vec);
    gte_rtps();
    gte_stsz(&depth);
    depth = (depth >> 2) - D_800C4D30;
    if (depth >= 0) {
        s16 tmp = cell.vy * (ONE - depth) / ONE;
        depth >>= 6;
        cell.vy = tmp + depth * depth;
    }

    if (status == FUNC_800B01A0_STATUS_UNSET) {
        vec.vy = D_800DB0E8.vy + delta.vy + cell.vy;
        gte_ldv0(&vec);
        gte_rtps();
        gte_stsxy(&scr);
        status = 0;
        if (scr.vx >= FUNC_800B01A0_SCREEN_MIN_X && scr.vx < FUNC_800B01A0_SCREEN_MAX_X) {
            status = scr.vy >= FUNC_800B01A0_SCREEN_MIN_Y;
        }
    }

    if (arg5 != NULL) {
        *arg5 = cellId;
    }
    arg3->vx = delta.vx + cell.vx;
    arg3->vy = delta.vy + cell.vy;
    arg3->vz = delta.vz + cell.vz;

    gte_SetTransVector(&savedTrans);
    return status;
}

#ifdef NON_MATCHING
void func_800B04CC(SVECTOR *ang, MATRIX *m, u8 *flags, u8 *v) {
    SVECTOR rot;
    SVECTOR scr;
    VECTOR pos;
    s16 viewY;
    s16 viewX;
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 code;
    s32 marker;
    s32 mode;
    s32 type;
    SlotEntry *slot;
    SlotEntry *slot2;
    TrackEntry *track;
    ActorRecord *actor;

    viewX = func_800A5DC8(D_800D23C0.x, D_800D23C0.y);
    SetRotMatrix(m);
    SetTransMatrix(m);
    viewY = func_800A5DC8(D_800C9868.vx, D_800C9868.vy);

    for (i = 0; i < D_800C5B50; i++) {
        slot = &D_800DBFB8[i];
        idx = slot->lookupIdx;
        code = func_800B00D8(slot->marker);
        marker = slot->marker;
        slot->unk13 = -1;
        slot->unk24 = -1;
        if ((code >= VEHICLE_ON_FOOT && code <= VEHICLE_UNK09) || code == VEHICLE_UNK80) {
            if (((D_800C4D38 >= VEHICLE_ON_FOOT && D_800C4D38 <= VEHICLE_UNK09) || D_800C4D38 == VEHICLE_UNK80) && D_800C4DC8 != 0) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (!(D_800C4D38 >= VEHICLE_ON_FOOT && D_800C4D38 <= VEHICLE_UNK09) && D_800C4D38 != VEHICLE_UNK80 && D_800C4D38 != VEHICLE_CHOCOBO) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
        }
        if (code == VEHICLE_CHOCOBO && D_800C4D38 != code && D_800C5BFC == 0) {
            D_800DDB00[idx]->unk60 = 1;
            continue;
        }
        if (marker == SLOT_MARKER_UNK2) {
            type = D_800C4D68->type;
            if (type < FUNC_800B04CC_TYPE_LIMIT) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (D_800D23D8[0] == D_800D23D8_STATE_7 && (D_800C5BFC == 0 || D_800C5BFC == D_800C5BFC_STATE_5)) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
        }
        if (marker == SLOT_MARKER_UNK3) {
            mode = D_800C5BFC;
            if (mode == D_800C5BFC_STATE_4 && D_800DCABA == -1) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (mode == D_800C5BFC_STATE_5) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            if (D_800DC9B8[D_800DCAB9].unkE != 0) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
        }
        if (flags[0] == 1 && i == D_800C5C18) {
            continue;
        }
        if (slot->unk11 == SLOT_ENTRY_UNK11_1) {
            slot->vec.vz = D_800D23D0 << 4;
        } else if (marker == SLOT_MARKER_UNK5D) {
            slot->vec.vy = D_800D23D0 << 3;
        } else if (marker == SLOT_MARKER_UNK60) {
            slot->vec.vy = -D_800D23D0 << 1;
        } else if (slot->unk11 == SLOT_ENTRY_UNK11_2) {
            slot->vec.vy = D_800D23D0 << 3;
        } else if (slot->unk11 == SLOT_ENTRY_UNK11_3) {
            slot->vec.vy += D_800D23D0 << 3;
        } else if (slot->unk11 == SLOT_ENTRY_UNK11_4) {
            slot->vec.vx = FUNC_800B04CC_UNK11_4_VX;
            slot->vec.vz = D_800D23D0 << 3;
        }
        rot = slot->vec;
        rot.vy += func_800BC5E0(marker);
        if (D_800C5C28 == i) {
            rot.vz = func_800BC218(marker, &slot->position, &rot);
            if ((D_800C4D38 >= VEHICLE_CAR && D_800C4D38 <= VEHICLE_UNK28) || D_800C4D38 == VEHICLE_UNK84) {
                rot.vz += func_800BDA08();
            }
        }
        if (idx >= 0) {
            slot->unk24 = func_800B01A0(viewY, viewX, &slot->position, &slot->unk1C, &slot->unk13, NULL);
            if (slot->unk24 == 0) {
                D_800DDB00[idx]->unk60 = 1;
                continue;
            }
            D_800DDB00[idx]->unk60 = 0;
            if ((code >= VEHICLE_ON_FOOT && code <= VEHICLE_UNK09) || code == VEHICLE_UNK80) {
                type = D_800C4D64->type;
                if (type < FUNC_800B04CC_TYPE_LIMIT) {
                    D_800DDB00[idx]->unk60 = 1;
                    continue;
                }
            }
            if ((code >= VEHICLE_ON_FOOT && code <= VEHICLE_UNK09) || code == VEHICLE_UNK80) {
                D_800C4D54 = func_800B454C(marker, idx);
            } else if (marker == SLOT_MARKER_UNK2) {
                D_800C5C38 = func_800B454C(SLOT_MARKER_UNK2, idx);
            } else if (marker == SLOT_MARKER_UNK3) {
                D_800C5C3C = func_800B454C(SLOT_MARKER_UNK3, idx);
            } else if (marker == SLOT_MARKER_UNK1) {
                D_800C5C40 = func_800B454C(SLOT_MARKER_UNK1, idx);
            }
            if (code == VEHICLE_RAGNAROK) {
                scr = slot->unk1C;
                scr.vy -= FUNC_800B04CC_SCR_Y_OFFSET;
                func_800C0084(idx, &scr, 0);
            } else {
                func_800C0084(idx, &slot->unk1C, 0);
            }
            func_800C0154(idx, &rot, 0);
            func_800C239C(idx, 0x10, &D_800DB0DC, 0);
            if (!((code >= VEHICLE_ON_FOOT && code <= VEHICLE_UNK09) || code == VEHICLE_UNK80 || (code >= VEHICLE_CAR && code <= VEHICLE_UNK28) || code == VEHICLE_UNK84 || marker == SLOT_MARKER_UNK1)) {
                if (code != VEHICLE_CHOCOBO || D_800C5BFC != 4) {
                    if (marker != SLOT_MARKER_UNK3 && marker != SLOT_MARKER_UNK40) {
                        continue;
                    }
                }
            }
            func_800B6968(code, slot);
        } else {
            slot->unk24 = func_800B01A0(viewY, viewX, &slot->position, &slot->unk1C, &slot->unk13, NULL);
            if (slot->unk24 == 0) {
                continue;
            }
            if (marker == SLOT_MARKER_UNK41 && slot->position.vy > 0x40) {
                continue;
            }
            if (marker == SLOT_MARKER_UNK5E) {
                if (D_800C4D98 == 0 || D_800C4D98 == 4 || D_800C4D98 == 1) {
                    continue;
                }
            }
            func_800B0EAC(marker - SLOT_MARKER_UNK40, m, &slot->unk1C, &rot, D_800C9720);
            if (!((code >= VEHICLE_ON_FOOT && code <= VEHICLE_UNK09) || code == VEHICLE_UNK80 || (code >= VEHICLE_CAR && code <= VEHICLE_UNK28) || code == VEHICLE_UNK84 || marker == SLOT_MARKER_UNK1)) {
                if (marker != SLOT_MARKER_UNK3 && marker != SLOT_MARKER_UNK40) {
                    continue;
                }
            }
            func_800B6968(code, slot);
        }
    }

    for (i = 0; i < D_800C5B58; i++) {
        slot2 = &D_800C5B5C[i];
        slot2->unk13 = -1;
        slot2->unk24 = -1;
        slot2->unk24 = func_800B01A0(viewY, viewX, &slot2->position, &slot2->unk1C, &slot2->unk13, NULL);
        if (slot2->unk24 != 0) {
            if (slot2->unk11 == SLOT_ENTRY_UNK11_1) {
                slot2->vec.vz = D_800D23D0 << 4;
            } else if (slot2->unk11 == SLOT_ENTRY_UNK11_2) {
                slot2->vec.vy = D_800D23D0 << 3;
            }
            func_800B0EAC(slot2->marker - SLOT_MARKER_UNK40, m, &slot2->unk1C, &slot2->vec, D_800C9720);
        }
    }

    for (j = 0, actor = D_800DD6A8; flags[j + 2] != FUNC_800AE31C_MODE_NONE && j < FUNC_800AE31C_ACTOR_COUNT; j++, actor++) {
        track = actor->unk18;
        for (i = 0; i < actor->unk02; i++, track++) {
            if (track->targetIdx != 0 && track->status == 1) {
                if (flags[0] == 1) {
                    func_800B0EAC(func_800B0010(D_800C4D38) - SLOT_MARKER_UNK40, m, &track->screen, &track->unk18.sv, D_800C9720);
                } else {
                    k = 0;
                    if (i != 0) {
                        k = i != 4;
                    }
                    func_800B0EAC(D_800C5984[flags[j + 2]].unk0[k] - SLOT_MARKER_UNK40, m, &track->screen, &track->unk18.sv, D_800C9720);
                }
            }
        }
    }

    func_800BFCC0(D_800D244C->primList, m);
    pos.vx = D_800C9868.vx;
    pos.vy = D_800C97F4;
    pos.vz = -D_800C9868.vy;
    func_800B01A0(viewY, viewX, &pos, &scr, NULL, NULL);
    SetRotMatrix(m);
    SetTransMatrix(m);
    gte_ldv0(&scr);
    gte_rtps();
    gte_stsxy(&D_800DD6A0);
    gte_stsz(&D_800C9FD4);
    D_800C9FD4 = (D_800C9FD4 >> 2) - 0x80;
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B04CC);
#endif

void func_800B0EAC(s8 modelIndex, MATRIX *arg1, SVECTOR *arg2, SVECTOR *arg3, WorldPrimBank *arg4) {
    MATRIX mat;
    SVECTOR offset;
    func_800B0EAC_vert stackVerts[0x100];
    func_800B0EAC_model *model;
    SVECTOR *src;
    func_800B0EAC_vert *dst;
    func_800B0EAC_vert *verts;
    s32 i;
    s32 flag;

    model = (func_800B0EAC_model *)(D_800C973C + ((s32 *)D_800C973C)[modelIndex]);
    src = (SVECTOR *)&((func_800B0EAC_quad *)&model->unk8[model->unk0])[model->unk2];
    ApplyMatrixSV(arg1, arg2, &offset);
    if (modelIndex == FUNC_800B0EAC_MODEL_YXZ) {
        RotMatrixYXZ(arg3, &mat);
    } else {
        RotMatrix(arg3, &mat);
    }
    MulMatrix2(arg1, &mat);
    mat.t[0] = arg1->t[0] + offset.vx;
    mat.t[1] = arg1->t[1] + offset.vy;
    mat.t[2] = arg1->t[2] + offset.vz;
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    if (model->unk6 > FUNC_800B0EAC_SCRATCH_VERTS) {
        dst = verts = stackVerts;
    } else {
        dst = verts = (func_800B0EAC_vert *)getScratchAddr(0);
    }
    for (i = 0; i < model->unk6; i += 3, src += 3, dst += 3) {
        gte_ldv3c(src);
        gte_rtpt();
        if (i != 0) {
            flag = dst[-3].unk0.half.unk0 < FUNC_800B0EAC_SCREEN_W;
            if (dst[-3].unk0.half.unk2 < FUNC_800B0EAC_SCREEN_H) {
                flag |= FUNC_800B0EAC_VERT_Y_ON_SCREEN;
            }
            dst[-3].unk6 = flag;
            flag = dst[-2].unk0.half.unk0 < FUNC_800B0EAC_SCREEN_W;
            if (dst[-2].unk0.half.unk2 < FUNC_800B0EAC_SCREEN_H) {
                flag |= FUNC_800B0EAC_VERT_Y_ON_SCREEN;
            }
            dst[-2].unk6 = flag;
            flag = dst[-1].unk0.half.unk0 < FUNC_800B0EAC_SCREEN_W;
            if (dst[-1].unk0.half.unk2 < FUNC_800B0EAC_SCREEN_H) {
                flag |= FUNC_800B0EAC_VERT_Y_ON_SCREEN;
            }
            dst[-1].unk6 = flag;
        }
        gte_stsxy3(&dst[0].unk0, &dst[1].unk0, &dst[2].unk0);
        gte_stsz3(&dst[0].unk4, &dst[1].unk4, &dst[2].unk4);
    }
    flag = dst[-3].unk0.half.unk0 < FUNC_800B0EAC_SCREEN_W;
    if (dst[-3].unk0.half.unk2 < FUNC_800B0EAC_SCREEN_H) {
        flag |= FUNC_800B0EAC_VERT_Y_ON_SCREEN;
    }
    dst[-3].unk6 = flag;
    flag = dst[-2].unk0.half.unk0 < FUNC_800B0EAC_SCREEN_W;
    if (dst[-2].unk0.half.unk2 < FUNC_800B0EAC_SCREEN_H) {
        flag |= FUNC_800B0EAC_VERT_Y_ON_SCREEN;
    }
    dst[-2].unk6 = flag;
    flag = dst[-1].unk0.half.unk0 < FUNC_800B0EAC_SCREEN_W;
    if (dst[-1].unk0.half.unk2 < FUNC_800B0EAC_SCREEN_H) {
        flag |= FUNC_800B0EAC_VERT_Y_ON_SCREEN;
    }
    dst[-1].unk6 = flag;
    arg4->ft3.base = func_800B1174(model, verts, arg4->ft3.base, arg4->ft3.end);
    arg4->ft4.base = func_800B13B8(model, verts, arg4->ft4.base, arg4->ft4.end);
    SetRotMatrix(arg1);
    SetTransMatrix(arg1);
}

static POLY_FT3 *func_800B1174(func_800B0EAC_model *model, func_800B0EAC_vert *verts, POLY_FT3 *prim, POLY_FT3 *end) {
    s32 opz;
    s32 otz;
    s32 i;
    func_800B0EAC_tri *tri;
    func_800B0EAC_vert *a;
    func_800B0EAC_vert *b;
    func_800B0EAC_vert *c;

    tri = model->unk8;
    for (i = 0; i < model->unk0; i++, tri++) {
        if (!(prim < end - 1)) {
            break;
        }
        a = &verts[tri->unk0];
        b = &verts[tri->unk1];
        c = &verts[tri->unk2];
        gte_ldsxy3(a->unk0.word, b->unk0.word, c->unk0.word);
        gte_nclip();
        if ((s16)(a->unk6 | b->unk6 | c->unk6) != (FUNC_800B0EAC_VERT_Y_ON_SCREEN | FUNC_800B0EAC_VERT_X_ON_SCREEN)) {
            continue;
        }
        prim->r0 = D_800DB0DC.r;
        prim->g0 = D_800DB0DC.g;
        prim->b0 = D_800DB0DC.b;
        setSemiTrans(prim, tri->unk3 & FUNC_800B0EAC_FACE_SEMI_TRANS);
        gte_stopz(&opz);
        if (opz <= 0) {
            continue;
        }
        gte_ldsz3(a->unk4, b->unk4, c->unk4);
        gte_avsz3();
        gte_stotz(&otz);
        if ((u32)otz >= FUNC_800B0EAC_OTZ_LIMIT) {
            continue;
        }
        gte_stsxy3_ft3(prim);
        *(u32 *)&prim->u0 = (tri->unkA << 16) | tri->unk4;
        *(u32 *)&prim->u1 = (model->unk4 << 16) | tri->unk6;
        *(u32 *)&prim->u2 = tri->unk8;
        addPrim(&D_800D244C->primList[otz >> 1], prim);
        prim++;
    }
    return prim;
}

static POLY_FT4 *func_800B13B8(func_800B0EAC_model *model, func_800B0EAC_vert *verts, POLY_FT4 *prim, POLY_FT4 *end) {
    func_800B0EAC_quad *quad;
    func_800B0EAC_vert *v0;
    func_800B0EAC_vert *v1;
    func_800B0EAC_vert *v2;
    func_800B0EAC_vert *v3;
    s32 opz;
    s32 otz;
    s32 i;

    quad = (func_800B0EAC_quad *)&model->unk8[model->unk0];
    for (i = 0; i < model->unk2; i++, quad++) {
        if (prim >= end - 1) {
            break;
        }
        v0 = &verts[quad->unk0];
        v1 = &verts[quad->unk1];
        v2 = &verts[quad->unk2];
        v3 = &verts[quad->unk3];
        gte_ldsxy3(v0->unk0.word, v1->unk0.word, v2->unk0.word);
        gte_nclip();
        if ((s16)(v0->unk6 | v1->unk6 | v2->unk6 | v3->unk6) == (FUNC_800B0EAC_VERT_Y_ON_SCREEN | FUNC_800B0EAC_VERT_X_ON_SCREEN)) {
            prim->r0 = D_800DB0DC.r;
            prim->g0 = D_800DB0DC.g;
            prim->b0 = D_800DB0DC.b;
            setSemiTrans(prim, quad->unkE & FUNC_800B0EAC_FACE_SEMI_TRANS);
            gte_stopz(&opz);
            if (opz > 0) {
                gte_ldsz4(v0->unk4, v1->unk4, v2->unk4, v3->unk4);
                gte_avsz4();
                gte_stsxy3_ft3(prim);
                gte_stotz(&otz);
                if ((u32)otz < FUNC_800B0EAC_OTZ_LIMIT) {
                    *(s32 *)&prim->x3 = v3->unk0.word;
                    *(u32 *)&prim->u0 = (quad->unkC << 16) | quad->unk4;
                    *(u32 *)&prim->u1 = (model->unk4 << 16) | quad->unk6;
                    *(u32 *)&prim->u2 = quad->unk8;
                    *(u32 *)&prim->u3 = quad->unkA;
                    addPrim(&D_800D244C->primList[otz >> 1], prim);
                    prim++;
                }
            }
        }
    }
    return prim;
}

void func_800B164C(SceneState *arg0, Slot *arg1, u8 *arg2, VECTOR *arg3) {
    D_800C4D38 = arg0->vehicle;
    if (g_worldTransfer.mode == WORLD_ENTER_FROM_BATTLE || g_worldTransfer.mode == WORLD_ENTER_FROM_MENU ||
        g_worldTransfer.mode == WORLD_ENTER_FROM_LOAD ||
        (g_worldTransfer.mode == WORLD_ENTER_FROM_FIELD &&
            g_worldTransfer.param.entrance.entranceIndex == FUNC_800B164C_UNK_3E)) {
        func_800B438C(D_800D226C, arg0->mode);
    } else if (arg2[0] == FUNC_800B164C_UNK_1) {
        func_800BC51C(&D_800DD6C0->vecA, arg3);
    } else if (arg2[0] == FUNC_800B164C_UNK_2 || arg2[0] == FUNC_800B164C_UNK_3) {
        func_800BC51C(&D_800DD6C0->vecB, arg3);
    } else if (D_800D23D8[0] == FUNC_800B164C_UNK_4) {
        func_800BC51C(&D_800DD6E4->vecB, arg3);
    } else if (arg0->mode == 0) {
        arg3->vx = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unk0;
        arg3->vy = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unk4;
        arg3->vz = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unk8;
        D_800D239A = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unkA << 4;
        // The match needs z cleared before x, and y stored last.
        D_800C9770[1].vz = 0;
        D_800C9770[1].vx = 0;
        D_800C9770[1].vy = D_800D2120[g_worldTransfer.param.entrance.entranceIndex].unkB << 4;
    } else if (D_800C5C18 >= 0) {
        SlotEntry *entry = &D_800DBFB8[D_800C5C18];
        arg3->vx = entry->position.vx;
        arg3->vy = -entry->position.vz;
        arg3->vz = entry->position.vy;
    }
    func_800B18B8(arg2, arg3, D_800C9770);
    D_800C4D44 = func_800BD998(D_800C4D38);
    D_800C4D28 = arg1->unk6C.bytes.unk6E;
}

void func_800B18B8(u8 *arg0, VECTOR *arg1, SVECTOR *arg2) {
    SlotEntry *slot;
    if (D_800C5C18 >= 0) {
        slot = &D_800DBFB8[D_800C5C18];
        func_800BC544(arg1, &slot->position);
        slot->vec = arg2[1];
    }
    if (D_800C5C1C >= 0) {
        if (D_800C4D38 == VEHICLE_CHOCOBO && D_800C5BFC == 0) {
            slot = &D_800DBFB8[D_800C5C1C];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C20 >= 0) {
        if (D_800C5BFC == 0) {
            slot = &D_800DBFB8[D_800C5C20];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C28 >= 0) {
        if ((D_800C4D38 >= VEHICLE_CAR && D_800C4D38 <= VEHICLE_UNK28) || D_800C4D38 == VEHICLE_UNK84) {
            slot = &D_800DBFB8[D_800C5C28];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C24 >= 0) {
        if (D_800C4D38 == VEHICLE_RAGNAROK) {
            slot = &D_800DBFB8[D_800C5C24];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C2C >= 0) {
        if (D_800C4D38 == VEHICLE_BALAMB_GARDEN) {
            slot = &D_800DBFB8[D_800C5C2C];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
    if (D_800C5C30 >= 0) {
        if (D_800C4D38 == VEHICLE_BALAMB_GARDEN) {
            slot = &D_800DBFB8[D_800C5C30];
            func_800BC544(arg1, &slot->position);
            slot->vec = arg2[1];
        }
    }
}

s32 func_800B1BCC(WorldFlags *flags) {
    s32 result;
    s32 i;
    s32 ret;
    s32 found;
    s32 mode;
    s32 msg;
    s32 first;
    s32 last;

    result = -1;
    if (D_800C4D38 >= VEHICLE_TRAIN && D_800C4D38 < VEHICLE_TRAIN + FUNC_800AF28C_TRAIN_COUNT) {
        if (flags->opParam == 3) {
            i = 0;
        } else if (flags->opParam == 4) {
            i = 1;
        } else {
            return -1;
        }
        // func_800BD640's match needs the byte-aligned SlotTarget view of an ActorRecord.
        ret = func_800BD640(flags->actorMode[i], (SlotTarget *)&D_800DD6A8[i]);
        if (ret >= 0) {
            if ((D_800D243F[0] & D_800D243F_FLAG_40) && ret == 1) {
                func_800B1FD0(flags, 1);
            } else {
                if (D_800DD6A8[i].unk1C > 0 && (D_800DD6A8[i].unk03 == 1 || D_800DD6A8[i].unk03 == 2)) {
                    switch (ret) {
                    case 1:
                        first = FUNC_800B1BCC_STR_5;
                        break;
                    case 0:
                        first = FUNC_800B1BCC_STR_4;
                        break;
                    default:
                        first = FUNC_800B1BCC_STR_6;
                        break;
                    }
                    func_8009B550(0, first, NULL, 1, 2, 1, 2);
                    D_800DD6A8[i].unk1C = -1;
                }
                result = ret;
                ret = func_8009D864(0);
                if (ret >= 0) {
                    func_8009D8A8(0);
                    if (ret == 0) {
                        func_800B1FD0(flags, result);
                    }
                    D_800DD6A8[i].unk1C = 0;
                }
            }
        }
    }
    if (((D_800C4D38 >= VEHICLE_ON_FOOT && D_800C4D38 < VEHICLE_ON_FOOT + FUNC_800B1BCC_ON_FOOT_COUNT) || D_800C4D38 == VEHICLE_UNK80) && (flags->opParam == 0 || flags->opParam == D_800D23D8_STATE_14)) {
        found = func_800BE958();
        if (found >= 0) {
            result = found;
            if (found == func_800BD640(flags->actorMode[0], (SlotTarget *)&D_800DD6A8[0])) {
                i = 0;
                mode = 3;
            } else if (found == func_800BD640(flags->actorMode[1], (SlotTarget *)&D_800DD6A8[1])) {
                i = 1;
                mode = 4;
            } else {
                return result;
            }
            if (D_800DD6A8[i].unk1C > 0) {
                if (found == 1) {
                    msg = FUNC_800B1BCC_STR_7;
                } else if (found == 0) {
                    msg = FUNC_800B1BCC_STR_8;
                    if (D_800DD6A8[i].flag1E == -1) {
                        msg = FUNC_800B1BCC_STR_7;
                    }
                } else if (found == 2) { // found can only be 0, 1 or 2 here.
                    msg = FUNC_800B1BCC_STR_9;
                    if (D_800DD6A8[i].flag1E == -1) {
                        msg = FUNC_800B1BCC_STR_7;
                    }
                }
                func_8009B550(0, msg, NULL, 1, 2, 1, 2);
                D_800DD6A8[i].unk1C = -1;
                D_800D23D8[0] = D_800D23D8_STATE_14;
            } else {
                ret = func_8009D864(0);
                if (ret < 0) {
                    return result;
                }
                func_8009D8A8(0);
                if (ret == 0) {
                    if (func_800BD040(FUNC_800B1BCC_AMOUNT)) {
                        func_800BD058(FUNC_800B1BCC_AMOUNT);
                        func_800B20E4(flags, i, mode, found);
                    } else {
                        func_8009B358(FUNC_800B1BCC_SLOT_9, FUNC_800B1BCC_STR_10, NULL);
                        D_800D23D8[0] = 0;
                    }
                } else if (ret == 1) {
                    D_800D23D8[0] = 0;
                }
                D_800DD6A8[i].unk1C = 0;
            }
        }
    } else if (D_800C4D38 == VEHICLE_RAGNAROK && (flags->opParam == 0 || flags->opParam == D_800D23D8_STATE_14)) {
        last = func_800BE958();
        if (last >= 0) {
            if (last == 3) {
                result = last;
            }
        }
    }
    return result;
}

void func_800B1FD0(WorldFlags *flags, s32 arg1) {
    VECTOR unused; // never used, but the compiled code only matches the original with it
    s32 i;
    s32 marker;
    SVECTOR *rot;

    for (i = 0; i < D_800C5B50; i++) {
        marker = func_800B00D8(D_800DBFB8[i].marker);
        if ((marker >= 0 && marker < 10) || marker == VEHICLE_UNK80) {
            D_800C5C18 = i;
            break;
        }
    }
    flags->opParam = 0;
    D_800C4D38 = marker;
    D_800C4D2C = D_800C4D2C_FLAG_80000000;
    D_800C9868.vx = D_800CA034[arg1].unk0;
    D_800C9868.vy = D_800CA034[arg1].unk4;
    D_800C9868.vz = D_800CA034[arg1].unk8;
    rot = &D_800C9770[1];
    rot->vx = 0;
    rot->vy = 0;
    rot->vz = 0;
    func_800B18B8(&flags->opParam, &D_800C9868, D_800C9770);
    D_800C9878 = NULL;
}

void func_800B20E4(WorldFlags *flags, s32 arg1, s32 arg2, s32 arg3) {
    s32 param;
    s32 val;

    flags->opParam = arg2;
    val = VEHICLE_TRAIN;
    if (arg3 == 2) {
        val = VEHICLE_UNK15;
    }
    D_800C4D38 = val;
    D_800C4D2C = 1;
    func_800BC51C(&D_800DD6A8[arg1].unk18[2].pos, &D_800C9868);
    if (arg3 == 1) {
        func_800B7240(65);
        D_800C987C = 0;
    } else if (arg3 == 0) {
        param = D_800DD6A8[arg1].flag1E != -1 ? 64 : 65;
        func_800B7240(param);
        D_800C987C = func_800BE5F8(D_800C9878);
    } else if (arg3 == 2) {
        param = D_800DD6A8[arg1].flag1E == -1 ? 67 : 66;
        func_800B7240(param);
        D_800C987C = func_800BE5F8(D_800C9878);
    }
}

#ifdef NON_MATCHING
s32 func_800B21EC(WorldSpriteRec *arg0, s32 arg1, s32 arg2, s32 arg3) {
    SVECTOR pts[FUNC_800B21EC_SHAPE_POINTS + WORLD_FAN_SPRITES]; // the shape func_800B5ADC fills, then the five fan points
    SVECTOR *cell;
    SVECTOR diff;
    SVECTOR delta;
    VECTOR sq;
    SlotEntry *slot;
    ActorRecord *actor;
    TrackEntry *entry;
    s16 extent;
    s16 markerUnk4;
    s16 height;
    s16 angle;
    s16 y;
    s32 kind;
    s32 found;
    s32 near;
    s32 second;
    s32 ret;
    s32 i;
    s32 j;

    found = -1;
    if (D_800C4D20 == 0) {
        return found;
    }
    angle = func_800A5DC8(D_800C9868.vx, D_800C9868.vy);
    for (i = 0; i < WORLD_FAN_SPRITES; i++) {
        func_800AC9F4(&delta, angle, arg0->sprite[i].cellId);
        cell = &arg0->sprite[i].cell;
        pts[FUNC_800B21EC_SHAPE_POINTS + i].vx = cell->vx + delta.vx;
        pts[FUNC_800B21EC_SHAPE_POINTS + i].vy = cell->vy + delta.vy;
        pts[FUNC_800B21EC_SHAPE_POINTS + i].vz = cell->vz + delta.vz;
    }
    func_800B5974(func_800B0010(arg1), &extent, &markerUnk4, arg2);
    kind = FUNC_800B28C8_SHAPE_1;
    if (arg3 != 0) {
        kind = FUNC_800B28C8_SHAPE_4;
    }

    for (i = 0; i < D_800C5B50; i++) {
        slot = &D_800DBFB8[i];
        near = 0;
        if ((arg1 >= VEHICLE_ON_FOOT && arg1 < VEHICLE_ON_FOOT + FUNC_800B1BCC_ON_FOOT_COUNT) || arg1 == VEHICLE_UNK80 || arg1 == VEHICLE_CHOCOBO) {
            if (D_800C5C18 == i || D_800C5C1C == i || D_800C5C20 == i) {
                continue;
            }
        } else if (arg1 == VEHICLE_RAGNAROK) {
            if (D_800C5C18 == i || D_800C5C24 == i || D_800C5C1C == i || D_800C5C20 == i) {
                continue;
            }
        } else if ((arg1 >= VEHICLE_CAR && arg1 <= VEHICLE_UNK28) || arg1 == VEHICLE_UNK84) {
            if (D_800C5C18 == i || D_800C5C28 == i || D_800C5C1C == i || D_800C5C20 == i) {
                continue;
            }
        } else if (arg1 == VEHICLE_BALAMB_GARDEN) {
            if (D_800C5C18 == i || D_800C5C1C == i || D_800C5C20 == i || D_800C5C2C == i || D_800C5C30 == i) {
                continue;
            }
        }
        if (slot->marker == SLOT_MARKER_UNK5E) {
            continue;
        }
        if (((D_800C4D38 >= VEHICLE_CAR && D_800C4D38 <= VEHICLE_UNK28) || D_800C4D38 == VEHICLE_UNK84) &&
            D_800C5C28 == i) {
            continue;
        }
        if (D_800C4D38 == VEHICLE_RAGNAROK && D_800C5C24 == i) {
            continue;
        }
        if (D_800C4D38 == VEHICLE_BALAMB_GARDEN && (D_800C5C2C == i || D_800C5C30 == i)) {
            continue;
        }
        if (arg3 == 0) {
            if (D_800C4D38 == VEHICLE_BALAMB_GARDEN && (D_800C5C28 == i || D_800C5C24 == i)) {
                continue;
            }
            if (((D_800C4D38 >= VEHICLE_CAR && D_800C4D38 <= VEHICLE_UNK28) || D_800C4D38 == VEHICLE_UNK84) &&
                (arg1 == VEHICLE_BALAMB_GARDEN || arg1 == VEHICLE_RAGNAROK)) {
                near = 1;
            }
            if (D_800C4D38 == VEHICLE_CHOCOBO &&
                (slot->marker == SLOT_MARKER_UNK5D || slot->marker == SLOT_MARKER_UNK60)) {
                near = 1;
            }
        }
        if (slot->unk13 == 1 && func_800B28C8(kind, &pts[FUNC_800B21EC_SHAPE_POINTS], extent, markerUnk4, slot, arg2, arg3, near) != 0) {
            return i;
        }
    }

    if (arg1 >= VEHICLE_TRAIN && arg1 < VEHICLE_TRAIN + FUNC_800AF28C_TRAIN_COUNT) {
        return found;
    }
    if (D_800C4D38 == VEHICLE_BALAMB_GARDEN) {
        return found;
    }
    if (arg3 == 0) {
        kind = FUNC_800B28C8_SHAPE_1;
    }
    for (i = 0, actor = D_800DD6A8; D_800D23D8[i + 2] != FUNC_800AE31C_MODE_NONE; i++, actor++) {
        if (i >= FUNC_800AE31C_ACTOR_COUNT) {
            return found;
        }
        entry = actor->unk18;
        for (j = 0; j < actor->unk02; j++, entry++) {
            if (entry->targetIdx == 0 || entry->unk30 == 0) {
                continue;
            }
            second = j != 0 && j != 4;
            if (func_800B5ADC(D_800C5984[D_800D23D8[i + 2]].unk0[second], pts, &height, 0) == 0) {
                continue;
            }
            y = entry[entry->targetIdx].screen.vy;
            if (entry[entry->targetIdx].screen.vy > entry->screen.vy) {
                y = entry->screen.vy;
            }
            if (arg0->sprite[0].pos.vy < y - height - arg2) {
                continue;
            }
            diff.vx = pts[FUNC_800B21EC_SHAPE_POINTS].vx - entry->screen.vx;
            diff.vy = pts[FUNC_800B21EC_SHAPE_POINTS].vy - entry->screen.vy;
            diff.vz = pts[FUNC_800B21EC_SHAPE_POINTS].vz - entry->screen.vz;
            gte_ldsv(&diff);
            gte_SQR(0);
            gte_stlvnl(&sq);
            if (sq.vx + sq.vz > FUNC_800B28C8_DIST_MAX) {
                continue;
            }
            if (arg3 != 0 && kind == FUNC_800B28C8_SHAPE_4) {
                ret = func_800B33D8(&pts[FUNC_800B21EC_SHAPE_POINTS], extent, entry, pts);
            } else {
                ret = func_800B2F5C(&pts[FUNC_800B21EC_SHAPE_POINTS], entry, pts);
            }
            if (ret != 0) {
                return D_800C5B50;
            }
        }
    }
    return found;
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object6", func_800B21EC);
#endif

s32 func_800B28C8(s32 arg0, SVECTOR *arg1, s16 arg2, s16 arg3, SlotEntry *arg4, s32 arg5, s32 arg6, s32 arg7) {
    SVECTOR points[WORLD_FAN_SPRITES - 1];
    SVECTOR delta;
    VECTOR squares;
    s16 extent;
    s16 markerUnk4;
    s32 shape;
    s32 dist;

    // Each single-pass loop makes the compiler weigh the variable set inside it higher, and the original's registers only come out with both.
    if (arg6 != 0) {
        do {
            if (func_800B5974(arg4->marker, &extent, &markerUnk4, 0) == 0) {
                return 0;
            }
            shape = FUNC_800B28C8_SHAPE_4;
        } while (0);
    } else {
        do {
            shape = func_800B5ADC(arg4->marker, points, &markerUnk4, arg5);
            if (shape == 0) {
                return 0;
            }
        } while (0);
        if (shape == FUNC_800B28C8_SHAPE_4) {
            func_800B5974(arg4->marker, &extent, &markerUnk4, 0);
        }
    }
    if (arg6 == 0 && arg7 == 0) {
        if (arg1->vy - arg3 > arg4->unk1C.vy + arg5) {
            return 0;
        }
        if (arg1->vy < arg4->unk1C.vy - markerUnk4 - arg5) {
            return 0;
        }
    }
    delta.vx = arg1->vx - arg4->unk1C.vx;
    delta.vy = arg1->vy - arg4->unk1C.vy;
    delta.vz = arg1->vz - arg4->unk1C.vz;
    gte_ldsv(&delta);
    gte_SQR(0);
    gte_stlvnl(&squares);
    dist = squares.vx + squares.vz;
    if (dist > FUNC_800B28C8_DIST_MAX) {
        return 0;
    }
    if (shape == FUNC_800B28C8_SHAPE_4) {
        if (arg0 == FUNC_800B28C8_SHAPE_4) {
            delta.vz = arg2 + extent + arg5;
            gte_ldsv(&delta);
            gte_SQR(0);
            gte_stlvnl(&squares);
            if (dist < squares.vz) {
                return 1;
            }
        } else if (func_800B368C(arg1, arg4, extent + arg5) != 0) {
            return 1;
        }
    } else if (arg0 == FUNC_800B28C8_SHAPE_4) {
        if (func_800B310C(arg1, arg2 + arg5, arg4, points) != 0) {
            return 1;
        }
    } else if (func_800B2D94(arg1, arg4, points) != 0) {
        return 1;
    }
    return 0;
}

s32 func_800B2B6C(SlotEntry *arg0, SlotEntry *arg1, s32 arg2) {
    SVECTOR points[WORLD_FAN_SPRITES];
    WorldSpriteRec rec;
    WorldSprite *e;
    SVECTOR delta;
    s16 extent;
    s16 markerUnk4;
    s16 angle;
    s32 size;
    s32 vehicleSize;
    s32 result;
    s32 i;

    if (D_800C4D38 != VEHICLE_RAGNAROK) {
        if (D_800C4D38 == VEHICLE_BALAMB_GARDEN || (D_800C4D38 >= VEHICLE_CAR && D_800C4D38 <= VEHICLE_UNK28) || D_800C4D38 == VEHICLE_UNK84) {
            vehicleSize = FUNC_800B2B6C_SIZE_LARGE;
        } else {
            vehicleSize = FUNC_800B2B6C_SIZE_DEFAULT;
        }
    } else {
        vehicleSize = FUNC_800B2B6C_SIZE_RAGNAROK;
    }
    // The original copies the size into a second register as the loop starts, and only a second local matches that.
    for (i = 0, e = rec.sprite, size = vehicleSize; i < WORLD_FAN_SPRITES; i++, e++) {
        e->pos = arg0->position;
        if (i != 0) {
            if (i == 1) {
                e->pos.vx -= size;
            } else if (i == 2) {
                e->pos.vz += size;
            } else if (i == 3) {
                e->pos.vx += size;
            } else {
                e->pos.vz -= size;
            }
        }
        e->cellId = worldPosToCell(&e->pos, &e->cell);
    }

    angle = func_800A5DC8(D_800C9868.vx, D_800C9868.vy);
    e = rec.sprite;
    for (i = 0; i < WORLD_FAN_SPRITES; i++, e++) {
        func_800AC9F4(&delta, angle, e->cellId);
        // points[i].vx adds the index and the base in the other order, and only this form matches.
        (&points[i])->vx = e->cell.vx + delta.vx;
        (&points[i])->vy = e->cell.vy + delta.vy;
        (&points[i])->vz = e->cell.vz + delta.vz;
    }

    result = func_800B5974(arg0->marker, &extent, &markerUnk4, arg2);
    if (arg1->unk13 == 1 && func_800B28C8(result, points, extent, markerUnk4, arg1, arg2, 0, 0) != 0) {
        return 0;
    }
    return -1;
}

s32 func_800B2D94(SVECTOR *arg0, SlotEntry *arg1, SVECTOR *arg2) {
    MATRIX m;
    SVECTOR points[5];
    SVECTOR rot;
    SVECTOR angles;
    s32 i;
    s32 x;
    s32 z;

    memset(&angles, 0, sizeof(angles));
    angles.vy = arg1->vec.vy;
    rot = angles;
    rot.vy += func_800BC5E0(arg1->marker);
    RotMatrix(&rot, &m);
    gte_SetRotMatrix(&m);
    x = arg1->unk1C.vx;
    z = arg1->unk1C.vz;
    gte_ldtr(x, 0, z);
    points[0].vx = 0;
    points[0].vy = 0;
    points[0].vz = 0;
    gte_ldv0(&points[0]);
    gte_rt();
    gte_stsv(&points[0]);
    for (i = 0; i < 4; i++) {
        gte_ldv0(&arg2[i]);
        gte_rt();
        gte_stsv(&points[i + 1]);
    }
    for (i = 0; i < 5; i++) {
        if (func_800B3ED0(&points[1], &arg0[i]) != 0) {
            return 1;
        }
    }
    for (i = 0; i < 5; i++) {
        if (func_800B3ED0(&arg0[1], &points[i]) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_800B2F5C(SVECTOR *arg0, TrackEntry *arg1, SVECTOR *arg2) {
    MATRIX m;
    SVECTOR points[5];
    SVECTOR rot;
    SVECTOR angles;
    s32 i;
    s32 x;
    s32 z;

    memset(&angles, 0, sizeof(angles));
    angles.vy = arg1->unk18.half.yaw;
    rot = angles;
    RotMatrix(&rot, &m);
    gte_SetRotMatrix(&m);
    x = arg1->screen.vx;
    z = arg1->screen.vz;
    gte_ldtr(x, 0, z);
    points[0].vx = 0;
    points[0].vy = 0;
    points[0].vz = 0;
    gte_ldv0(&points[0]);
    gte_rt();
    gte_stsv(&points[0]);
    for (i = 0; i < 4; i++) {
        gte_ldv0(&arg2[i]);
        gte_rt();
        gte_stsv(&points[i + 1]);
    }
    for (i = 0; i < 5; i++) {
        if (func_800B3ED0(&points[1], &arg0[i]) != 0) {
            return 1;
        }
    }
    for (i = 0; i < 5; i++) {
        if (func_800B3ED0(&arg0[1], &points[i]) != 0) {
            return 1;
        }
    }
    return 0;
}
