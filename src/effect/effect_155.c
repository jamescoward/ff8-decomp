/**
 * @file effect_155.c
 * @brief Sand Storm
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "effect/effect_155.h"
#include "psxsdk/libc.h"

#define D_801D1B6C_COUNT 100

#define D_801D120C_COUNT 100

#define D_801BEABC_COUNT 100

#define D_801BEA9C_COUNT 1

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801D120C_Entry;

#define D_801D120C_UNK0_FLAG_1 0x1

typedef struct {
    /** 0x00 */ SVECTOR *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ s32 unk8;
} D_801D027C_Entry;

#define D_801D027C_RINGS 19
#define D_801D027C_RING_POINTS 16
#define D_801D027C_COUNT (D_801D027C_RINGS * D_801D027C_RING_POINTS)

extern D_801D027C_Entry D_801D027C[D_801D027C_COUNT];

extern SVECTOR D_801BC1E8[D_801D027C_COUNT];

extern SVECTOR D_801CF8FC[D_801D027C_COUNT];

extern SVECTOR D_801CF8E4;

extern SVECTOR D_801CF8EC;

extern SVECTOR D_801CF8F4;

extern SVECTOR D_801D10BC;

extern SVECTOR D_801D10C4;

extern SVECTOR D_801D10CC[6];

extern BattleSpriteAnim D_801BBF24;

extern BattleSpriteAnim D_801BC0D0;

extern u8 D_801BE988[];

extern D_801D120C_Entry D_801D1B6C[D_801D1B6C_COUNT];

extern D_801D120C_Entry D_801D120C[D_801D120C_COUNT];

extern func_800B2A84_List D_801BF8CC;

#define D_801BF8DC_HALF 0x8000

extern u8 D_801BF8DC[];

extern void *D_801CF8DC;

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
} D_801BEABC_Node;

extern D_801BEABC_Node D_801BEABC[D_801BEABC_COUNT];

extern func_800B2A84_List D_801BEAAC;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801BEA9C_Node;

extern D_801BEA9C_Node D_801BEA9C[D_801BEA9C_COUNT];

extern s32 D_801BEA94;

extern s32 D_801BEA90;

extern EffectAnimSet *D_801BEA8C;

extern u8 D_801A1904[];

extern u8 D_801A1834[];

s32 func_801A03C0(D_801BEABC_Node *arg0);

static s32 func_801A17C8(D_801BEA9C_Node *arg0);

static s32 func_801A1240(D_801BEABC_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801BEA9C_Node *root;
    D_801BEABC_Node *task;
    s32 i;

    D_801BEA8C = arg0;
    D_801BEA90 = arg0->anims->parts->half[0].unk0;
    D_801BEA94 = arg0->slot;
    func_800B2A00(&D_801BEAAC, D_801BEA9C, sizeof(D_801BEA9C_Node), D_801BEA9C_COUNT);
    root = func_800B2A84(&D_801BEAAC, func_801A17C8);
    root->unkC = 0;
    func_800B2A00(&D_801BF8CC, D_801BEABC, sizeof(D_801BEABC_Node), D_801BEABC_COUNT);
    task = func_800B2A84(&D_801BF8CC, func_801A1240);
    task->unkC = 0;
    for (i = 0; i < D_801D120C_COUNT; i++) {
        D_801D120C[i].unk0 = 0;
    }
    for (i = 0; i < D_801D1B6C_COUNT; i++) {
        D_801D1B6C[i].unk0 = 0;
    }
    func_800C3BE0(D_801A1834);
    func_800BB084(D_801A1904);
    return &D_801BEAAC;
}

