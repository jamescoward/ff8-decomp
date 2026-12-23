#include "common.h"
#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libetc.h"
#include "283B0.h"
#include "ability.h"
#include "character.h"
#include "game.h"
#include "gamestate.h"
#include "world/we_object2.h"
#include "world/we_object1.h"
#include "world/we_object3.h"
#include "world/we_object4.h"
#include "world/we_object5.h"
#include "world/we_object6.h"
#include "world/we_object8.h"
#include "world/we_object9.h"
#include "world/we_object10.h"

#define D_800C4D98_STATE_0 0
#define D_800C4D98_STATE_1 1
#define D_800C4D98_STATE_2 2
#define D_800C4D98_STATE_3 3
#define D_800C4D98_STATE_4 4

#define FUNC_800B99A4_RESULT_UNK 0x2C8

// Squared distance under 200 units.
#define FUNC_800B99A4_DIST_SQ_MAX (200 * 200 - 1)

#define FUNC_800B8C70_RECORD_COUNT 64
#define FUNC_800B8C70_STEP_COUNT 16
#define FUNC_800B8C70_D_800DBF18_MAX 8
#define FUNC_800B8C70_D_800C4D58_LIMIT 400

#define D_800DBF80_FLAG_40 0x40
#define D_800DBF80_FLAG_80 0x80

#define D_800DBF88_STATE_0 0
#define D_800DBF88_STATE_1 1
#define D_800DBF88_STATE_2 2
#define D_800DBF88_STATE_3 3
#define D_800DBF88_STATE_4 4
#define D_800DBF88_STATE_5 5

typedef struct {
    /** 0x00 */ VECTOR unk0;
    /** 0x10 */ WorldBlock *unk10;
    /** 0x14 */ WorldBlockPolygon *unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 unk1A;
} ST_D_800DB7F8; // size 0x1C

extern s32 D_800C5C00;
extern s32 D_800C5D64;
extern ST_D_800DB7F8 D_800DB0F8[FUNC_800B8C70_RECORD_COUNT];
extern ST_D_800DB7F8 D_800DB7F8[FUNC_800B8C70_RECORD_COUNT];
extern s16 D_800DBEF8;
extern s16 D_800DBEFA;
extern Vec3 D_800DBF08;
extern s16 D_800DBF18;
extern MATRIX D_800DBF28;
extern s32 D_800C5D6C;
extern u8 D_800DBF58[3];
extern s32 D_800DBF68[3];
extern s32 D_800DBF74;
extern s32 D_800DBF78;
extern s32 D_800DBF7C;
extern u8 D_800DBF80;
extern u8 D_800DBF81;
extern s32 D_800DBF88[3];
extern u8 D_800DBF94[3];
extern s32 D_800DBF98[3];

// Not static: in the normal build only the INCLUDE_ASM function calls it, and gcc would drop it.
s32 func_800B97A0(s32 which, s16 angle, SVECTOR v[3]);

#ifdef NON_MATCHING
static inline void func_800B8C70_1(SVECTOR *arg0, SVECTOR *arg1) {
    arg1->vx = ratan2(-arg0->vy, SquareRoot0(arg0->vz * arg0->vz + arg0->vx * arg0->vx));
    arg1->vy = ratan2(arg0->vx, arg0->vz);
    arg1->vz = 0;
}

