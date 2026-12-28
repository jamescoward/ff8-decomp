#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "effect/effect_147.h"

#define D_801B38E4_COUNT 1
#define D_801B3904_COUNT 100

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801B38E4_Node; /* 0x10 */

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
} D_801B3904_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
} D_801CD034_Entry; /* 0x14 */

#define D_801CC734_COUNT 8
#define D_801CD034_GROUP_COUNT 8
#define D_801CD034_COUNT 16

extern EffectAnimSet *D_801B38D4;
extern s32 D_801B38D8;
extern s32 D_801B38DC;
extern D_801B38E4_Node D_801B38E4[D_801B38E4_COUNT];
extern func_800B2A84_List D_801B38F4;
extern D_801B3904_Node D_801B3904[D_801B3904_COUNT];
extern func_800B2A84_List D_801B4714;

#define D_801B4724_HALF 0xC000

extern u8 D_801B4724[];
extern void *D_801CC724;
extern SVECTOR D_801CC734[][12][D_801CC734_COUNT];
extern D_801CD034_Entry D_801CD034[][D_801CD034_GROUP_COUNT][D_801CD034_COUNT];
extern BattleSpriteAnim D_801B21E4;
extern BattleSpriteAnim D_801B2308;
extern BattleSpriteAnim D_801B23E4;
extern s32 D_801B2E78[];
extern u8 D_801B37E0[];
extern VECTOR D_801B38C4;
extern u8 D_801A1354[];
extern u8 D_801A1BC4[];

static s32 func_801A0C90(D_801B3904_Node *arg0);
static s32 func_801A12E8(D_801B38E4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801B38E4_Node *root;
    D_801B3904_Node *task;

    D_801B38D4 = arg0;
    D_801B38D8 = arg0->anims->parts->half[0].unk0;
    D_801B38DC = arg0->slot;
    func_800B2A00(&D_801B38F4, D_801B38E4, sizeof(D_801B38E4_Node), D_801B38E4_COUNT);
    root = func_800B2A84(&D_801B38F4, func_801A12E8);
    root->unkC = 0;
    func_800B2A00(&D_801B4714, D_801B3904, sizeof(D_801B3904_Node), D_801B3904_COUNT);
    task = func_800B2A84(&D_801B4714, func_801A0C90);
    task->unkC = 0;
    task->unkE = 0;
    task->unk20 = D_801B38D4->anims->parts->half[0].unk0;
    if (!(D_801B38D4->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A1354);
        func_800BB084(D_801A1BC4);
    }
    return &D_801B38F4;
}

static s32 func_801A0118(D_801B3904_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 time;

    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrix(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vz = arg0->unk1C;
    scale.vy = arg0->unk20;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801B2E78;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->depth = (arg0->unkE != 0) * (ONE / 2);
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    time = arg0->unkC;
    if (time < 4) {
        prim->depth = ONE - ((arg0->unkE != 0) ? time * (ONE / 32) : time * (ONE / 16));
    } else if (time >= 14) {
        time -= 14;
        prim->depth += (arg0->unkE != 0) ? time * (ONE / 32) : time * (ONE / 16);
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801CC724 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CC724);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1C += arg0->unk1E;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 += arg0->unk22 / 12;
    arg0->unkC++;
    return (arg0->unkC > 29) * 2;
}

static s32 func_801A032C(D_801B3904_Node *arg0) {
    MATRIX mtx;
    VECTOR scale;
    VECTOR dir;
    VECTOR axis;
    BattleSpritePrim *prim;
    s32 group;
    s32 set;
    s32 size;
    s32 dist;
    s32 i;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B2308;
    prim->frame = arg0->unkC;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    D_801CC724 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CC724);
    func_800B36B8(sizeof(BattleSpritePrim));
    // The original still writes to the primitive after giving its memory back.
    set = arg0->unk18;
    group = arg0->unk1A;
    scale.vz = ONE;
    prim->anim = &D_801B23E4;
    for (i = 0; i < D_801CC734_COUNT; i++) {
        dir.vx = D_801CC734[set][group][i].vx;
        dir.vy = D_801CC734[set][group][i].vy;
        dir.vz = D_801CC734[set][group][i].vz;
        func_800C6F88(func_800C6EAC(&D_801B38C4, &dir, &axis), &mtx, &axis);
        size = D_801CC734[set][group][i].pad;
        dist = (size * 512 >> 12) + (size * 512 >> 15) * arg0->unkC;
        mtx.t[0] = arg0->unk10.vx + (dist * dir.vx >> 12);
        mtx.t[1] = arg0->unk10.vy + (dist * dir.vy >> 12);
        mtx.t[2] = arg0->unk10.vz + (dist * dir.vz >> 12);
        scale.vx = size;
        scale.vy = size >> 1;
        ScaleMatrix(&mtx, &scale);
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        D_801CC724 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CC724);
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (arg0->unkC > 7) * 2;
    }
    return 0;
}

