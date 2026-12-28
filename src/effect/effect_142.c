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
#include "effect/effect_142.h"

#define D_801D41D4_COUNT 2
#define D_801D4204_COUNT 150

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801D41D4_Node; /* 0x10 */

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
} D_801D4204_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801A0DB4_arg0; /* 0x24 */

extern EffectAnimSet *D_801D41C4;
extern D_801D41D4_Node D_801D41D4[D_801D41D4_COUNT];
extern func_800B2A84_List D_801D41F4;
extern D_801D4204_Node D_801D4204[D_801D4204_COUNT];
extern func_800B2A84_List D_801D5724;
extern u8 *D_801D5734;
extern void *D_801D5738;
extern BattleSpriteAnim D_801D2C44;
extern BattleSpriteAnim D_801D2C6C;
extern s32 D_801D2E18[];
extern s32 D_801D3230[];
extern s32 D_801D3A80[];
extern u8 D_801D3FB8[];
extern s32 D_801D4184[];
extern u8 D_801A1A50[];

#define D_801A2224_HALF 0x10000

extern u8 D_801A2224[];

static s32 func_801A0DB4(func_801A0DB4_arg0 *arg0);
static s32 func_801A1994(D_801D41D4_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801D41D4_Node *root;
    func_801A0DB4_arg0 *task;

    D_801D5734 = D_801A2224;
    D_801D41C4 = arg0;
    func_800B2A00(&D_801D41F4, D_801D41D4, sizeof(D_801D41D4_Node), D_801D41D4_COUNT);
    root = func_800B2A84(&D_801D41F4, func_801A1994);
    root->unkC = 0;
    func_800B2A00(&D_801D5724, D_801D4204, sizeof(D_801D4204_Node), D_801D4204_COUNT);
    task = func_800B2A84(&D_801D5724, func_801A0DB4);
    task->unkC = 0;
    task->unkE = 0;
    task->unk20 = D_801D41C4->anims->parts->half[0].unk0;
    task->unk22 = D_801D41C4->anims->unk000;
    if (!(D_801D41C4->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801A1A50);
        func_800BB084(D_801A2224);
    }
    return &D_801D41F4;
}

static s32 func_801A011C(D_801D4204_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk20, -(arg0->unk20 >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = func_800C94B8(5);
    prim->frame = 9 - (arg0->unkC >> 1);
    prim->clutRow[0] = 4;
    prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT0;
    head = &D_801D5738; // going through a pointer is needed for the match
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk10.vx += arg0->unk18;
        arg0->unk18 -= arg0->unk18 >> 4;
        arg0->unk10.vy += arg0->unk1A;
        arg0->unk1A += arg0->unk1A >> 4;
        arg0->unk10.vz += arg0->unk1C;
        arg0->unk1C -= arg0->unk1C >> 4;
        arg0->unk20 -= 40;
        arg0->unkC--;
        return (arg0->unkC < 0) * 2;
    }
    return 0;
}

static s32 func_801A02AC(D_801D4204_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801D5738; // going through a pointer is needed for the match
    prim->anim = &D_801D2C6C;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk10.vy += arg0->unk10.pad;
        arg0->unk10.pad += arg0->unk10.pad >> 5;
        arg0->unk1C -= arg0->unk1C >> 6;
        arg0->unkC++;
        return (arg0->unkC > 15) * 2;
    }
    return 0;
}

static s32 func_801A03E4(D_801D4204_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleSpritePrim *prim;
    void **head;

    angle.vx = 0x400;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D2C44;
    prim->frame = 0;
    prim->flags = 0;
    if (arg0->unkC < 6) {
        prim->colour.r = prim->colour.g = prim->colour.b = arg0->unkC * (128 / 6);
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    } else if (arg0->unkC >= 14) {
        prim->colour.r = prim->colour.g = prim->colour.b = 128 - (arg0->unkC - 14) * 16;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    head = &D_801D5738; // going through a pointer is needed for the match
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (arg0->unkC > 21) * 2;
}

static s32 func_801A0580(D_801D4204_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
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
    prim->dispatch = D_801D3A80;
    prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC < 4) {
        prim->depth = ONE - arg0->unkC * (ONE / 4);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    } else if (arg0->unkC >= 8) {
        prim->depth = (arg0->unkC - 8) * (ONE / 10);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801D5738 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D5738);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A -= arg0->unk1A >> 4;
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E / 10;
        arg0->unkC++;
        return (arg0->unkC > 17) * 2;
    }
    return 0;
}