s32 func_800B8C70(void) {
    SVECTOR step;
    SVECTOR rot;

    memset(&step, 0, sizeof(step));
    if (D_800C5BFC == D_800C5BFC_STATE_0) {
        return 0;
    }
    if (D_800C5BFC == D_800C5BFC_STATE_1) {
        D_800DBEF8 = D_800C9770[1].vy;
        D_800DB7F8[0].unk0.vx = D_800C9868.vx;
        D_800DB7F8[0].unk0.vy = D_800C9868.vz;
        D_800DB7F8[0].unk0.vz = -D_800C9868.vy;
        D_800DB7F8[0].unk18 = worldPosToCell(&D_800DB7F8[0].unk0, NULL);
        func_800BCF30(D_800DB7F8[0].unk18, &D_800DBF08);
        D_800DBEFA = -1;
        D_800C5BFC = D_800C5BFC_STATE_2;
        D_800C5C00 = 0;
        D_800DBF18 = 0;
        D_800DB7F8[0].unk10 = (WorldBlock *)D_800C97A0;
        D_800DB7F8[0].unk14 = D_800C4D64;
    } else if (D_800C5BFC == D_800C5BFC_STATE_2) {
        SVECTOR start;

        if (D_800C5C00 == 0) {
            start.vx = 0;
            start.vz = 0;
            D_800DBEF8 = D_800C9770[1].vy + D_800DBF18 * 512;
            start.vy = D_800DBEF8;
            RotMatrix(&start, &D_800DBF28);
            D_800C5D64 = 0;
        }
        if (D_800C4D58 < FUNC_800B8C70_D_800C4D58_LIMIT) {
            s32 n;

            for (n = 0; n < FUNC_800B8C70_STEP_COUNT; n++, D_800C5C00++) {
                SVECTOR center;
                SVECTOR *verts[3];
                SVECTOR mid[3];
                SVECTOR delta[3];
                SVECTOR unused; // never used, but the original leaves this gap in the stack frame
                GlyphQuery query;
                SVECTOR cellDelta;
                VECTOR offset;
                AngleSlot height;
                ST_D_800DB7F8 *rec;
                SVECTOR *blockVerts;
                WorldBlockPolygon *poly;
                s32 i;

                memset(&center, 0, sizeof(center));
                rec = &D_800DB7F8[D_800C5C00];
                blockVerts = (SVECTOR *)&rec->unk10->polygons[rec->unk10->polyCount];
                for (i = 0; i < 3; i++) {
                    verts[i] = &blockVerts[rec->unk14->vertices[i]];
                }
                for (i = 0; i < 3; i++) {
                    center.vx += verts[i]->vx;
                    center.vz += verts[i]->vz;
                }
                center.vx /= 3;
                center.vz /= 3;
                for (i = 0; i < 3; i++) {
                    (mid + i)->vx = (verts[i]->vx + verts[(i + 1) % 3]->vx) >> 1;
                    (mid + i)->vy = (verts[i]->vy + verts[(i + 1) % 3]->vy) >> 1;
                    (mid + i)->vz = (verts[i]->vz + verts[(i + 1) % 3]->vz) >> 1;
                    (delta + i)->vx = (mid + i)->vx - center.vx;
                    (delta + i)->vy = (mid + i)->vy - center.vy;
                    (delta + i)->vz = (mid + i)->vz - center.vz;
                }
                rec->unk1A = func_800B97A0(0, D_800DBEF8, delta);
                func_800AC9F4(&cellDelta, D_800DB7F8[0].unk18, rec->unk18);
                offset.vx = cellDelta.vx + (mid + rec->unk1A)->vx;
                offset.vy = cellDelta.vy + (mid + rec->unk1A)->vy;
                offset.vz = cellDelta.vz + (mid + rec->unk1A)->vz;
                rec->unk0.vx = offset.vx + D_800DBF08.x;
                rec->unk0.vy = offset.vy + D_800DBF08.y;
                rec->unk0.vz = offset.vz + D_800DBF08.z;
                gte_SetRotMatrix(&D_800DBF28);
                gte_SetTransVector(&rec->unk0);
                step.vz = 24;
                gte_ldv0(&step);
                gte_rt();
                gte_stlvnl(&query.pos);
                query.buf.angle = worldPosToCell(&query.pos, &query.buf.proj);
                poly = glyphAt(&query, &height);
                if (func_800A45D8(PSX_NULLABLE(poly)->groundType | (PSX_NULLABLE(poly)->textureFlags << 8)
                        | (PSX_NULLABLE(poly)->walkabilityFlags << 16), VEHICLE_CHOCOBO) != 0
                    && func_800A358C(VEHICLE_CHOCOBO, &query.pos, &rot, 0) < 0
                    && rec->unk14 != poly) {
                    rec[1].unk14 = poly;
                    rec[1].unk18 = query.buf.angle;
                    rec[1].unk10 = func_800A5EC4(query.buf.angle);
                    D_800C5D64 = 0;
                    if (D_800DBEFA < D_800C5C00) {
                        D_800DBEFA = D_800C5C00;
                        for (i = 0; i < D_800DBEFA; i++) {
                            D_800DB0F8[i] = D_800DB7F8[i];
                        }
                    }
                    if (D_800C5C00 >= FUNC_800B8C70_RECORD_COUNT - 1) {
                        D_800C5BFC = D_800C5BFC_STATE_3;
                        D_800C5C00 = 0;
                        D_800DCABA = D_800DCAB8;
                        break;
                    }
                } else {
                    if (D_800DBF18 >= FUNC_800B8C70_D_800DBF18_MAX) {
                        D_800C5BFC = D_800C5BFC_STATE_3;
                        D_800C5C00 = 0;
                        D_800C5D64 = 0;
                        D_800DCABA = D_800DCAB8;
                        break;
                    }
                    if (D_800C5D64 != 0) {
                        if (D_800DBEFA < D_800C5C00) {
                            D_800DBEFA = D_800C5C00;
                            for (i = 0; i < D_800DBEFA; i++) {
                                D_800DB0F8[i] = D_800DB7F8[i];
                            }
                            D_800C5C00 = 0;
                            D_800C5D64 = 0;
                            D_800DBF18++;
                        } else {
                            D_800C5C00 = 0;
                            D_800DBF18++;
                            D_800C5D64 = 0;
                            break;
                        }
                    } else {
                        if (D_800C5C00 <= 0) {
                            D_800C5C00 = 0;
                            D_800DBF18++;
                            D_800C5D64 = 0;
                            break;
                        }
                        D_800C5C00--;
                        D_800C5D64 = 1;
                        i = func_800B97A0(1, D_800DBEF8, delta);
                        func_800B8C70_1(&delta[i], &rot);
                        RotMatrix(&rot, &D_800DBF28);
                        D_800DBEF8 = rot.vy;
                    }
                }
            }
        } else {
            D_800C5BFC = D_800C5BFC_STATE_3;
            D_800C5D64 = 0;
            D_800C5C00 = 0;
            D_800DCABA = D_800DCAB8;
        }
    } else if (D_800C5BFC == D_800C5BFC_STATE_3) {
        if (D_800C4D58 >= FUNC_800B8C70_D_800C4D58_LIMIT) {
            D_800C5BFC = D_800C5BFC_STATE_4;
        }
    } else if (D_800C5BFC == D_800C5BFC_STATE_4) {
        MATRIX m;
        GlyphQuery query;
        SVECTOR delta;
        // glyphAt fills an AngleSlot, but the original's loads only come out right with a plain s32.
        s32 height;
        WorldBlockPolygon *poly;
        s32 groundType;

        if (D_800DBEFA - 1 <= D_800C5C00 || D_800DBFB8[D_800C5C1C].unk24 <= 0) {
            D_800C5BFC = D_800C5BFC_STATE_5;
            D_800C5C00 = 0;
            return 0;
        }
        delta.vx = D_800DB0F8[D_800C5C00].unk0.vx - D_800DBFB8[D_800C5C1C].position.vx;
        delta.vy = D_800DB0F8[D_800C5C00].unk0.vy - D_800DBFB8[D_800C5C1C].position.vy;
        delta.vz = D_800DB0F8[D_800C5C00].unk0.vz - D_800DBFB8[D_800C5C1C].position.vz;
        func_800B8C70_1(&delta, &rot);
        rot.vx = 0;
        RotMatrix(&rot, &m);
        gte_SetRotMatrix(&m);
        gte_SetTransVector(&D_800DBFB8[D_800C5C1C].position);
        step.vz = 48;
        gte_ldv0(&step);
        gte_rt();
        gte_stlvnl(&D_800DBFB8[D_800C5C1C].position);
        D_800DBFB8[D_800C5C1C].vec.vy = rot.vy;
        query.pos = D_800DBFB8[D_800C5C1C].position;
        query.buf.angle = worldPosToCell(&query.pos, &query.buf.proj);
        gte_ldtr(0, 0, 0);
        poly = glyphAt(&query, (AngleSlot *)&height);
        if (delta.vx + delta.vz < 200) {
            D_800C5C00++;
        }
        D_800C4D68 = poly;
        D_800DBFB8[D_800C5C1C].position.vy = height;
        groundType = PSX_NULLABLE(poly)->groundType;
        if (groundType < 6) {
            D_800DBFB8[D_800C5C1C].position.vy = height + 320;
        }
        if (D_800DCABA == D_800DCAB9) {
            D_800DCABA = -1;
        }
    } else if (D_800C5BFC == D_800C5BFC_STATE_5) {
        if (D_800C4D38 != VEHICLE_CHOCOBO) {
            D_800C5BFC = D_800C5BFC_STATE_0;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object8", func_800B8C70);
#endif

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

#ifdef NON_MATCHING
static inline s32 func_800B9D38_1(void) {
    s32 current;

    current = D_800D2278[D_800C4D04];
    return current & (current ^ D_800D2278[(D_800C4D04 + 1) % WORLD_PAD_BANKS]) & PADRdown;
}

static inline void func_800B9D38_2(s32 arg0) {
    func_8009D8A8(arg0);
    D_800C4D9C = D_800C4D9C_STATE_0;
    D_800D23D8.header[0] = 0;
}

static inline void func_800B9D38_3(s32 arg0) {
    CharacterData *character;
    s32 i;

    D_800DBF94[arg0] = g_gameState.battleParty[arg0];
    if (D_800DBF94[arg0] == PARTY_SLOT_EMPTY) {
        D_800DBF88[arg0] = D_800DBF88_STATE_5;
        return;
    }
    for (i = 0; i < CHARACTER_COUNT; i++) {
        if (g_gameState.chars[i].characterId == D_800DBF94[arg0]) {
            D_800DBF58[arg0] = i;
            break;
        }
    }
    character = &g_gameState.chars[D_800DBF58[arg0]];
    D_800DBF88[arg0] = D_800DBF88_STATE_0;
    for (i = 0; i < 3; i++) {
        if (character->commands[i] == ABILITY_DRAW) {
            D_800DBF88[arg0] = D_800DBF88_STATE_1;
            break;
        }
    }
    if (D_800DBF88[arg0] == D_800DBF88_STATE_0) {
        return;
    }
    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        if (character->magic[i].magicId == D_800DBF80) {
            D_800DBF68[arg0] = i;
            D_800DBF98[arg0] = 100 - character->magic[i].quantity;
            D_800DBF88[arg0] = D_800DBF98[arg0] <= 0 ? D_800DBF88_STATE_2 : D_800DBF88_STATE_3;
            return;
        }
    }
    for (i = 0; i < MAGIC_SLOT_COUNT; i++) {
        if (character->magic[i].quantity == 0) {
            D_800DBF68[arg0] = i;
            D_800DBF98[arg0] = 100;
            D_800DBF88[arg0] = D_800DBF88_STATE_4;
            return;
        }
    }
    D_800DBF88[arg0] = D_800DBF88_STATE_2;
}

void func_800B9D38(void) {
    CharacterData *character;
    s32 state;
    s32 count;
    s32 i;

    if (D_800C4D9C == D_800C4D9C_STATE_0 && func_800B9D38_1() && (D_800C4D38 < 10 || D_800C4D38 == VEHICLE_UNK80)
        && D_800C4D7C == -1 && D_800C4DBC == 0 && D_800D23D8.header[0] == 0) {
        // The polygon records start one word into the section.
        D_800DBF74 = func_800BCF84(D_800D212C, D_800C4D64 - (WorldBlockPolygon *)(D_800C97A0 + 1));
        if (D_800DBF74 < 0) {
            return;
        }
        D_800DBF74 += 128;
        D_800D23D8.header[0] = D_800D23D8_STATE_10;
        D_800C4DBC = 1;
        state = getPackedField2Bit(D_800DBF74);
        if (state == 2 || state == 3) {
            D_800C4D9C = D_800C4D9C_STATE_3;
            return;
        }
        if (state == 0 || state == 1) {
            D_800C4D9C = D_800C4D9C_STATE_2;
            func_80099EDC(10);
            D_800DBF80 = lookupFieldTable(D_800DBF74);
            D_800DBF81 = (D_800DBF80 & D_800DBF80_FLAG_80) ? 6 : 2;
            D_800DBF81 = D_800DBF81 * (func_8009CC3C() + 128) / 512 + 1;
            D_800DBF78 = (D_800DBF80 & D_800DBF80_FLAG_40) ? 2 : 3;
            D_800DBF80 &= ~(D_800DBF80_FLAG_80 | D_800DBF80_FLAG_40);
            func_800BC8B8(D_800DCC78, D_800DBF80);
            func_800BCC70(D_800DCB78, 3, D_800DCC78, NULL, NULL, NULL);
            func_8009B358(3, -2, D_800DCB78);
        }
        for (i = 0; i < 3; i++) {
            func_800B9D38_3(i);
        }
        for (i = 0; i < 3; i++) {
            if (D_800DBF88[i] != D_800DBF88_STATE_0 && D_800DBF88[i] != D_800DBF88_STATE_5) {
                return;
            }
        }
        D_800C4D9C = D_800C4D9C_STATE_1;
        return;
    }

    switch (D_800C4D9C) {
    case D_800C4D9C_STATE_1:
    case D_800C4D9C_STATE_3:
        func_8009B358(3, D_800C4D9C == D_800C4D9C_STATE_1 ? 18 : 19, NULL);
        if (func_800B9D38_1() && func_8009D9C8(3)) {
            func_800B9D38_2(3);
        }
        break;
    case D_800C4D9C_STATE_2:
        if (!func_800B9D38_1() || !func_8009D9C8(3)) {
            break;
        }
        D_800C5D6C = 0;
        func_8009D8A8(3);
        D_800C4D9C = D_800C4D9C_STATE_4;
        func_800BCC70(D_800DCD78, 1, NULL, NULL, NULL, NULL);
        for (i = 0; i < 3; i++) {
            if (D_800DBF94[i] == PARTY_SLOT_EMPTY) {
                continue;
            }
            if (D_800DBF88[i] == D_800DBF88_STATE_0 || D_800DBF88[i] == D_800DBF88_STATE_2) {
                func_800BC6E8(D_800DCC78, 42);
            } else {
                func_800BC6E8(D_800DCC78, 41);
            }
            func_800BC7D0(D_800DCCF8, D_800DBF94[i]);
            if (hasJunctionedAbility(func_800BD7E4(i), D_800DBF80)) {
                func_800BC6E8(D_800DCDF8, 47);
            } else {
                func_800BC6E8(D_800DCDF8, 48);
            }
            func_800BCA74(D_800DCD78, 2, D_800DCC78, D_800DCCF8, D_800DCDF8, NULL);
            D_800C5D6C++;
        }
        func_8009B550(4, -2, D_800DCD78, 1, D_800C5D6C + 1, 2, 1);
        break;
    case D_800C4D9C_STATE_4:
        D_800DBF7C = func_8009D864(4);
        if (D_800DBF7C < 0) {
            break;
        }
        if (D_800DBF7C == 0) {
            func_800B9D38_2(4);
            break;
        }
        i = D_800DBF7C - 1;
        if (D_800DBF88[i] == D_800DBF88_STATE_2) {
            D_800C4D9C = D_800C4D9C_STATE_5;
            func_8009B358(D_800DBF7C + 4, 22, NULL);
        } else if (D_800DBF88[i] == D_800DBF88_STATE_0) {
            D_800C4D9C = D_800C4D9C_STATE_6;
            func_8009B358(D_800DBF7C + 4, 23, NULL);
        } else if (D_800DBF88[i] == D_800DBF88_STATE_3 || D_800DBF88[i] == D_800DBF88_STATE_4) {
            func_8009D8A8(4);
            count = D_800DBF81;
            if (count == 0) {
                count = 1;
            } else if (count > D_800DBF98[i]) {
                count = D_800DBF98[i];
            }
            D_800DBF81 = count;
            func_800BC7D0(D_800DCC78, D_800DBF94[i]);
            func_800BC8B8(D_800DCCF8, D_800DBF80);
            func_800BCA54(D_800DCD78, D_800DBF81);
            func_800BCC70(D_800DCB78, 4, D_800DCC78, D_800DCCF8, D_800DCD78, NULL);
            character = &g_gameState.chars[D_800DBF58[i]];
            if (D_800DBF88[i] == D_800DBF88_STATE_3) {
                character->magic[D_800DBF68[i]].quantity += D_800DBF81;
            } else if (D_800DBF88[i] == D_800DBF88_STATE_4) {
                character->magic[D_800DBF68[i]].magicId = D_800DBF80;
                character->magic[D_800DBF68[i]].quantity = D_800DBF81;
            }
            func_800383B8(D_800DBF74, D_800DBF78);
            D_800C4D9C = D_800C4D9C_STATE_7;
            func_800BE63C(1);
            func_80099EDC(11);
        }
        break;
    case D_800C4D9C_STATE_5:
    case D_800C4D9C_STATE_6:
        if (func_800B9D38_1() && func_8009D9C8(D_800DBF7C + 4)) {
            func_8009D8A8(D_800DBF7C + 4);
            D_800C4D9C = D_800C4D9C_STATE_4;
            func_8009B550(4, -2, D_800DCD78, 1, D_800C5D6C + 1, 2, 1);
        }
        break;
    case D_800C4D9C_STATE_7:
        if (func_800BE63C(0)) {
            func_8009B358(3, -2, D_800DCB78);
            D_800C4D9C = D_800C4D9C_STATE_8;
        }
        break;
    case D_800C4D9C_STATE_8:
        if (func_800B9D38_1() && func_8009D9C8(3)) {
            func_800B9D38_2(3);
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object8", func_800B9D38);
#endif