static s32 func_801A05E0(D_801B3904_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleSpritePrim *prim;
    D_801CD034_Entry *entries;
    D_801CD034_Entry *entry;
    s32 i;
    s32 j;

    if (arg0->unkE > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unkE--;
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B21E4;
    if (arg0->unkC < 14) {
        if (arg0->unkC >= 8) {
            prim->frame = arg0->unkC - 8;
        } else {
            prim->frame = 0;
        }
        prim->flags = 0;
        D_801CC724 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CC724);
        angle.vx = 0x400;
        angle.vy = 0;
        angle.vz = 0;
        RotMatrix(&angle, &mtx);
        mtx.t[0] = arg0->unk10.vx;
        mtx.t[1] = 0;
        mtx.t[2] = arg0->unk10.vz;
        scale.vx = scale.vy = scale.vz = arg0->unk20 * 2;
        ScaleMatrix(&mtx, &scale);
        CompMatrix(&D_800F02C8, &mtx, &mtx);
        SetRotMatrix(&mtx);
        SetTransMatrix(&mtx);
        prim->frame = 1;
        prim->colour.r = prim->colour.g = prim->colour.b = 112 - arg0->unkC * 6;
        prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
        D_801CC724 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CC724);
    }
    // The original still uses the primitive below after giving its memory back.
    func_800B36B8(sizeof(BattleSpritePrim));
    entries = D_801CD034[arg0->unk10.pad][arg0->unk1E];
    prim->flags = 0;
    prim->frame = 8;
    for (i = 0; i < D_801CD034_COUNT; i++) {
        entry = &entries[i];
        if (entry->unk0 >= 0) {
            if (entry->unk0 < 10) {
                prim->frame = entry->unk0;
            }
            func_800C96E4(&entry->unk4, entry->unk2, -(entry->unk2 >> 3));
            D_801CC724 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CC724);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                entry->unk0++;
                if (entry->unk0 < 26) {
                    if (arg0->unkC < 14) {
                        entry->unk2 -= 16;
                        entry->unk4.vy += entry->unk4.pad;
                    } else {
                        entry->unk2 -= entry->unk2 >> 4;
                        entry->unk4.vx += entry->unkC;
                        entry->unk4.vy += entry->unkE;
                        entry->unk4.vz += entry->unk10;
                        entry->unkC += entry->unkC >> 6;
                        entry->unkE += entry->unkE >> 6;
                        entry->unk10 += entry->unk10 >> 6;
                    }
                } else {
                    entry->unk0 = -1;
                }
            }
        }
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 2 && arg0->unkC < 12) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < D_801CD034_COUNT; j++) {
                if (entries[j].unk0 < 0) {
                    break;
                }
            }
            if (j >= D_801CD034_COUNT) {
                break;
            }
            // The match needs the offset first in the addition; the sum is made as a number.
            entry = (D_801CD034_Entry *)(j * sizeof(D_801CD034_Entry) + (u32)entries);
            entry->unk0 = 1;
            entry->unk2 = rand() % 1536 + 0xD00;
            entry->unk4 = arg0->unk10;
            entry->unk4.vx += rand() % 200 - 100;
            entry->unk4.vy += rand() % 100 - 50;
            entry->unk4.vz += rand() % 200 - 100;
            entry->unk4.pad = -(rand() % 30 + 10);
            entry->unkC = rand() % 40 - 20;
            entry->unkE = rand() % 40 - 20;
            entry->unk10 = rand() % 40 - 20;
            entry->unk12 = rand() % 12 + 12;
        }
    }
    arg0->unk10.vx += arg0->unk18;
    arg0->unk10.vy += arg0->unk1A;
    arg0->unk10.vz += arg0->unk1C;
    arg0->unk18 -= arg0->unk18 >> 2;
    arg0->unk1A += arg0->unk1A >> 3;
    arg0->unk1C -= arg0->unk1C >> 2;
    arg0->unkC++;
    return (arg0->unkC > 39) * 2;
}

