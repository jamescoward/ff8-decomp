#include "common.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "effect/effect_158.h"

#define D_801CAF84_COUNT 1

#define D_801CAFA4_COUNT 100

#define D_801CBDC4_HALF 0x8000

#define D_801DBDD4_COUNT 16

#define D_801DBDD4_POINT_COUNT 48

#define D_801DD954_COUNT 100

#define D_801DE2B4_COUNT 80

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
} D_801CAF84_Node;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[4];
} D_801CAFA4_Node;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18[4];
    /** 0x38 */ SVECTOR unk38[D_801DBDD4_POINT_COUNT];
} D_801DBDD4_Entry;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801DD954_Entry;

extern u8 D_801A1948[];

extern u8 D_801A19FC[];

extern BattleSpriteAnim D_801CA21C;

extern BattleSpriteAnim D_801CA440;

extern BattleSpriteAnim D_801CA5EC;

extern s32 D_801CA6C8[];

extern s32 D_801CAAB8[];

extern u8 D_801CAD28[];

extern SVECTOR D_801CAF1C[];

extern EffectAnimSet *D_801CAF74;

extern s32 D_801CAF78;

extern s32 D_801CAF7C;

extern D_801CAF84_Node D_801CAF84[D_801CAF84_COUNT];

extern func_800B2A84_List D_801CAF94;

extern D_801CAFA4_Node D_801CAFA4[D_801CAFA4_COUNT];

extern func_800B2A84_List D_801CBDB4;

extern u8 D_801CBDC4[];

extern s32 D_801DBDC4;

extern D_801DBDD4_Entry D_801DBDD4[D_801DBDD4_COUNT];

extern D_801DD954_Entry D_801DD954[D_801DD954_COUNT];

extern D_801DD954_Entry D_801DE2B4[D_801DE2B4_COUNT];

static s32 func_801A16C0(D_801CAFA4_Node *arg0);

static s32 func_801A18DC(D_801CAF84_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CAF84_Node *root;
    D_801CAFA4_Node *task;
    s32 i;

    D_801CAF74 = arg0;
    D_801CAF78 = arg0->anims->parts->half[0].unk0;
    D_801CAF7C = arg0->slot;
    func_800B2A00(&D_801CAF94, D_801CAF84, sizeof(D_801CAF84_Node), D_801CAF84_COUNT);
    root = func_800B2A84(&D_801CAF94, func_801A18DC);
    root->unkC = 0;
    func_800B2A00(&D_801CBDB4, D_801CAFA4, sizeof(D_801CAFA4_Node), D_801CAFA4_COUNT);
    task = func_800B2A84(&D_801CBDB4, func_801A16C0);
    task->unkC = 0;
    task->unkE = 0;
    for (i = 0; i < D_801DD954_COUNT; i++) {
        D_801DD954[i].unk0 = 0;
    }
    for (i = 0; i < D_801DE2B4_COUNT; i++) {
        D_801DE2B4[i].unk0 = 0;
    }
    func_800C3BE0(D_801A1948);
    func_800BB084(D_801A19FC);
    return &D_801CAF94;
}

static void func_801A0118(SVECTOR *arg0, SVECTOR *arg1, u32 arg2) {
    LINE_G2 *prim;
    s32 otz;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    prim = (LINE_G2 *)D_801DBDC4; // D_801DBDC4 holds the address as a word
    gte_ldv3(arg0, arg1, arg1);
    gte_rtpt();
    *(u32 *)&prim->r0 = arg2;
    *(u32 *)&prim->r1 = arg2;
    setlen(prim, 4);
    setcode(prim, 0x52); // LINE_G2 (0x50) with the semi-transparency bit
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x1);
    gte_avsz3();
    gte_stotz(&otz);
    addPrim(&D_800FA5E8->ot[otz >> 2], prim);
    prim++;
    D_801DBDC4 = (s32)prim;
}