static void func_801A0114(void) {
    SVECTOR *from = D_801BC1E8;
    SVECTOR *to = D_801CF8FC;
    D_801D027C_Entry *entry = D_801D027C;
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < D_801D027C_RINGS; i++) {
        for (j = 0; j < D_801D027C_RING_POINTS; j++) {
            entry->unk0 = from;
            entry->unk4 = to;
            entry->unk8 = from->vy;
            from++;
            to++;
            entry++;
        }
    }
    count = D_801D027C_COUNT;
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            D_801D027C_Entry *a = &D_801D027C[i];
            D_801D027C_Entry *b = &D_801D027C[j];

            if (a->unk8 < b->unk8) {
                // The three members are exchanged with exclusive ors, the two pointers as numbers.
                *(s32 *)&a->unk0 ^= *(s32 *)&b->unk0;
                *(s32 *)&b->unk0 ^= *(s32 *)&a->unk0;
                *(s32 *)&a->unk0 ^= *(s32 *)&b->unk0;
                *(s32 *)&a->unk4 ^= *(s32 *)&b->unk4;
                *(s32 *)&b->unk4 ^= *(s32 *)&a->unk4;
                *(s32 *)&a->unk4 ^= *(s32 *)&b->unk4;
                a->unk8 ^= b->unk8;
                b->unk8 ^= a->unk8;
                a->unk8 ^= b->unk8;
            }
        }
    }
}

static s32 func_801A0280(D_801BEABC_Node *arg0) {
    SVECTOR offset;
    D_801D027C_Entry *entry = D_801D027C;
    s32 angle = arg0->unk18;
    s32 radius = arg0->unk1C;
    s32 i;
    s32 j;

    for (i = 0; i < D_801D027C_RINGS; i++) {
        offset.vx = radius * rcos(angle) >> 12;
        offset.vz = radius * rsin(angle) >> 12;
        for (j = 0; j < D_801D027C_RING_POINTS; j++) {
            entry->unk4->vx = entry->unk0->vx + offset.vx;
            entry->unk4->vy = entry->unk0->vy;
            entry->unk4->vz = entry->unk0->vz + offset.vz;
            entry++;
        }
        angle += 300;
        radius += 15;
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unkC++;
    return (arg0->unkC > 59) * 2;
}

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A03C0);