static s32 func_801A0C90(D_801B3904_Node *arg0) {
    SVECTOR pos;
    D_801B3904_Node *node;
    D_801B3904_Node *next;
    s32 radius;
    s32 angle;
    s32 count;
    s32 i; // the match needs this to hold the size at the start as well
    s32 j;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &arg0->unk10);
        arg0->unk10.pad = D_800EF2D0[arg0->unk20].unk024;
        i = (D_800EF2D0[arg0->unk20].unk026 * 5600 + 5000) >> 12;
        if (i > 2200) {
            i = 2200;
        }
        arg0->unk18 = (i << 12) / 1000;
        func_800B3960(&D_800EF2D0[arg0->unk20], 0xF0, 0x1000, &pos);
        arg0->unk1A = (pos.vy - 900) / 24;
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801B4714, func_801A0118);
        node->unkC = 0;
        node->unkE = 0;
        node->unk10 = arg0->unk10;
        node->unk10.vy = arg0->unk10.pad;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 60 + 30;
        node->unk1C = 0x1800;
        node->unk1E = -(node->unk1C / 24);
        node->unk20 = 0;
        node->unk22 = node->unk1C / 60;
        node = func_800B2A84(&D_801B4714, func_801A0118);
        node->unkC = 0;
        node->unkE = 1;
        node->unk10 = arg0->unk10;
        node->unk10.vy = arg0->unk10.pad;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 60 + 30;
        node->unk1C = 0x1800;
        node->unk1E = -(node->unk1C / 28);
        node->unk20 = 0;
        node->unk22 = node->unk1C / 70;
    }
    if (arg0->unkC == 2) {
        radius = (D_800EF2D0[arg0->unk20].unk026 * 125 >> 7) + 200;
        if (radius > 1000) {
            radius = 1000;
        }
        angle = rand() % 4096;
        for (i = 0; i < D_801CD034_GROUP_COUNT; i++) {
            node = func_800B2A84(&D_801B4714, func_801A05E0);
            node->unkC = 0;
            node->unk10.vx = arg0->unk10.vx;
            node->unk10.vy = arg0->unk10.pad;
            node->unk10.vz = arg0->unk10.vz;
            angle += ONE / D_801CD034_GROUP_COUNT;
            node->unk18 = rcos(angle) * (radius / 2) >> 12;
            node->unk1A = -(rand() % 70 + 30);
            node->unk1C = rsin(angle) * (radius / 2) >> 12;
            node->unk20 = rand() % 1024 + 0x1000;
            node->unk10.pad = arg0->unkE;
            node->unk1E = i;
            for (j = 0; j < D_801CD034_COUNT; j++) {
                D_801CD034[arg0->unkE][i][j].unk0 = -1;
            }
        }
    }
    if (arg0->unkC == 28) {
        func_800BFE1C(D_801B38D4->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 28) {
        count = arg0->unkE + 1;
        if (count <= D_801B38D4->anims->unk011) {
            next = func_800B2A84(&D_801B4714, func_801A0C90);
            next->unkC = 0;
            next->unkE = count;
            next->unk20 = D_801B38D4->anims[count].parts->half[0].unk0;
        }
    }
    if (arg0->unkC == 1) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pos);
        func_800C4784(D_801B37E0, 0, &pos);
    }
    arg0->unkC++;
    return (arg0->unkC > 48) * 2;
}

static s32 func_801A12E8(D_801B38E4_Node *arg0) {
    s32 active;

    D_801CC724 = (arg0->unkC & 1) ? D_801B4724 + D_801B4724_HALF : D_801B4724;
    active = func_800B2B68(&D_801B4714);
    arg0->unkC++;
    return (active == 0) * 2;
}
