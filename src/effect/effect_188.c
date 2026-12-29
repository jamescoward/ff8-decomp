/**
 * @file effect_188.c
 * @brief Shot - Normal Shot
 */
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
#include "effect/effect_188.h"

typedef struct {
    /** 0x00 */ struct EffectAttachment unk00;
    /** 0x14 */ u8 pad14[0x24 - 0x14];
    /** 0x24 */ MATRIX unk24;
} func_801A00FC_unk078;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x24 - 0x20];
} D_801CE158_Node; /* 0x24 */

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} D_801CD338_Node; /* 0x10 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801CFF68_Entry; /* 0x18 */

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ MATRIX unk4[4];
} D_801D1B88_Entry; /* 0x84 */

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A044C_scratch; /* 0x4C */

#define BATTLE_STATE_UNK201 (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)

#define D_801CD338_COUNT 4
#define D_801CE158_COUNT 100
#define D_801CFF68_COUNT 150
#define D_801D1B88_COUNT 5

#define D_801CEF90_FLAG_1 0x1
#define D_801CEF90_FLAG_2 0x2
#define D_801CEF90_FLAG_4 0x4

typedef struct {
    /** 0x00 */ SVECTOR unk00;
    /** 0x08 */ MATRIX unk08;
} D_801CEFA8_Struct;

extern D_801CEFA8_Struct D_801CEFA8[];
extern void *D_801CEF8C;
extern func_800B3B54_arg2 D_801A1F9C;
extern u8 D_801A350C[];
extern BattleSpriteAnim D_801CC1EC;
extern BattleSpriteAnim D_801CC2C4;
extern BattleSpriteAnim D_801CC338;
extern BattleSpriteAnim D_801CC708;
extern s32 D_801CC8B4[];
extern s32 D_801CCDFC[];
extern u8 D_801CD1EC[];
extern VECTOR D_801CD2C4;
extern u32 D_801CD2D4[D_801D1B88_COUNT];
extern EffectAnimSet *D_801CD2E8;
extern s32 D_801CD2F0;
extern D_801CD338_Node D_801CD2F8[D_801CD338_COUNT];
extern func_800B2A84_List D_801CD338;
extern D_801CE158_Node D_801CD348[D_801CE158_COUNT];
extern func_800B2A84_List D_801CE158;
extern D_801CE158_Node D_801CE168[D_801CE158_COUNT];
extern func_800B2A84_List D_801CEF78;
extern u8 *D_801CEF88;
extern s32 D_801CEF90;
extern s32 D_801CEF94;
extern s32 D_801CEF98;
extern s32 D_801CEF9C;
extern struct EffectMesh D_801CFF48;
extern D_801CFF68_Entry D_801CFF68[D_801CFF68_COUNT];
extern D_801CFF68_Entry D_801D0D78[D_801CFF68_COUNT];
extern D_801D1B88_Entry D_801D1B88[D_801D1B88_COUNT];
extern MATRIX D_801D1E28[4];
extern s32 D_801D1EA8;
extern s32 D_801D1EAC;

static void func_801A1CB0(void);
s32 func_801A1EC8(D_801CD338_Node *arg0);

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3);

void func_801A044C(BattleEffectSlot *arg0);
s32 func_801A0564(D_801CE158_Node *arg0);
s32 func_801A0A2C(D_801CE158_Node *arg0);
s32 func_801A0E50(D_801CE158_Node *arg0);
s32 func_801A1350(D_801CE158_Node *arg0);
s32 func_801A1BCC(D_801CD338_Node *arg0);

func_800B2A84_List *func_801A0000(EffectAnimSet *arg0) {
    D_801CEF88 = D_801A350C;
    D_801CD2E8 = arg0;
    D_801CD2F0 = arg0->slot;
    func_801A1CB0();
    return &D_801CD338;
}