static s32 func_801A0A28(D_801BEABC_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 active;
    s32 value;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801BBF24;
    prim->flags = 0;
    for (i = 0; i < D_801D120C_COUNT; i++) {
        if (D_801D120C[i].unk0 & D_801D120C_UNK0_FLAG_1) {
            prim->frame = D_801D120C[i].unk4;
            func_800C96E4(&D_801D120C[i].unk8, D_801D120C[i].unk6, -(D_801D120C[i].unk6 >> 4));
            D_801CF8DC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF8DC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D120C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D120C[i].unk0 = 0;
                } else {
                    active++;
                    D_801D120C[i].unk8.vx += D_801D120C[i].unk10.vx;
                    D_801D120C[i].unk8.vz += D_801D120C[i].unk10.vz;
                    D_801D120C[i].unk10.vx -= D_801D120C[i].unk10.vx >> 3;
                    D_801D120C[i].unk10.vz -= D_801D120C[i].unk10.vz >> 3;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 53) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < D_801D120C_COUNT; j++) {
                if (D_801D120C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D120C_COUNT) {
                break;
            }
            D_801D120C[j].unk0 = D_801D120C_UNK0_FLAG_1;
            D_801D120C[j].unk4 = 0;
            D_801D120C[j].unk6 = rand() % 2560 + 0x700;
            value = rand() % 4096;
            dir.vx = rcos(value);
            dir.vz = rsin(value);
            value = rand() % 200 + 150;
            D_801D120C[j].unk8 = D_801CF8F4;
            D_801D120C[j].unk8.vx += value * dir.vx >> 12;
            D_801D120C[j].unk8.vz += value * dir.vz >> 12;
            value = rand() % 150 + 60;
            D_801D120C[j].unk10.vx = value * dir.vx >> 12;
            D_801D120C[j].unk10.vz = value * dir.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0DE8(D_801BEABC_Node *arg0) {
    SVECTOR pos;
    BattleSpritePrim *prim;
    s32 active;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801BC0D0;
    prim->flags = 0;
    for (i = 0; i < D_801D1B6C_COUNT; i++) {
        if (D_801D1B6C[i].unk0 & D_801D120C_UNK0_FLAG_1) {
            prim->frame = D_801D1B6C[i].unk4 >> 1;
            pos = D_801D1B6C[i].unk8;
            pos.vx += D_801D1B6C[i].unk10.vx * rcos(D_801D1B6C[i].unk10.vz) >> 12;
            pos.vz += D_801D1B6C[i].unk10.vx * rsin(D_801D1B6C[i].unk10.vz) >> 12;
            func_800C96E4(&pos, D_801D1B6C[i].unk6, -(D_801D1B6C[i].unk6 >> 4));
            D_801CF8DC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF8DC);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D1B6C[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801D1B6C[i].unk0 = 0;
                } else {
                    active++;
                    D_801D1B6C[i].unk8.vy += D_801D1B6C[i].unk8.pad;
                    D_801D1B6C[i].unk8.pad += D_801D1B6C[i].unk8.pad >> 4;
                    D_801D1B6C[i].unk10.vx += D_801D1B6C[i].unk10.vy;
                    D_801D1B6C[i].unk10.vy -= D_801D1B6C[i].unk10.vy >> 3;
                    D_801D1B6C[i].unk10.vz += D_801D1B6C[i].unk10.pad;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 41) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < D_801D1B6C_COUNT; j++) {
                if (D_801D1B6C[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801D1B6C_COUNT) {
                break;
            }
            D_801D1B6C[j].unk0 = D_801D120C_UNK0_FLAG_1;
            D_801D1B6C[j].unk4 = 0;
            D_801D1B6C[j].unk6 = rand() % 1536 + 0x400;
            D_801D1B6C[j].unk8 = D_801CF8F4;
            D_801D1B6C[j].unk8.vy = -(rand() % 400 + 50);
            D_801D1B6C[j].unk8.pad = -(rand() % 120 + 50);
            D_801D1B6C[j].unk10.vx = D_801D1B6C[j].unk10.vy = rand() % 240 + 120;
            D_801D1B6C[j].unk10.vz = rand() % 4096;
            D_801D1B6C[j].unk10.pad = -(rand() % 110 + 20);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1240(D_801BEABC_Node *arg0) {
    D_801BEABC_Node *node;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[D_801BEA94], &D_801CF8E4);
        D_801CF8E4.vy ^= D_801CF8E4.pad;
        D_801CF8E4.pad ^= D_801CF8E4.vy;
        D_801CF8E4.vy ^= D_801CF8E4.pad;
        func_800B37E0(D_801BEA8C->unk002, &D_801CF8EC);
        func_801A0114();
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801BF8CC, func_801A0280);
        node->unkC = 0;
        node->unk18 = rand() % 4096;
        node->unk1A = -(rand() % 70 + 70);
        node->unk1C = 0;
        node = func_800B2A84(&D_801BF8CC, func_801A03C0);
        node->unkC = 0;
        node->unk10.vy = node->unk10.pad = 0x400;
        node->unk18 = rand() % 4096;
        node->unk1A = (rand() % 70 + 70) * 2;
        node->unk1C = rand() % 100 - 50;
        node->unk1E = rand() % 40 + 20;
        if (node->unk1C < 0) {
            node->unk1E = -node->unk1E;
        }
        node->unk20 = 0;
        node->unk22 = rand() % 150 + 190;
        D_801D10BC = D_801D10C4 = D_801CF8EC;
        D_801D10BC.vx -= rand() % 2600 + 4000;
        D_801D10BC.vz += rand() % 1300 - 650;
        D_801D10C4.vx += rand() % 2600 + 4000;
        D_801D10C4.vz += rand() % 1300 - 650;
        D_801D10CC[3].vx = D_801CF8EC.vx + (rand() % 2600 - 1300);
        D_801D10CC[3].vy = 0;
        D_801D10CC[3].vz = D_801CF8EC.vz + (rand() % 1300 + 600);
    }
    if (arg0->unkC == 3) {
        node = func_800B2A84(&D_801BF8CC, func_801A0A28);
        node->unkC = 0;
    }
    if (arg0->unkC == 4) {
        node = func_800B2A84(&D_801BF8CC, func_801A0DE8);
        node->unkC = 0;
    }
    if (arg0->unkC == 50) {
        func_800C00D8(D_801BEA8C->anims->parts, D_801BEA8C->anims->unk010);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801BE988, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 60) * 2;
}

static s32 func_801A17C8(D_801BEA9C_Node *arg0) {
    s32 active;

    D_801CF8DC = (arg0->unkC & 1) ? D_801BF8DC + D_801BF8DC_HALF : D_801BF8DC;
    active = func_800B2B68(&D_801BF8CC);
    arg0->unkC++;
    return (active == 0) * 2;
}
