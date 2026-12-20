#include "common.h"
#include "psxsdk/libgte.h"
#include "world/we_object2.h"
#include "world/we_object1.h"
#include "world/we_object3.h"
#include "world/we_object4.h"
#include "world/we_object6.h"

#define D_800C4D98_STATE_0 0
#define D_800C4D98_STATE_1 1
#define D_800C4D98_STATE_2 2
#define D_800C4D98_STATE_3 3
#define D_800C4D98_STATE_4 4

#define FUNC_800B99A4_RESULT_UNK 0x2C8

// Squared distance under 200 units.
#define FUNC_800B99A4_DIST_SQ_MAX (200 * 200 - 1)

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object8", func_800B8C70);

s32 func_800B97A0(s32 which, s16 angle, SVECTOR v[3]) {
    SVECTOR rot;
    SVECTOR *r;
    s16 delta[3];
    SVECTOR range;
    s32 rank[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        r = &rot;
        r->vx = ratan2(-v[i].vy, SquareRoot0(v[i].vz * v[i].vz + v[i].vx * v[i].vx));
        r->vy = ratan2(v[i].vx, v[i].vz);
        r->vz = 0;
        delta[i] = (getAngleDelta(angle, rot.vy) > 0) ? getAngleDelta(angle, rot.vy)
            : -getAngleDelta(angle, rot.vy);
    }
    range.vx = (delta[0] < delta[1]) ? ((delta[0] < delta[2]) ? delta[0] : delta[2])
        : ((delta[1] < delta[2]) ? delta[1] : delta[2]);
    range.vz = (delta[0] > delta[1]) ? ((delta[0] > delta[2]) ? delta[0] : delta[2])
        : ((delta[1] > delta[2]) ? delta[1] : delta[2]);
    for (i = 0; i < 3; i++) {
        if (range.vx == delta[i]) {
            rank[0] = i;
        } else if (range.vz == delta[i]) {
            rank[2] = i;
        } else {
            rank[1] = i;
        }
    }
    return rank[which];
}

s32 func_800B99A4(u16 *arg0) {
    GlyphQuery query;
    SVECTOR delta;
    VECTOR sq;
    AngleSlot out;
    SlotEntry *slot;
    WorldBlockPolygon *desc;
    u32 dist;

    if (D_800C5C34 < 0) {
        return 0;
    }
    slot = &D_800DBFB8[D_800C5C34];
    // The unsigned compare is needed for the match.
    if (((u32) D_800C4D38 < 10 || D_800C4D38 == VEHICLE_UNK80) && slot->unk13 == 1) {
        if (D_800C4D98 != D_800C4D98_STATE_0 && D_800C4D98 != D_800C4D98_STATE_4) {
            delta.vx = D_800C9770[0].vx - slot->unk1C.vx;
            delta.vy = D_800C9770[0].vy - slot->unk1C.vy;
            delta.vz = D_800C9770[0].vz - slot->unk1C.vz;
            gte_ldsv(&delta);
            gte_SQR(0);
            gte_stlvnl(&sq);
            dist = sq.vx + sq.vz;
            if (dist <= FUNC_800B99A4_DIST_SQ_MAX) {
                *arg0 = FUNC_800B99A4_RESULT_UNK;
                return 1;
            }
        }
    }
    if (D_800C4D98 == D_800C4D98_STATE_0) {
        D_800C4D70 = NULL;
        D_800DBF48.vx = D_800C5C08.vx + func_8009CC3C() * 0x10;
        D_800DBF48.vy = D_800C5C08.vy;
        D_800DBF48.vz = D_800C5C08.vz - func_8009CC3C() * 0x10;
        query.pos = D_800DBF48;
        query.buf.angle = worldPosToCell(&query.pos, &query.buf.proj);
        gte_ldtr(0, 0, 0);
        desc = glyphAt(&query, &out);
        if (desc != NULL && D_800C4D64 != desc) {
            if (desc->groundType == POLYGON_GROUND_TYPE_UNK_08) {
                slot->position = D_800DBF48;
                slot->vec.vx = 0;
                slot->vec.vy = 0;
                slot->vec.vz = 0;
                D_800C5D68 = 0;
                D_800C4D70 = desc;
                slot->position.vy = out.word;
                D_800C4D98++;
            }
        }
    }
    if (D_800C4D98 == D_800C4D98_STATE_1) {
        D_800C5D68++;
        if (D_800C5D68 >= 30) {
            D_800C4D98 = D_800C4D98_STATE_2;
            D_800C5D68 = 0;
        }
        func_800AB2D4(&slot->position);
    }
    if (D_800C4D98 == D_800C4D98_STATE_2) {
        D_800C5D68++;
        if (D_800C5D68 >= 30) {
            D_800C4D98 = D_800C4D98_STATE_3;
            D_800C5D68 = 0;
        }
    }
    if (D_800C4D98 == D_800C4D98_STATE_3) {
        D_800C5D68++;
        if (D_800C5D68 >= 30) {
            D_800C4D98 = D_800C4D98_STATE_4;
            D_800C5D68 = 0;
        }
        func_800AB2D4(&slot->position);
    }
    if (D_800C4D98 == D_800C4D98_STATE_4) {
        D_800C4D70 = NULL;
        D_800C5D68++;
        if (D_800C5D68 >= 60) {
            D_800C4D98 = D_800C4D98_STATE_0;
            D_800C5D68 = 0;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object8", func_800B9D38);