static void func_801A0044(struct EffectAttachment *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    arg2->vx = arg2->vy = 0;
    arg2->vz = -ONE;
    ApplyMatrixLV(&joint->mtx, arg2, arg2);
    VectorNormal(arg2, arg2);
    arg3->vx = joint->mtx.t[0];
    arg3->vy = joint->mtx.t[1];
    arg3->vz = joint->mtx.t[2];
}

static void func_801A00FC(BattleEffectSlot *arg0, s32 arg1, VECTOR *arg2, SVECTOR *arg3) {
    MATRIX mtx;

    if (arg0->unk078 != NULL) {
        func_801A0044(arg0->unk078, arg1, arg2, arg3);
        CompMatrix(&arg0->mtx, &((func_801A00FC_unk078 *)arg0->unk078)->unk24, &mtx);
        ApplyMatrixLV(&mtx, arg2, arg2);
        VectorNormal(arg2, arg2);
        ApplyMatrixSV(&mtx, arg3, arg3);
        arg3->vx += mtx.t[0];
        arg3->vy += mtx.t[1];
        arg3->vz += mtx.t[2];
    }
}

static s32 func_801A01C8(D_801CE158_Node *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return arg0->unkC >= arg0->unkE ? 2 : 0;
}

static s32 func_801A0278(D_801CE158_Node *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unkE * arg0->unkC, 0);
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    if (arg0->unkC >= arg0->unkE) {
        func_800C6DB4(0, 0);
        return 2;
    }
    return 0;
}

static void func_801A033C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        arg1[i] = joints[i].mtx;
    }
}

static void func_801A03C4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        joints[i].mtx = arg1[i];
    }
}

#ifdef NON_MATCHING
void func_801A044C(BattleEffectSlot *arg0) {
    func_801A044C_scratch *s;
    struct EffectAttachment *attach;

    s = func_800B3698(sizeof(func_801A044C_scratch));
    if (arg0->unk078 != NULL && !(arg0->flags & BATTLE_SLOT_FLAG_UNK200)) {
        CompMatrix(&D_800F02C8, &arg0->mtx, &s->unk0);
        attach = arg0->unk078;
        s->unk20.unk14 = 0;
        s->unk20.unk16 = 0;
        s->unk20.unk18 = 320;
        s->unk20.unk1A = 216;
        s->unk20.unk04 = (func_800BB368_out *)D_800F085C;
        s->unk20.unk10 = D_800FA4FC;
        s->unk20.unk20 = -1;
        s->unk20.unk1C.word = arg0->unk028.word;
        s->unk20.unk28 = s->unk20.unk29 = s->unk20.unk2A = arg0->unk7;
        CompMatrix(&s->unk0, &((func_801A00FC_unk078 *)arg0->unk078)->unk24, &s->unk0);
        func_800BD1B4(attach, &s->unk0);
        D_800FA5F0 = func_800BB1B4(attach->mesh, &s->unk20, D_800FA5E8->ot, 4, D_800FA5F0);
    }
    func_800B36B8(sizeof(func_801A044C_scratch));
}
#else
INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A044C);
#endif

#ifdef NON_MATCHING
s32 func_801A0564(D_801CE158_Node *arg0) {
    u32 colour;
    s32 slot;
    s32 index;
    s32 count;
    s32 i;

    slot = arg0->unkC % D_801D1B88_COUNT;
    D_801D1B88[slot].unk0 = 1;
    func_801A033C(D_800EF2D0[D_801CD2F0].unk078, D_801D1B88[slot].unk4);
    func_801A033C(D_800EF2D0[D_801CD2F0].unk078, D_801D1E28);
    colour = D_800EF2D0[D_801CD2F0].unk028.word;
    index = arg0->unkC - 1;
    if (index < 0) {
        index = 0;
    } else {
        index %= D_801D1B88_COUNT;
    }
    count = D_801D1B88_COUNT;
    if (arg0->unkC >= D_801D1EA8) {
        count = D_801D1B88_COUNT - (arg0->unkC - D_801D1EA8);
    }
    for (i = 0; i < count; i++) {
        if (D_801D1B88[index].unk0 == 0) {
            break;
        }
        func_801A03C4(D_800EF2D0[D_801CD2F0].unk078, D_801D1B88[index].unk4);
        index--;
        D_800EF2D0[D_801CD2F0].unk028.word = D_801CD2D4[i];
        func_801A044C(&D_800EF2D0[D_801CD2F0]);
        if (index < 0) {
            index = D_801D1B88_COUNT - 1;
        }
    }
    func_801A03C4(D_800EF2D0[D_801CD2F0].unk078, D_801D1E28);
    D_800EF2D0[D_801CD2F0].unk028.word = colour;
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return arg0->unkC >= D_801D1EA8 + D_801D1B88_COUNT ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0564);
#endif