static s32 func_801A07C0(D_801D4204_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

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
    prim->dispatch = D_801D3230;
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20;
    if (arg0->unkC >= 14) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 14) * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801D5738 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D5738);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk18 += arg0->unk1A;
    arg0->unk1A -= arg0->unk1A >> 4;
    arg0->unk20 += arg0->unk22;
    arg0->unk22 -= arg0->unk22 >> 3;
    arg0->unkC++;
    return (arg0->unkC > 21) * 2;
}

static s32 func_801A0970(D_801D4204_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    BattleEffectPrim *prim;

    if (arg0->unkE > 0) {
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unkE--;
        }
        return 0;
    }
    angle.vx = 0;
    angle.vy = arg0->unk18;
    angle.vz = 0;
    RotMatrix(&angle, &mtx);
    mtx.t[0] = arg0->unk10.vx;
    mtx.t[1] = arg0->unk10.vy;
    mtx.t[2] = arg0->unk10.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801D2E18;
    prim->unk18 = D_801D4184[arg0->unkC];
    prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK01 | BATTLE_EFFECT_PRIM_FLAG_UNK02 | BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 |
                  BATTLE_EFFECT_PRIM_FLAG_UNK1000;
    if (arg0->unkC >= 8) {
        prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
        prim->depth = (arg0->unkC - 8) * (ONE / 8);
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    // func_800CBC68 takes and returns the primitive pointer as an s32.
    D_801D5738 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801D5738);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        arg0->unk1E -= arg0->unk1E >> 3;
        arg0->unkC++;
        return (arg0->unkC > 15) * 2;
    }
    return 0;
}

static s32 func_801A0B48(func_801A0DB4_arg0 *arg0) {
    D_801D4204_Node *node;
    s32 count;
    s32 range;
    s32 amount;
    s32 extra;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    count = (arg0->unkC >> 1) + 1;
    range = count * 400;
    for (i = 0; i < count; i++) {
        node = func_800B2A84(&D_801D5724, func_801A0970);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk10.vx += rand() % range - (range >> 1);
        node->unk10.vz += rand() % range - (range >> 1);
        node->unk18 = rand() % 4096;
        node->unk1C = 0;
        amount = rand();
        extra = rand() % (count * 80) + 80;
        node->unk1E = amount % 144 + extra;
        node->unkE = node->unk18 & 1;
    }
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    arg0->unkC++;
    return (arg0->unkC > 9) * 2;
}