static s32 func_801A0238(D_801CAFA4_Node *arg0) {
    SVECTOR rot;
    MATRIX m;
    MATRIX turn;
    VECTOR scale;
    VECTOR from;
    VECTOR to;
    VECTOR axis;
    BattleEffectPrim *prim;
    s32 head;
    D_801DBDD4_Entry *entry;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrixYXZ(&rot, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    from.vx = 0;
    from.vy = 0;
    from.vz = -ONE;
    entry = &D_801DBDD4[arg0->unkE];
    to.vx = entry->unk38[0].vx - arg0->unk10.vx;
    to.vy = entry->unk38[0].vy - arg0->unk10.vy;
    to.vz = entry->unk38[0].vz - arg0->unk10.vz;
    VectorNormal(&to, &to);
    func_800C6F88(func_800C6EAC(&from, &to, &axis), &turn, &axis);
    turn.t[0] = entry->unk0.vx;
    turn.t[1] = entry->unk0.vy;
    turn.t[2] = entry->unk0.vz;
    CompMatrix(&turn, &m, &m);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CA6C8;
    *(s32 *)&prim->unk08 = 0; // cleared as one word
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) * 682;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DBDC4;
    D_801DBDC4 = func_800CBC68(prim, D_800FA5E8->ot, -2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk1C -= arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 8;
    arg0->unkC++;
    return (arg0->unkC > 13) * 2;
}

static s32 func_801A0494(D_801CAFA4_Node *arg0) {
    BattleSpritePrim *prim;
    D_801DBDD4_Entry *entry;
    s32 active;
    s32 flag;
    s32 point;
    s32 size;
    s32 i;
    s32 j;
    s32 k;

    active = 0;
    entry = &D_801DBDD4[arg0->unkE];
    flag = 1 << arg0->unkE;
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CA5EC;
    prim->frame = arg0->unkC & 3;
    prim->flags = 0;
    point = arg0->unk18;
    size = arg0->unk1C;
    for (i = 0; i < 7; i++, point--, size -= 48) {
        if (point < D_801DBDD4_POINT_COUNT) {
            if (point < 0) {
                break;
            }
            func_800C96E4(&entry->unk38[point], (s16)size, -(size >> 3));
            D_801DBDC4 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DBDC4);
        }
    }
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) && arg0->unk18 < D_801DBDD4_POINT_COUNT + 7) {
        for (k = 0; k < 5; k++) {
            for (j = 0; j < D_801DD954_COUNT; j++) {
                if (D_801DD954[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801DD954_COUNT && i >= 7 && point >= 0) {
                D_801DD954[j].unk4 = k + 4;
                if (D_801DD954[j].unk4 < 8) {
                    D_801DD954[j].unk0 = flag;
                    D_801DD954[j].unk6 = size;
                    D_801DD954[j].unk8 = entry->unk38[point];
                }
            }
            point--;
        }
    }
    for (j = 0; j < D_801DD954_COUNT; j++) {
        if (D_801DD954[j].unk0 & flag) {
            prim->frame = D_801DD954[j].unk4;
            func_800C96E4(&D_801DD954[j].unk8, D_801DD954[j].unk6, -(D_801DD954[j].unk6 >> 4));
            D_801DBDC4 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DBDC4);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DD954[j].unk4 += 2;
                if (D_801DD954[j].unk4 >= 8) {
                    D_801DD954[j].unk0 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    if (arg0->unk1A >= 6) {
        arg0->unk1A--;
    }
    arg0->unkC++;
    if (arg0->unk18 < D_801DBDD4_POINT_COUNT + 7 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0800(D_801CAFA4_Node *arg0) {
    BattleSpritePrim *prim;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CA21C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801DBDC4 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DBDC4);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unkC++;
        return (s16)prim->nextOffset < 0 ? 2 : 0;
    }
    return 0;
}

static s32 func_801A08E0(D_801CAFA4_Node *arg0) {
    SVECTOR angle;
    MATRIX m;
    VECTOR scale;
    BattleEffectPrim *prim;
    s32 head;

    angle.vx = 0x400;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&m, &scale);
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CAAB8;
    *(s32 *)&prim->unk08 = 0; // cleared as one word
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 6) {
        prim->depth = (arg0->unkC - 6) << 9;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    head = D_801DBDC4;
    D_801DBDC4 = func_800CBC68(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A >> 4;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 8;
        arg0->unkC++;
        return (arg0->unkC > 13) * 2;
    }
    return 0;
}

static s32 func_801A0A88(D_801CAFA4_Node *arg0) {
    D_801DBDD4_Entry *entry;
    D_801CAFA4_Node *node;
    D_801CAFA4_Node *ring;
    func_800C71D8_arg1 *work;
    s32 dz;
    s32 i; // the match needs this to hold a third of the way in x as well

    entry = &D_801DBDD4[arg0->unkE];
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800B3960(&D_800EF2D0[D_801CAF7C], 0xF0, 0, &entry->unk10);
        entry->unk0 = D_801CAF1C[arg0->unk18];
        ApplyMatrixSV(&D_800EF2D0[D_801CAF7C].mtx, &entry->unk0, &entry->unk0);
        entry->unk0.vx += entry->unk10.vx;
        entry->unk0.vy += entry->unk10.vy;
        entry->unk0.vz += entry->unk10.vz;
        func_800B37E0(D_801CAF74->unk002, &entry->unk8);
        entry->unk8.vx += rand() % 5200 - 2600;
        entry->unk8.vz += rand() % 2000 - 1000;
        entry->unk18[0] = entry->unk0;
        entry->unk18[3] = entry->unk8;
        i = (entry->unk8.vx - entry->unk0.vx) / 3;
        dz = (entry->unk8.vz - entry->unk0.vz) / 3;
        entry->unk18[1].vx = entry->unk0.vx + i;
        entry->unk18[1].vy = entry->unk0.vy - (rand() % 2800 + 500);
        entry->unk18[1].vz = entry->unk0.vz + dz;
        entry->unk18[2].vx = entry->unk0.vx + i * 2;
        entry->unk18[2].vy = entry->unk18[1].vy - (rand() % 600 + 50);
        entry->unk18[2].vz = entry->unk0.vz + dz * 2;
        work = func_800B3698(sizeof(func_800C71D8_arg1));
        func_800C7134(4, entry->unk18, work->unk0);
        for (i = 0; i < D_801DBDD4_POINT_COUNT; i++) {
            func_800C71D8(4, work, &entry->unk38[i], (i << 12) / (D_801DBDD4_POINT_COUNT - 1));
        }
        func_800B36B8(sizeof(func_800C71D8_arg1));
    }
    if (arg0->unkC == 1) {
        node = func_800B2A84(&D_801CBDB4, func_801A0238);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk10 = D_801CAF1C[0];
        ApplyMatrixSV(&D_800EF2D0[D_801CAF7C].mtx, &node->unk10, &node->unk10);
        node->unk10.vx += entry->unk10.vx;
        node->unk10.vy += entry->unk10.vy;
        node->unk10.vz += entry->unk10.vz;
        node->unk1C = rand() % 1024 + 0x600;
        node->unk1E = node->unk1C / 7;
    }
    if (arg0->unkC == 7) {
        node = func_800B2A84(&D_801CBDB4, func_801A0494);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk18 = 0;
        node->unk1A = 7;
        node->unk1C = rand() % 512 + 0x900;
    }
    if (arg0->unkC == 16) {
        node = func_800B2A84(&D_801CBDB4, func_801A0800);
        node->unkC = 0;
        node->unk10.vx = entry->unk8.vx;
        node->unk10.vy = -(rand() % 400 + 100);
        node->unk10.vz = entry->unk8.vz;
        node->unk1C = rand() % 1536 + 0xE00;
        ring = func_800B2A84(&D_801CBDB4, func_801A08E0);
        ring->unkC = 0;
        ring->unk10 = node->unk10;
        ring->unk18 = rand() % 4096;
        ring->unk1A = rand() % 100 + 120;
        if (ring->unk18 & 1) {
            ring->unk1A = -ring->unk1A;
        }
        ring->unk1C = ring->unk1E = (rand() % 2048 + 0x2000) / 6;
    }
    arg0->unkC++;
    return (arg0->unkC > 29) * 2;
}

static s32 func_801A1188(D_801CAFA4_Node *arg0) {
    SVECTOR from;
    SVECTOR to;
    VECTOR dir;
    BattleSpritePrim *prim;
    s32 amount;
    s32 alive;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    alive = 0;
    prim->anim = &D_801CA440;
    prim->flags = 0;
    for (i = 0; i < D_801DE2B4_COUNT; i++) {
        if (D_801DE2B4[i].unk0 & arg0->unkE) {
            prim->frame = D_801DE2B4[i].unk4;
            func_800C96E4(&D_801DE2B4[i].unk8, D_801DE2B4[i].unk6, -(D_801DE2B4[i].unk6 >> 4));
            D_801DBDC4 = (s32)func_800C9E10(prim, D_800FA5E8->ot, 2, (void *)D_801DBDC4);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DE2B4[i].unk4++;
                if ((s16)prim->nextOffset < 0) {
                    D_801DE2B4[i].unk0 = 0;
                } else {
                    alive++;
                    D_801DE2B4[i].unk6 -= 4;
                    D_801DE2B4[i].unk8.vx += D_801DE2B4[i].unk10.vx;
                    D_801DE2B4[i].unk8.vy += D_801DE2B4[i].unk10.vy;
                    D_801DE2B4[i].unk8.vz += D_801DE2B4[i].unk10.vz;
                    D_801DE2B4[i].unk10.vx -= D_801DE2B4[i].unk10.vx >> 5;
                    D_801DE2B4[i].unk10.vy -= D_801DE2B4[i].unk10.vy >> 5;
                    D_801DE2B4[i].unk10.vz -= D_801DE2B4[i].unk10.vz >> 5;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC < 17) {
        ApplyMatrixSV(&D_800EF2D0[D_801CAF7C].mtx, &D_801CAF1C[arg0->unk18], &from);
        ApplyMatrixSV(&D_800EF2D0[D_801CAF7C].mtx, &D_801CAF1C[arg0->unk18 + 1], &to);
        from.vx += arg0->unk10.vx;
        from.vy += arg0->unk10.vy;
        from.vz += arg0->unk10.vz;
        to.vx += arg0->unk10.vx;
        to.vy += arg0->unk10.vy;
        to.vz += arg0->unk10.vz;
        dir.vx = to.vx - from.vx;
        dir.vy = to.vy - from.vy;
        dir.vz = to.vz - from.vz;
        VectorNormal(&dir, &dir);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < D_801DE2B4_COUNT; j++) {
                if (D_801DE2B4[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DE2B4_COUNT) {
                break;
            }
            D_801DE2B4[j].unk0 = arg0->unkE;
            D_801DE2B4[j].unk4 = 0;
            D_801DE2B4[j].unk6 = rand() % 1536 + 0x700;
            D_801DE2B4[j].unk8 = from;
            amount = rand() % 75 + 30;
            D_801DE2B4[j].unk10.vx = (amount * dir.vx >> 12) + (rand() % 40 - 20);
            D_801DE2B4[j].unk10.vy = (amount * dir.vy >> 12) + (rand() % 40 - 20);
            D_801DE2B4[j].unk10.vz = (amount * dir.vz >> 12) + (rand() % 40 - 20);
        }
    }
    arg0->unkC++;
    if (arg0->unkC < 4 || alive != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A16C0(D_801CAFA4_Node *arg0) {
    D_801CAFA4_Node *node;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 1 && arg0->unkC < 16) {
        node = func_800B2A84(&D_801CBDB4, func_801A0A88);
        node->unkC = 0;
        node->unkE = arg0->unkE;
        node->unk18 = rand() % 6 + 1;
        arg0->unkE++;
    }
    if (arg0->unkC == 1) {
        func_800B3960(&D_800EF2D0[D_801CAF7C], 0xF0, 0, &arg0->unk10);
        node = func_800B2A84(&D_801CBDB4, func_801A1188);
        node->unkC = 0;
        node->unkE = 1;
        node->unk10 = arg0->unk10;
        node->unk18 = 7;
        node = func_800B2A84(&D_801CBDB4, func_801A1188);
        node->unkC = 0;
        node->unkE = 2;
        node->unk10 = arg0->unk10;
        node->unk18 = 9;
    }
    if (arg0->unkC == 40) {
        func_800C00D8(D_801CAF74->anims->parts, D_801CAF74->anims->unk010);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801CAD28, 0, 0x80);
    }
    arg0->unkC++;
    return (arg0->unkC > 42) * 2;
}

static s32 func_801A18DC(D_801CAF84_Node *arg0) {
    s32 active;

    D_801DBDC4 = (s32)((arg0->unkC & 1) ? D_801CBDC4 + D_801CBDC4_HALF : D_801CBDC4);
    active = func_800B2B68(&D_801CBDB4);
    arg0->unkC++;
    return (active == 0) * 2;
}