static s32 func_801A08B0(D_801CE158_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    D_801CEFA8_Struct *place = &D_801CEFA8[arg0->unkE];
    BattleEffectPrim *prim;

    angle.vx = 0;
    angle.vy = 0;
    angle.vz = arg0->unk18;
    RotMatrixYXZ(&angle, &mtx);
    MulMatrix2(&place->unk08, &mtx);
    mtx.t[0] = place->unk00.vx;
    mtx.t[1] = place->unk00.vy;
    mtx.t[2] = place->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CC8B4;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC == 1) {
        prim->depth = 0xC00;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CEF8C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CEF8C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return arg0->unkC > 1 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801A0A2C(D_801CE158_Node *arg0) {
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    MATRIX unused; // never used, but the stack frame only matches the original with it
    D_801CEFA8_Struct *place = &D_801CEFA8[arg0->unkE];
    BattleEffectPrim *prim;
    s32 done;

    angle.vx = 0;
    angle.vy = 0;
    angle.vz = arg0->unk18;
    RotMatrixYXZ(&angle, &mtx);
    MulMatrix2(&place->unk08, &mtx);
    mtx.t[0] = place->unk00.vx;
    mtx.t[1] = place->unk00.vy;
    mtx.t[2] = place->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    prim->dispatch = D_801CCDFC;
    prim->unk08.word = 0;
    prim->flags = 0x33;
    if (arg0->unkC > 0) {
        prim->depth = (arg0->unkC - 1) * 0x555;
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
    }
    D_801CEF8C = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801CEF8C);
    func_800B36B8(sizeof(BattleEffectPrim));
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    done = arg0->unkC > 3 ? 2 : 0;
    arg0->unk1C += arg0->unk1E;
    arg0->unk1E -= arg0->unk1E / 3;
    return done;
}
#else
INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0A2C);
#endif