static s32 func_801A0DB4(func_801A0DB4_arg0 *arg0) {
    SVECTOR pan;
    D_801D4204_Node *node;
    func_801A0DB4_arg0 *trail;
    func_801A0DB4_arg0 *next;
    s32 count;
    s16 size;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &arg0->unk10);
        func_800C6DEC(&D_800EF2D0[arg0->unk22], &arg0->unk18);
        // func_800C6DEC leaves the slot's unk024 in pad. The swaps put it in vy.
        arg0->unk10.vy ^= arg0->unk10.pad;
        arg0->unk10.pad ^= arg0->unk10.vy;
        arg0->unk10.vy ^= arg0->unk10.pad;
        arg0->unk18.vy ^= arg0->unk18.pad;
        arg0->unk18.pad ^= arg0->unk18.vy;
        arg0->unk18.vy ^= arg0->unk18.pad;
    }
    if (arg0->unkC == 1) {
        trail = func_800B2A84(&D_801D5724, func_801A0B48);
        trail->unkC = 0;
        trail->unk10 = arg0->unk18;
        trail->unk18.vx = (arg0->unk10.vx - arg0->unk18.vx) / 8;
        trail->unk18.vy = (arg0->unk10.vy - arg0->unk18.vy) / 8;
        trail->unk18.vz = (arg0->unk10.vz - arg0->unk18.vz) / 8;
    }
    if (arg0->unkC == 9) {
        node = func_800B2A84(&D_801D5724, func_801A07C0);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = rand() % 4096;
        node->unk1A = rand() % 40 + 70;
        node->unk1C = 0x104F;
        node->unk20 = 0;
        node->unk22 = node->unk1C / 6;
    }
    if (arg0->unkC == 11) {
        for (i = 0; i < 3; i++) {
            node = func_800B2A84(&D_801D5724, func_801A0580);
            node->unkC = 0;
            node->unkE = i + rand() % 6;
            node->unk10.vx = arg0->unk10.vx;
            node->unk10.vy = arg0->unk10.vy - (i + 1) * 600;
            node->unk10.vz = arg0->unk10.vz;
            node->unk10.vy += rand() % 300 - 150;
            node->unk18 = rand() % 4096;
            node->unk1A = rand() % 90 + 40;
            size = rand() % 600 + 1200;
            node->unk1C = (size << 12) / 981;
            node->unk1E = node->unk1C / 30;
            node->unk20 = 0x9C9;
        }
    }
    if (arg0->unkC == 9) {
        node = func_800B2A84(&D_801D5724, func_801A03E4);
        node->unkC = 0;
        node->unk10 = arg0->unk10;
        node->unk18 = rand() % 4096;
        node->unk1C = 0x1C00;
    }
    if (arg0->unkC >= 10 && arg0->unkC < 12) {
        for (i = 0; i < 10; i++) {
            node = func_800B2A84(&D_801D5724, func_801A02AC);
            node->unkC = 0;
            node->unkE = i + rand() % 6;
            node->unk10 = arg0->unk10;
            node->unk10.vx += rand() % 1800 - 900;
            node->unk10.vy -= rand() % 1100 + 400;
            node->unk10.vz += rand() % 1800 - 900;
            node->unk10.pad = -(rand() % 100 + 40);
            node->unk1C = rand() % 1280 + 0xA00;
        }
    }
    if (arg0->unkC >= 9 && arg0->unkC < 12) {
        for (i = 0; i < 12; i++) {
            node = func_800B2A84(&D_801D5724, func_801A011C);
            node->unkC = rand() % 8 + 10;
            node->unkE = i + rand() % 6;
            node->unk10.vx = arg0->unk10.vx;
            node->unk10.vy = arg0->unk10.pad;
            node->unk10.vz = arg0->unk10.vz;
            node->unk10.vx += rand() % 1800 - 900;
            node->unk10.vy -= rand() % 1000 + 200;
            node->unk10.vz += rand() % 1800 - 900;
            node->unk18 = rand() % 200 - 100;
            node->unk1A = -(rand() % 70 + 40);
            node->unk1C = rand() % 200 - 100;
            node->unk20 = rand() % 1280 + 0xF00;
        }
    }
    if (arg0->unkC == 14) {
        func_800BFE1C(D_801D41C4->anims[arg0->unkE].parts);
    }
    if (arg0->unkC == 21) {
        count = arg0->unkE + 1;
        if (count <= D_801D41C4->anims->unk011) {
            next = func_800B2A84(&D_801D5724, func_801A0DB4);
            next->unkC = 0;
            next->unkE = count;
            next->unk20 = D_801D41C4->anims[count].parts->half[0].unk0;
            next->unk22 = D_801D41C4->anims[count].unk000;
        }
    }
    if (arg0->unkE == 0 && arg0->unkC < 7) {
        func_800C6DB4(arg0->unkC * (ONE / 12), 0);
    } else if (arg0->unkE == D_801D41C4->anims->unk011 && arg0->unkC >= 20) {
        func_800C6DB4(0x800 - (arg0->unkC - 20) * (ONE / 12), 0);
    }
    if (arg0->unkC == 3) {
        func_800C6DEC(&D_800EF2D0[arg0->unk20], &pan);
        func_800C4784(D_801D3FB8, 0x100, &pan);
    }
    arg0->unkC++;
    if (arg0->unkC < 27) {
        return 0;
    }
    if (arg0->unkE == D_801D41C4->anims->unk011) {
        func_800C6DB4(0, 0);
    }
    return 2;
}

static s32 func_801A193C(D_801D41D4_Node *arg0) {
    if (arg0->unkC == 1) {
        func_800B2FF8(D_801D5734, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return (arg0->unkE != 0) * 2;
}

static s32 func_801A1994(D_801D41D4_Node *arg0) {
    D_801D41D4_Node *node;
    s32 active;

    D_801D5738 = (arg0->unkC & 1) ? D_801D5734 + D_801A2224_HALF : D_801D5734;
    active = func_800B2B68(&D_801D5724);
    if (active == 0 && !(D_801D41C4->flags & EFFECT_ANIMSET_FLAG_UNK02)) {
        node = func_800B2A84(&D_801D41F4, func_801A193C);
        node->unkC = 0;
        node->unkE = 0;
    }
    arg0->unkC++;
    return (active == 0) * 2;
}