s32 func_801A0C00(D_801CE158_Node *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s16 angle;

    angle = arg0->unk1C;
    func_800C96E4(&D_801CEFA8[arg0->unkE].unk00, angle, -(angle >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801CEF8C;
    prim->anim = &D_801CC1EC;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

static s32 func_801A0CF8(D_801CE158_Node *arg0) {
    void *head;
    SVECTOR angle;
    MATRIX mtx;
    VECTOR scale;
    D_801CEFA8_Struct *place = &D_801CEFA8[arg0->unkE];
    BattleSpritePrim *prim;

    angle.vx = 0x400;
    angle.vy = 0;
    angle.vz = 0;
    RotMatrixYXZ(&angle, &mtx);
    mtx.t[0] = place->unk00.vx;
    mtx.t[1] = 0;
    mtx.t[2] = place->unk00.vz;
    scale.vx = scale.vy = scale.vz = arg0->unk1C;
    ScaleMatrix(&mtx, &scale);
    CompMatrix(&D_800F02C8, &mtx, &mtx);
    SetRotMatrix(&mtx);
    SetTransMatrix(&mtx);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801CC2C4;
    prim->frame = arg0->unkC;
    head = D_801CEF8C;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    D_801CEF8C = func_800C9E10(prim, D_800FA5E8->ot, 2, head);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    arg0->unkC++;
    return (prim->nextOffset >> 14) & 2;
}

#ifdef NON_MATCHING
s32 func_801A0E50(D_801CE158_Node *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    D_801CFF68_Entry *entries;
    D_801CFF68_Entry *entry;
    s32 id;
    s32 alive;
    s32 speed;
    s32 i;
    s32 j;

    if (arg0->unkE & 1) {
        entries = D_801CFF68;
    } else {
        entries = D_801D0D78;
    }
    prim = func_800B3698(sizeof(BattleSpritePrim));
    if (arg0->unkC < 16) {
        prim->anim = &D_801CC338;
        prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
        prim->frame = arg0->unkC;
        func_800C96E4(&arg0->unk10, arg0->unk1C, -arg0->unk10.pad);
        D_801CEF8C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CEF8C);
    }
    alive = 0;
    prim->anim = &D_801CC708;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    id = arg0->unkE + 1;
    entry = entries;
    for (i = 0; i < D_801CFF68_COUNT; i++, entry++) {
        if (entry->unk0 == id) {
            prim->frame = entry->unk4;
            func_800C96E4(&entry->unk8, entry->unk6, -arg0->unk10.pad);
            D_801CEF8C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CEF8C);
            if (!(D_800EEC5C & BATTLE_STATE_UNK201)) {
                entry->unk4++;
                if ((s16)prim->nextOffset < 0) {
                    entry->unk0 = 0;
                } else {
                    alive++;
                    entry->unk8.vx += entry->unk10.vx;
                    entry->unk8.vy += entry->unk10.vy;
                    entry->unk8.vz += entry->unk10.vz;
                    entry->unk10.vx -= entry->unk10.vx >> 2;
                    entry->unk10.vy -= entry->unk10.vy >> 2;
                    entry->unk10.vz -= entry->unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    if (arg0->unkC == 0) {
        for (i = 0; i < 16; i++) {
            for (j = 0; j < D_801CFF68_COUNT; j++) {
                if (entries[j].unk0 == 0) {
                    break;
                }
            }
            if (j < D_801CFF68_COUNT) {
                entry = &entries[j];
                entry->unk0 = id;
                entry->unk4 = 0;
                entry->unk6 = rand() % 1152 + 0x100;
                entry->unk8 = arg0->unk10;
                entry->unk8.vx += rand() % 300 - 150;
                entry->unk8.vy += rand() % 300 - 150;
                entry->unk8.vz += rand() % 300 - 150;
                dir.vx = rand() % 4096 - 0x800;
                dir.vy = rand() % 4096 - 0x800;
                dir.vz = rand() % 4096 - 0x800;
                VectorNormal(&dir, &dir);
                speed = rand() % 400 + 180;
                entry->unk10.vx = (speed * dir.vx) >> 12;
                entry->unk10.vy = (speed * dir.vy) >> 12;
                entry->unk10.vz = (speed * dir.vz) >> 12;
            }
        }
    }
    arg0->unkC++;
    if (arg0->unkC >= 4 && alive == 0) {
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A0E50);
#endif

#ifdef NON_MATCHING
s32 func_801A1350(D_801CE158_Node *arg0) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR axis;
    D_801CEFA8_Struct *place;
    D_801CE158_Node *flash;
    D_801CE158_Node *ring;
    D_801CE158_Node *smoke;
    D_801CE158_Node *hit;
    D_801CE158_Node *last;
    s32 part;

    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    if (!(D_801CEF90 & D_801CEF90_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        if (D_801CEF90 & D_801CEF90_FLAG_4) {
            return 0;
        }
        func_800C2AB0(&D_800EF2D0[D_801CD2F0], arg0->unk18);
        D_801CEF90 |= D_801CEF90_FLAG_4;
    }
    if (arg0->unkC == 8) {
        D_801CD2E8->unk009 = 1;
        D_801CEF90 &= ~D_801CEF90_FLAG_4;
    }
    if (arg0->unkC == 0) {
        place = &D_801CEFA8[arg0->unkE];
        func_801A00FC(&D_800EF2D0[D_801CD2F0], 2, &dir, &pos);
        place->unk00.vx = pos.vx + (dir.vx * 350 >> 12);
        place->unk00.vy = pos.vy + (dir.vy * 350 >> 12);
        place->unk00.vz = pos.vz + (dir.vz * 350 >> 12);
        func_800C6F88(func_800C6EAC(&D_801CD2C4, &dir, &axis), &place->unk08, &axis);
        flash = func_800B2A84(&D_801CE158, func_801A08B0);
        flash->unkC = 0;
        flash->unkE = arg0->unkE;
        flash->unk18 = rand() % 4096;
        flash->unk1C = rand() % 1280 + 0x900;
        ring = func_800B2A84(&D_801CE158, func_801A0A2C);
        ring->unkC = 0;
        ring->unkE = arg0->unkE;
        ring->unk18 = rand() % 4096;
        ring->unk1C = ring->unk1E = (rand() % 1536 + 0x800) / 3;
        smoke = func_800B2A84(&D_801CE158, func_801A0C00);
        smoke->unkC = 0;
        smoke->unkE = arg0->unkE;
        smoke->unk1C = rand() % 1792 + 0x400;
        last = func_800B2A84(&D_801CE158, func_801A0CF8);
        last->unkC = 0;
        last->unkE = arg0->unkE;
        last->unk1C = smoke->unk1C * 9 >> 3;
    }
    if (arg0->unkC == 1) {
        part = D_800EF2D0[arg0->unk1A].unk060.mesh->skeleton->count;
        if (part != 0) {
            part = rand() % part;
        }
        hit = func_800B2A84(&D_801CE158, func_801A0E50);
        hit->unkC = 0;
        hit->unkE = D_801CEF9C;
        D_801CEF9C++;
        func_800B3960(&D_800EF2D0[arg0->unk1A], part, rand() % 4096, &hit->unk10);
        hit->unk10.pad = D_800EF2D0[arg0->unk1A].unk026 * 125 >> 8;
        hit->unk1C = rand() % 3072 + 0x800;
    }
    if (arg0->unkC == 1) {
        func_800C00D8(D_801CD2E8->anims->parts, D_801CD2E8->anims->unk010);
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801CD1EC, (arg0->unkE & 1) ? 1 : 2, 0x80);
    }
    arg0->unkC++;
    return arg0->unkC > 9 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1350);
#endif

static s32 func_801A1910(D_801CD338_Node *arg0) {
    D_801CE158_Node *node;

    if (!(D_800EEC5C & BATTLE_STATE_UNK201)) {
        if (!(D_801CEF90 & D_801CEF90_FLAG_4)) {
            if (arg0->unkC == 0) {
                func_800C2AB0(&D_800EF2D0[D_801CD2F0], 2);
                node = func_800B2A84(&D_801CE158, func_801A0278);
                node->unkC = 0;
                node->unkE = 8;
                node->unk18 = 0x800;
                D_801D1EA8 = D_801D1EAC;
            }
            if (arg0->unkC == 1) {
                func_800C00D8(D_801CD2E8->anims->parts, D_801CD2E8->anims->unk010);
            }
            arg0->unkC++;
            if (arg0->unkC >= 12) {
                D_801CEF90 |= D_801CEF90_FLAG_2;
                D_801CD2E8->unk009 = 1;
                return 2;
            }
        }
    }
    return 0;
}

static s32 func_801A1A5C(D_801CE158_Node *arg0) {
    D_801CE158_Node *node;
    s32 i;

    if (!(D_800EEC5C & BATTLE_STATE_UNK201)) {
        if (arg0->unkC == 0) {
            func_800B3B54(&D_800EF2D0[D_801CD2F0], &D_801CFF48, &D_801A1F9C);
            func_800C2AB0(&D_800EF2D0[D_801CD2F0], 1);
            node = func_800B2A84(&D_801CE158, func_801A01C8);
            node->unkC = 0;
            node->unkE = 8;
            node->unk18 = 0x800;
            node = func_800B2A84(&D_801CE158, func_801A0564);
            node->unkC = 0;
            D_801D1EA8 = 999999;
            for (i = 0; i < D_801D1B88_COUNT; i++) {
                D_801D1B88[i].unk0 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 7) {
            D_801CEF90 |= D_801CEF90_FLAG_1;
            D_801CD2E8->unk009 = 1;
            return 2;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
s32 func_801A1BCC(D_801CD338_Node *arg0) {
    EffectAnimSet **set;

    if (D_800EEC5C & BATTLE_STATE_UNK201) {
        return 0;
    }
    if (!(D_801CEF90 & D_801CEF90_FLAG_1)) {
        return 0;
    }
    if (arg0->unkC == 0) {
        set = &D_801CD2E8;
        if (arg0->unkE < 9) {
            (*set)->unk008 = 2;
        } else {
            (*set)->unk008 = 1;
        }
        (*set)->unk009 = 0;
        func_801A1CB0();
    }
    if (D_801CD2E8->unk009 == 1) {
        arg0->unkC = -1;
        arg0->unkE++;
    }
    arg0->unkC++;
    return arg0->unkE >= 10 ? 2 : 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1BCC);
#endif

static void func_801A1CB0(void) {
    D_801CD338_Node *task;
    D_801CE158_Node *node;
    s32 i;

    switch (D_801CD2E8->unk008) {
    case 0:
        func_800B2A00(&D_801CD338, D_801CD2F8, sizeof(D_801CD338_Node), D_801CD338_COUNT);
        task = func_800B2A84(&D_801CD338, func_801A1EC8);
        task->unkC = 0;
        func_800B2A00(&D_801CE158, D_801CD348, sizeof(D_801CE158_Node), D_801CE158_COUNT);
        func_800B2A00(&D_801CEF78, D_801CE168, sizeof(D_801CE158_Node), D_801CE158_COUNT);
        node = func_800B2A84(&D_801CEF78, func_801A1A5C);
        node->unkC = 0;
        D_801CEF90 = 0;
        D_801CEF94 = 0;
        D_801CEF98 = 0;
        D_801CEF9C = 0;
        D_801D1EAC = 0;
        for (i = 0; i < D_801CFF68_COUNT; i++) {
            D_801CFF68[i].unk0 = D_801D0D78[i].unk0 = 0;
        }
        func_800C3704();
        func_800BB084(D_801A350C);
        break;
    case 1:
        task = func_800B2A84(&D_801CD338, func_801A1910);
        task->unkC = 0;
        break;
    case 2:
        node = func_800B2A84(&D_801CEF78, func_801A1350);
        if (node != NULL) {
            node->unkC = 0;
            node->unk18 = D_801CEF94 + 3;
            node->unkE = D_801CEF98 % D_801CE158_COUNT;
            D_801CEF98++;
            node->unk1A = D_801CD2E8->anims->parts->half[0].unk0;
            D_801CEF94 = D_801CEF94 < 2 ? D_801CEF94 + 1 : 0;
        }
        break;
    }
}

#ifdef NON_MATCHING
s32 func_801A1EC8(D_801CD338_Node *arg0) {
    u8 *buffer = D_801CEF88;
    s32 count;
    s32 count2;

    if (arg0->unkC & 1) {
        buffer += 0xC000;
    }
    D_801CEF8C = buffer;
    count = func_800B2B68(&D_801CEF78);
    count2 = func_800B2B68(&D_801CE158);
    if (!(D_800EEC5C & BATTLE_STATE_UNK201)) {
        D_801D1EAC++;
    }
    arg0->unkC++;
    if (count2 == 0 && count == 0 && (D_801CEF90 & D_801CEF90_FLAG_2)) {
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_188/nonmatchings/effect_188", func_801A1EC8);
#endif
