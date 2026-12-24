/**
 * @file effect_070_5440.c
 * @brief Shockwave Pulsar
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"
#include "battle/bc_object14.h"
#include "peripherals/vibration.h"
#include "effect.h"
#include "effect/lib/emit.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_070_1EB4.h"
#include "effect/effect_070_40F4.h"
#include "effect/effect_070_5440.h"

#define FUNC_801A5A6C_GTE_FLAGS 0x60000

void func_801A5478(s32 arg0);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A65DC_work;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801B8CDC_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801B8CDC_Struct_Unk8 unk8[1];
} D_801B8CDC_Struct;

extern D_801B8CDC_Struct *D_801B8CDC;

// func_801A5EE4 reads the two counts of a BattleSpriteAnim as signed.
typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA[1];
} func_801A5EE4_anim;

typedef struct {
    /** 0x00 */ BattleSpriteAnim *unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s8 unkC;
    /** 0x0D */ s8 unkD;
    /** 0x0E */ s8 unkE;
    /** 0x0F */ s8 unkF;
} func_801A60BC_ret;

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
} func_801A705C_target;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ func_801A705C_target *unkC;
} func_801A64FC_ret;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A6800_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A7DB8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[54];
    /** 0xEC */ u8 padEC[0x28];
} func_801A69F8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ func_801A705C_target *unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s32 unk14[1];
} func_801A6A68_arg0;

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x000E */ s16 unkE;
    /** 0x0010 */ s32 unk10;
    /** 0x0014 */ func_801A705C_target unk14[3];
    /** 0x005C */ s32 unk5C[1088];
} func_801A705C_arg0;

typedef struct {
    /** 0x00000 */ func_801A69F8_arg0 unk0[6];
    /** 0x00678 */ D_801B8CDC_Struct unk678;
    /** 0x00688 */ u8 pad688[0x38];
    /** 0x006C0 */ func_801A705C_arg0 unk6C0;
    /** 0x0181C */ func_801A60BC_ret unk181C[128];
    /** 0x0201C */ func_801A64FC_ret unk201C[64];
    /** 0x0241C */ SVECTOR unk241C[4432];
    /** 0x0AE9C */ u8 unkAE9C[2][0x10000];
} D_801B8CFC_Struct;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A6F64_vec;

typedef struct {
    /** 0x0 */ func_801A6F64_vec unk0;
    /** 0x6 */ func_801A6F64_vec unk6;
} func_801A6F64_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ EffectPrimBuild unk20;
} func_801A6394_work;

extern u8 D_801A836C[];
extern BattleSpriteAnim D_801A8528;
extern u8 D_801A885C[];
extern u8 D_801A89A8[];
extern u8 D_801A8B68[];
extern s32 D_801A8D88[];
extern u8 D_801B8C98[];
extern s32 D_801B8CB4;
extern func_801A60BC_ret *D_801B8C0C;
extern func_801A64FC_ret *D_801B8C10;
extern EffectAnimSet *D_801B8C1C;
extern BattleEffectSlot *D_801B8C20;
extern func_800B2A84_List D_801B8C24;
extern func_800B2A84_List D_801B8C34;
extern func_800B2A84_List D_801B8C44;
extern void *D_801B8C18;
extern SVECTOR D_801B8C84;
extern SVECTOR D_801B8C90;
extern s32 D_801B8CAC;
extern s32 D_801B8CB0;
extern u8 D_801A873C[];
extern EffectPoseModel D_801A8EA0;
extern EffectPoseModel D_801A9938;
extern EffectPoseModel D_801AAB18;
extern EffectPoseModel D_801ABBD8;
extern EffectPoseModel D_801B63F0;
extern BattleSpriteAnim D_801A837C;
extern func_801A7DB8_arg0 D_801B8C54;
extern D_801B8CFC_Struct *D_801B8CB8;
extern s32 D_801B8CE0[];
extern D_801B8CFC_Struct D_801B8CFC;

POLY_F4 *func_801A58A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);
s32 func_801A7DB8(func_801A7DB8_arg0 *arg0);

void func_801A5580(void);
void func_801A6F64(func_801A6F64_arg0 *arg0, func_801A6F64_arg0 *arg1, s32 arg2);
void func_801A65DC(BattleEffectSlot *arg0, s16 *arg1);
s32 func_801A6A68(func_801A6A68_arg0 *arg0);
s32 func_801A6D08(func_801A6A68_arg0 *arg0);
s32 func_801A705C(func_801A705C_arg0 *arg0);

void func_801A5440(D_801B8CDC_Struct *arg0) {
    D_801B8CDC = arg0;
    arg0->unk0 = 0;
    D_801B8CDC->unk1 = 0;
    D_801B8CDC->unk3 = D_801B8CDC->unk4 = 0;
    D_801B8CDC->unk2 = 1;
}

void func_801A5478(s32 arg0) {
    D_801B8CDC_Struct_Unk8 *entry = &D_801B8CDC->unk8[D_801B8CDC->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B8CDC->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B8CDC->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B8CDC->unk2);
        D_801B8CDC->unk1 = entry->unk0 - 3;
    } else {
        D_801B8CDC->unk1 = 0;
    }
    D_801B8CDC->unk4++;
    D_801B8CDC->unk0 = 0;
}

void func_801A5548(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B8CDC_Struct *list = D_801B8CDC;
    D_801B8CDC_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A5580(void) {
    D_801B8CDC_Struct_Unk8 *entry;

    if (D_801B8CDC->unk0 != 0) {
        return;
    }
    if (D_801B8CDC->unk4 < D_801B8CDC->unk3) {
        entry = &D_801B8CDC->unk8[D_801B8CDC->unk4];
        if (D_801B8CDC->unk1 != 0) {
            D_801B8CDC->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A5478);
            D_801B8CDC->unk0 = 1;
        }
    } else if (D_801B8CDC->unk1 != 0) {
        D_801B8CDC->unk1--;
    }
}

s32 func_801A562C(void) {
    if (D_801B8CDC->unk3 != D_801B8CDC->unk4 || D_801B8CDC->unk0 != 0 || D_801B8CDC->unk2 == 0 || D_801B8CDC->unk1 != 0) {
        func_801A5580();
        return 1;
    }
    D_801B8CDC->unk3 = D_801B8CDC->unk4 = 0;
    D_801B8CDC->unk2 = 1;
    return 0;
}

static s32 func_801A56B4(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

static s32 func_801A5748(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801B8CDC->unk4 && D_801B8CDC->unk2 != 0 && D_801B8CDC->unk1 == 0) || arg0 + 1 < D_801B8CDC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A5580();
    }
    return ready;
}

void func_801A57DC(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801B8CE0[i] = D_800EF2D0[i].flags;
    }
}

void func_801A5814(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A5850(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801B8CE0[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

POLY_F4 *func_801A58A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
    arg4->x1 = arg4->x3 = 320;
    arg4->y2 = arg4->y3 = 216;
    setPolyF4(arg4);
    setSemiTrans(arg4, 1);
    arg4->y0 = arg4->y1 = arg4->x2 = arg4->x0 = 0;
    arg4->r0 = arg0 * arg3 >> 12;
    arg4->g0 = arg1 * arg3 >> 12;
    arg4->b0 = arg2 * arg3 >> 12;
    addPrim(&D_800FA5E8->frontOT[3], arg4);
    return arg4 + 1;
}

#ifdef NON_MATCHING
void func_801A5964(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    // The match needs one local for the end of the hold and the weight.
    s32 weight;

    if (arg0 < arg4) {
        weight = ((arg0 + 1) << 12) / arg4;
        D_801B8C14 = func_801A58A8(arg1, arg2, arg3, weight, D_801B8C14);
    } else {
        weight = arg5 + arg4;
        if (arg0 < weight) {
            D_801B8C14 = func_801A58A8(arg1, arg2, arg3, ONE, D_801B8C14);
        } else {
            weight = ONE - ((arg0 - (weight - 1)) << 12) / arg6;
            D_801B8C14 = func_801A58A8(arg1, arg2, arg3, weight, D_801B8C14);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A5964);
#endif

void func_801A5A34(void) {
    func_801A60BC_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 128, entry = D_801B8CB8->unk181C; i != 0; i--, entry++) {
        entry->unkF = 0;
    }
    D_801B8C0C = D_801B8CB8->unk181C;
}

void *func_801A5A6C(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    POLY_FT4 *p = arg3;
    POLY_FT4 *next;
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    DR_TPAGE *tpage;
    s32 i;
    s32 flags;
    s32 w;
    s32 h;
    s32 uv;

    for (i = 0; i < count; i++, sprite++) {
        arg0->m.m[2][1] = 0;
        arg0->m.m[2][0] = 0;
        arg0->m.m[1][2] = 0;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][2] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[2][2] = ONE;
        flags = sprite->flags;
        arg0->m.m[0][0] = sprite->scaleX;
        arg0->m.m[1][0] = 0;
        arg0->m.m[0][1] = 0;
        arg0->m.m[1][1] = sprite->scaleY;
        w = sprite->w;
        h = sprite->h;
        arg0->corners[2].vx = -(w << 3);
        arg0->corners[0].vx = -(w << 3);
        arg0->corners[3].vx = w << 3;
        arg0->corners[1].vx = w << 3;
        arg0->corners[1].vy = -(h << 3);
        arg0->corners[0].vy = -(h << 3);
        arg0->corners[3].vy = h << 3;
        arg0->corners[2].vy = h << 3;
        arg0->m.t[0] = (sprite->x << 4) + (w << 3);
        arg0->m.t[1] = (sprite->y << 4) + (h << 3);
        arg0->m.t[2] = 0;
        gte_SetRotMatrix(&arg0->mtx);
        gte_ldclmv(&arg0->m.m[0][0]);
        gte_rtir();
        setlen(p, 9);
        p->r0 = sprite->shade;
        p->g0 = sprite->shade;
        p->b0 = sprite->shade;
        setcode(p, sprite->code);
        gte_stclmv(&arg0->m.m[0][0]);
        gte_ldclmv(&arg0->m.m[0][1]);
        gte_rtir();
        *(u32 *)&p->u0 = *(u32 *)&sprite->u;
        gte_stclmv(&arg0->m.m[0][1]);
        gte_ldclmv(&arg0->m.m[0][2]);
        gte_rtir();
        p->u2 = sprite->u;
        gte_stclmv(&arg0->m.m[0][2]);
        gte_SetTransMatrix(&arg0->mtx);
        gte_ldlv0(arg0->m.t);
        gte_rt();
        p->v1 = sprite->v;
        gte_stlvnl(arg0->m.t);
        gte_SetRotMatrix(&arg0->m);
        gte_SetTransMatrix(&arg0->m);
        gte_ldv3(&arg0->corners[0], &arg0->corners[1], &arg0->corners[2]);
        gte_rtpt();
        uv = sprite->u + w;
        if (uv > 0xFF) {
            uv = 0xFF;
        }
        p->u3 = uv;
        p->u1 = uv;
        gte_stflg(&arg0->gteFlag);
        if (!(arg0->gteFlag & FUNC_801A5A6C_GTE_FLAGS)) {
            p->tpage = flags & BATTLE_SPRITE_TPAGE_MASK;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->corners[3]);
            gte_rtps();
            uv = sprite->v + h;
            if (uv > 0xFF) {
                uv = 0xFF;
            }
            p->v3 = uv;
            p->v2 = uv;
            gte_stsxy(&p->x3);
            if (arg0->flags & BATTLE_SPRITE_FLAG_ADDITIVE) {
                next = p + 1;
                setlen(next, 1);
                tpage = (DR_TPAGE *)next;
                next = (POLY_FT4 *)(tpage + 1);
                tpage->code[0] = _get_mode(0, 1, getTPage(0, 1, 0, 0));
                addPrim(&arg1[arg2], tpage);
                addPrim(&arg1[arg2], p);
                p = next;
            } else {
                addPrim(&arg1[arg2], p);
                p++;
            }
        }
    }
    return p;
}

void func_801A5EE4(void) {
    BattleSpritePrim *work;
    func_801A60BC_ret *entry;
    func_801A5EE4_anim *anim;
    s32 *word;
    s32 offset;
    s32 frame;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801B8CB8->unk181C;
    // The match needs both counts to go down.
    for (i = 128; i != 0; entry++, i--) {
        if (entry->unkF != 0) {
            gte_SetRotMatrix(&D_800F02C8);
            gte_SetTransMatrix(&D_800F02C8);
            gte_ldv0(&entry->unk4);
            gte_rt();
            gte_stlvnl(work->mtx.t);
            word = (s32 *)&work->mtx;
            for (j = 5; j != 0; j--) {
                *word++ = 0;
            }
            work->mtx.m[0][0] = work->mtx.m[1][1] = work->mtx.m[2][2] = entry->unkA;
            anim = (func_801A5EE4_anim *)entry->unk0;
            work->anim = (BattleSpriteAnim *)anim;
            frame = (entry->unkF - 1) % anim->unk8 + 1;
            // The match needs a byte offset added to the address as a number.
            offset = (anim->unk8 - frame) * sizeof(s16);
            work->sprites = (BattleSprite *)((u8 *)anim + ((func_801A5EE4_anim *)((intrptr_t)anim + offset))->unkA[0]);
            work->spriteCount = *(s32 *)work->sprites;
            if (work->spriteCount < 0) {
                work->spriteCount &= 0x7FFFFFFF;
                work->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
            D_801B8C14 = func_801A5A6C(work, D_800FA5E8->ot, 2, D_801B8C14);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

func_801A60BC_ret *func_801A60BC(void) {
    func_801A60BC_ret *entry = D_801B8C0C;
    s32 i;

    if (entry->unkF == 0) {
found:
        if (entry >= &D_801B8CB8->unk181C[127]) {
            D_801B8C0C = D_801B8CB8->unk181C;
        } else {
            D_801B8C0C = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 128, entry = D_801B8CB8->unk181C; i != 0; i--, entry++) {
        if (entry->unkF == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A613C(void) {
    func_801A60BC_ret *entry = D_801B8CB8->unk181C;
    s32 i;

    // The match needs the count to go down.
    for (i = 128; i != 0; i--, entry++) {
        if (entry->unkF != 0) {
            entry->unkF--;
            entry->unk4 += entry->unkC << 2;
            entry->unk6 += entry->unkD << 2;
            entry->unk8 += entry->unkE << 2;
        }
    }
}

void func_801A61BC(void) {
    func_801A64FC_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 64, entry = D_801B8CB8->unk201C; i != 0; i--, entry++) {
        entry->unk0 = 0;
    }
    D_801B8C10 = D_801B8CB8->unk201C;
}

s32 func_801A61F4(BattleEffectSlot *arg0, s32 arg1, s32 *arg2) {
    EffectSkeleton *skeleton = arg0->unk060.mesh->skeleton;
    EffectJoint *joints = skeleton->joints;
    EffectJoint *joint;

    if (arg1 >= EFFECT_SKELETON_UNK_F0) {
        arg1 = skeleton->unk004[arg1 - EFFECT_SKELETON_UNK_F0];
    }
    joint = &joints[arg1];
    if (joint->unk000 < 0) {
        return 1;
    } else {
        ApplyMatrixLV(&arg0->mtx, (VECTOR *)joint->mtx.t, (VECTOR *)arg2);
        arg2[0] = arg2[0] / 2 + arg0->mtx.t[0];
        arg2[1] = arg2[1] / 2 + arg0->mtx.t[1];
        arg2[2] = arg2[2] / 2 + arg0->mtx.t[2];
        return 0;
    }
}

void func_801A62D0(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    s32 *word = (s32 *)arg3;
    s16 sine;
    s16 cosine;
    s32 i;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    sine = rsin(-arg0);
    cosine = rcos(-arg0);
    arg3->m[0][0] = cosine;
    arg3->m[1][1] = arg1;
    arg3->m[0][2] = -sine;
    arg3->m[2][0] = sine * arg2 >> 12;
    arg3->m[2][2] = cosine * arg2 >> 12;
}

void func_801A6394(void) {
    func_801A6394_work *work;
    func_801A64FC_ret *entry;
    s32 turn;
    s32 i;

    work = func_800B3698(sizeof(func_801A6394_work));
    work->unk20.unk018 = -0x100;
    work->unk20.flags = EFFECT_EMIT_TWO_SIDED;
    turn = D_801B8CB4 > 0 ? 0 : 0x800;
    entry = D_801B8CB8->unk201C;
    // The match needs the count to go down.
    for (i = 64; i != 0; entry++, i--) {
        if (entry->unk0 != 0) {
            func_801A62D0(turn, entry->unk4, entry->unk6, &work->unk0);
            func_801A61F4(entry->unkC->unk0, entry->unk2, work->unk0.t);
            work->unk0.t[1] += (entry->unkC->unk14 + entry->unkC->unk16) / 4;
            CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
            SetRotMatrix(&work->unk0);
            SetTransMatrix(&work->unk0);
            work->unk20.stream = D_801A8D88;
            D_801B8C14 = func_801A3C9C(&work->unk20, D_800FA5E8->ot, 2, D_801B8C14);
        }
    }
    func_800B36B8(sizeof(func_801A6394_work));
}

func_801A64FC_ret *func_801A64FC(void) {
    func_801A64FC_ret *entry = D_801B8C10;
    s32 i;

    if (entry->unk0 == 0) {
found:
        if (entry >= &D_801B8CB8->unk201C[63]) {
            D_801B8C10 = D_801B8CB8->unk201C;
        } else {
            D_801B8C10 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 64, entry = D_801B8CB8->unk201C; i != 0; i--, entry++) {
        if (entry->unk0 == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A657C(void) {
    func_801A64FC_ret *entry = D_801B8CB8->unk201C;
    s32 i;

    // The match needs the count to go down.
    for (i = 64; i != 0; entry++, i--) {
        if (entry->unk0 != 0) {
            entry->unk0--;
            entry->unk4 += entry->unk8;
            entry->unk6 += entry->unkA;
        }
    }
}

#ifdef NON_MATCHING
void func_801A65DC(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A65DC_work *work;
    EffectJoint *joints;
    EffectMesh *mesh;
    u32 *part;
    s16 *stream;
    SVECTOR out;
    s32 parts;
    s32 groups;
    s32 count;
    s32 i;
    s32 j;

    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    work = func_800B3698(sizeof(func_801A65DC_work));
    work->unk4 = -0x10000;
    work->unk0 = 0x10000;
    work->unk14 = arg0->unk07C;
    joints = arg0->unk060.mesh->skeleton->joints;
    work->unk8 = 0;
    work->unkC = ONE;
    mesh = arg0->unk060.mesh;
    part = mesh->parts;
    parts = *part++;
    for (i = 0; i < parts; i++) {
        stream = (s16 *)((u8 *)mesh->parts + *part++);
        if (work->unk14 & (1 << i)) {
            groups = *stream++;
            for (j = 0; j < groups; j++) {
                MATRIX *mtx = &joints[*stream++].mtx;

                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                count = *stream++;
                while (--count != -1) {
                    gte_func_801A459C(stream);
                    gte_rtps();
                    stream += 3;
                    // The original stores only the second half, for which the SDK has no macro.
                    gte_stsv(&out);
                    work->unk10 = out.vy;
                    if (work->unk10 < work->unk0) {
                        work->unk0 = work->unk10;
                    }
                    if (work->unk10 > work->unk4) {
                        work->unk4 = work->unk10;
                    }
                }
            }
        }
    }
    arg1[0] = work->unk4;
    arg1[1] = work->unk0;
    func_800B36B8(sizeof(func_801A65DC_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_070/nonmatchings/effect_070_5440", func_801A65DC);
#endif

void func_801A6800(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2, s16 arg3) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A6800_work *work;

    work = func_800B3698(sizeof(func_801A6800_work));
    attach = &arg0->unk060;
    RotMatrixYXZ(arg1, &work->unk0);
    work->unk20.vx = work->unk20.vy = work->unk20.vz = arg3;
    ScaleMatrix(&work->unk0, &work->unk20);
    work->unk0.t[0] = arg2->vx;
    work->unk0.t[1] = arg2->vy;
    work->unk0.t[2] = arg2->vz;
    CompMatrix(&arg0->mtx, &work->unk0, &work->unk0);
    CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
    ApplyMatrix(&work->unk0, arg2, &work->unk20);
    work->unk0.t[0] -= work->unk20.vx;
    work->unk0.t[1] -= work->unk20.vy;
    work->unk0.t[2] -= work->unk20.vz;
    func_800BD1B4(attach, &work->unk0);
    work->unk30.unk14 = 0;
    work->unk30.unk16 = 0;
    work->unk30.unk18 = 320;
    work->unk30.unk1A = 216;
    work->unk30.unk04 = (func_800BB368_out *)D_800F085C;
    *(s32 *)&work->unk30.unk1C = arg0->unk028.word;
    *(s32 *)&work->unk30.unk28 = 0; // the original clears all four bytes at once
    work->unk30.unk20 = arg0->unk07C;
    work->unk30.unk10 = D_800FA4FC;
    D_800FA5F0 = func_800BB1B4(attach->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
    func_800BC420(attach);
    second = arg0->unk078;
    if (second != NULL) {
        work->unk30.unk20 = -1;
        func_800BD1B4(second, &work->unk0);
        D_800FA5F0 = func_800BB1B4(second->mesh, &work->unk30, D_800FA5E8->ot, 4, D_800FA5F0);
        func_800BC420(second);
    }
    func_800B36B8(sizeof(func_801A6800_work));
}

s32 func_801A69F8(func_801A69F8_arg0 *arg0) {
    func_801A443C_arg2 req;

    req.unk0.vx = arg0->unkC.vx;
    req.unk0.vy = arg0->unkC.vy;
    req.unk0.vz = arg0->unkC.vz;
    req.unk20 = D_801B8CB8->unk241C;
    req.unk8.pad = 0;
    req.unk18 = D_801B8C98;
    req.unk1C = -0x80;
    return effectPoseWalk(arg0->unk14, func_801A443C, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A6A68(func_801A6A68_arg0 *arg0) {
    func_801A443C_arg2 req;
    func_801A705C_target *target = arg0->unkC;
    BattleEffectSlot *slot = target->unk0;
    func_801A60BC_ret *entry;
    s32 time = arg0->unk10 * 4096 / 29;
    s32 index = slot - D_800EF2D0;
    s32 speed;
    s32 i;

    req.unk0.vx = slot->pos.vx;
    req.unk0.vz = slot->pos.vz;
    req.unk0.vy = slot->pos.vy + (target->unk14 + target->unk16) / 2;
    req.unk20 = D_801B8CB8->unk241C;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = target->unk16 - target->unk14;
    req.unk8.pad = 1;
    req.unk18 = D_801B8C98;
    req.unk1C = -0x100;
    effectPoseWalk(arg0->unk14, func_801A443C, (EffectDrawRequest *)&req);
    if (arg0->unk10 == 5) {
        // The match needs the count to go down.
        for (i = 16; i != 0; i--) {
            entry = func_801A60BC();
            if (entry == NULL) {
                break;
            }
            speed = (rand() & 0xF) + 0x10;
            entry->unk4 = slot->pos.vx;
            entry->unk6 = slot->pos.vy;
            entry->unk8 = slot->pos.vz;
            entry->unkA = (rand() & 0x800) + 0xC00;
            entry->unkC = (rsin(i << 8) * speed) >> 12;
            entry->unkE = (rcos(i << 8) * speed) >> 12;
            entry->unkD = 0;
            entry->unk0 = &D_801A837C;
            entry->unkF = 0x10;
        }
    }
    time = 0x1000 - time;
    if (index & 1) {
        target->unkC.vx += time / 8;
        target->unkC.vy += time / 8;
    } else {
        target->unkC.vx -= time / 8;
        target->unkC.vy -= time / 8;
    }
    time = (time * time) >> 12;
    slot->pos.vy = time;
    arg0->unk10++;
    if (arg0->unk10 >= 30) {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        return 2;
    }
    return 0;
}

s32 func_801A6D08(func_801A6A68_arg0 *arg0) {
    func_801A443C_arg2 req;
    SVECTOR origin;
    func_801A705C_target *target = arg0->unkC;
    BattleEffectSlot *slot = target->unk0;
    func_801A69F8_arg0 *task;
    s32 size;
    s32 index;
    u32 time;

    req.unk0.vx = slot->pos.vx;
    req.unk0.vz = slot->pos.vz;
    req.unk0.vy = slot->pos.vy + (target->unk14 + target->unk16) / 2;
    req.unk20 = D_801B8CB8->unk241C;
    req.unk8.vx = req.unk8.vy = req.unk8.vz = target->unk16 - target->unk14;
    req.unk8.pad = 1;
    req.unk18 = D_801B8C98;
    req.unk1C = -0x100;
    effectPoseWalk(arg0->unk14, func_801A443C, (EffectDrawRequest *)&req);
    time = arg0->unk10 - 13;
    if (time < arg0->unk12) {
        index = slot - D_800EF2D0;
        size = (time << 12) / arg0->unk12;
        if (time == 0) {
            task = func_800B2A84(&D_801B8C24, func_801A69F8);
            task->unkC.vx = slot->pos.vx;
            task->unkC.vz = slot->pos.vz;
            task->unkC.vy = 0;
            effectPoseInit(&D_801A8EA0, task->unk14, sizeof(task->unk14));
        }
        if (index & 1) {
            target->unkC.vx += size / 8;
            target->unkC.vy += size / 8;
        } else {
            target->unkC.vx -= size / 8;
            target->unkC.vy -= size / 8;
        }
        size = (size * size) >> 12;
        slot->pos.vy = target->unk4.vy + size * -0x4000 / 0x2000;
        origin.vx = origin.vz = 0;
        origin.vy = (target->unk14 + target->unk16) >> 1;
        func_801A6800(slot, &target->unkC, &origin, 0x1000);
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    } else if (time < 200) {
        if (time == arg0->unk12) {
            slot->pos.vy = -0x3000;
        }
        slot->pos.vy -= 0x100;
    }
    arg0->unk10++;
    return 0;
}

void func_801A6F64(func_801A6F64_arg0 *arg0, func_801A6F64_arg0 *arg1, s32 arg2) {
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

s32 func_801A705C(func_801A705C_arg0 *arg0) {
    func_801A443C_arg2 req;
    SVECTOR origin;
    func_801A6F64_arg0 from1;
    func_801A6F64_arg0 to1;
    func_801A6F64_arg0 from2;
    func_801A6F64_arg0 to2;
    func_801A6F64_arg0 from3;
    func_801A6F64_arg0 to3;
    u32 time;
    u32 weight;

    if (arg0->unkC < 12) {
        D_801B8CAC = arg0->unkC * 2300 / 12;
    } else if (arg0->unkC >= 250) {
        D_801B8CAC = (262 - arg0->unkC) * 2300 / 12;
    } else {
        D_801B8CAC = 2300;
    }
    time = arg0->unkC - 50;
    if (time < 30) {
        if (time == 0) {
            effectPoseInit(&D_801B63F0, arg0->unk5C, 0x218);
        }
        req.unk0.vx = D_801B8C90.vx;
        req.unk0.vy = -0x4000;
        req.unk0.vz = D_801B8C90.vz;
        req.unk8.pad = 0;
        req.unk18 = D_801B8C98;
        req.unk1C = -0x80;
        req.unk20 = D_801B8CB8->unk241C;
        effectPoseWalk(arg0->unk5C, func_801A443C, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 80;
    if (time < 182) {
        s32 tilt;
        s32 shift;

        if ((u32)(arg0->unkC - 206) < 8) {
            func_801A5964(arg0->unkC - 206, 255, 255, 255, 7, 1, 0);
        }
        if (time == 0) {
            func_801A6A68_arg0 *task;
            func_801A705C_target *target;
            s32 i;

            func_800B2A00(&D_801B8C24, D_801B8CB8->unk0, sizeof(D_801B8CB8->unk0[0]), 6);
            func_801A5814();
            effectPoseInit(&D_801ABBD8, arg0->unk5C, sizeof(arg0->unk5C));
            for (i = 0; i < arg0->unkE; i++) {
                task = func_800B2A84(&D_801B8C24, func_801A6A68);
                target = &arg0->unk14[i];
                target->unk0->pos.vy = 0x1000;
                if ((target->unk0 - D_800EF2D0) & 1) {
                    target->unkC.vx = target->unkC.vy = -0x1DF5;
                } else {
                    target->unkC.vx = target->unkC.vy = 0x1DF5;
                }
                target->unkC.vz = 0;
                task->unk10 = 0;
                effectPoseInit(&D_801AAB18, task->unk14, 0xBC);
                task->unkC = target;
            }
        }
        if (time - 13 < 28) {
            s32 i;

            // The match needs the count to go down.
            for (i = 4; i != 0; i--) {
                func_801A60BC_ret *entry = func_801A60BC();
                s32 angle;

                if (entry == NULL) {
                    break;
                }
                rand();
                if (i & 1) {
                    entry->unk6 = 0x1000;
                    entry->unkD = -12;
                } else {
                    entry->unk6 = -0x1000;
                    entry->unkD = 12;
                }
                angle = rand();
                entry->unk4 = D_801B8C90.vx + (rsin(angle) >> 3);
                entry->unk8 = D_801B8C90.vz + (rcos(angle) >> 3) - (D_801B8CB4 * 2048);
                entry->unkA = 0x200;
                rand();
                entry->unkE = 0;
                entry->unkC = 0;
                entry->unk0 = &D_801A8528;
                entry->unkF = 80;
            }
        } else if (time - 115 < 16) {
            s32 i;

            for (i = 0; i < arg0->unkE; i++) {
                func_801A705C_target *owner = &arg0->unk14[i];
                BattleEffectSlot *slot = owner->unk0;
                s32 size = owner->unk14 - owner->unk16;
                s32 j;

                // The match needs the count to go down.
                for (j = 2; j != 0; j--) {
                    func_801A64FC_ret *ring = func_801A64FC();

                    if (ring == NULL) {
                        break;
                    }
                    ring->unk0 = 6;
                    ring->unk2 = (rand() * slot->unk060.mesh->skeleton->count) >> 15;
                    ring->unk6 = size + size * rand() / 65536;
                    ring->unk4 = ring->unk6 >> 1;
                    ring->unk8 = ring->unk4 >> 4;
                    ring->unkA = ring->unk4 >> 2;
                    ring->unkC = owner;
                }
            }
        }
        if (time >= 134) {
            s32 rest = time - 134;

            if (time == 134) {
                func_801A705C_target *target;
                s32 i;

                for (i = 0; i < arg0->unkE; i++) {
                    target = &arg0->unk14[i];
                    target->unk0->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
                    target->unk0->pos = target->unk4;
                }
                func_801A5850();
            }
            if (D_801B8CAC >= 2300 && rest < 32) {
                D_801B8CAC = ONE - rest * 1796 / 32;
            }
            tilt = -0x400;
            shift = 0;
        } else {
            func_801A705C_target *target;
            s32 i;

            tilt = 0;
            D_801B8CAC = ONE;
            shift = -(D_801B8CB4 << 11);
            origin.vx = origin.vz = 0;
            for (i = 0; i < arg0->unkE; i++) {
                target = &arg0->unk14[i];
                origin.vy = (target->unk14 + target->unk16) >> 1;
                func_801A6800(target->unk0, &target->unkC, &origin, 0x800);
                target->unk0->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
        }
        req.unk0.vx = D_801B8C90.vx;
        req.unk0.vy = 0;
        req.unk0.vz = D_801B8C90.vz + shift;
        req.unk8.pad = 0;
        req.unk18 = D_801A836C;
        req.unk1C = tilt;
        req.unk20 = D_801B8CB8->unk241C;
        effectPoseWalk(arg0->unk5C, func_801A443C, (EffectDrawRequest *)&req);
    }
    func_801A5EE4();
    func_801A6394();
    func_801A613C();
    func_801A657C();
    if (arg0->unkC == 0) {
        func_800C4764(D_801A885C, 0, 128);
    } else if (arg0->unkC == 80) {
        func_800C4764(D_801A89A8, 0, 128);
    } else if (arg0->unkC == 170) {
        func_800C4764(D_801A8B68, 0, 128);
    }
    if (arg0->unkC == 258) {
        stopVibration(arg0->unk10);
    }
    time = arg0->unkC - 1;
    if (time < 24 && !(time & 7)) {
        func_801A6A68_arg0 *task;
        func_801A705C_target *target;

        if ((s32)(time >> 3) < arg0->unkE) {
            target = &arg0->unk14[time >> 3];
            task = func_800B2A84(&D_801B8C24, func_801A6D08);
            target->unk0->flags |= BATTLE_SLOT_FLAG_UNK08;
            func_801A65DC(target->unk0, &target->unk14);
            task->unk10 = 0;
            task->unk12 = 50 - time;
            effectPoseInit(&D_801A9938, task->unk14, 0x100);
            task->unkC = target;
        }
    }
    if (arg0->unkC == 0) {
        func_800BD594();
        D_800FA500 = 0x120;
        D_800F02A0 = 0;
        D_800E3D78.vx = D_801B8C90.vx + 8;
        D_800E3D78.vy = -0x327;
        D_800E3D78.vz = D_801B8C90.vz + D_801B8CB4 * 340;
        D_800E3D70.vx = D_801B8C90.vx + 0x5A2;
        D_800E3D70.vy = -0xB6F;
        D_800E3D70.vz = D_801B8C90.vz + D_801B8CB4 * 3431;
    }
    time = arg0->unkC - 20;
    if (time < 39) {
        weight = (time << 12) / 38;
        from1.unk0.unk0 = D_801B8C90.vx + 8;
        from1.unk0.unk2 = -0x327;
        from1.unk0.unk4 = D_801B8C90.vz + D_801B8CB4 * 340;
        from1.unk6.unk0 = D_801B8C90.vx + 0x5A2;
        from1.unk6.unk2 = -0xB6F;
        from1.unk6.unk4 = D_801B8C90.vz + D_801B8CB4 * 3431;
        to1.unk0.unk0 = D_801B8C90.vx - 0x66;
        to1.unk0.unk2 = -0x20C1;
        to1.unk0.unk4 = D_801B8C90.vz + D_801B8CB4 * 2438;
        to1.unk6.unk0 = D_801B8C90.vx + 0x1A2;
        to1.unk6.unk2 = 0x6CD;
        to1.unk6.unk4 = D_801B8C90.vz + D_801B8CB4 * 10573;
        func_801A6F64(&from1, &to1, ONE - rcos(weight >> 2));
    }
    if (arg0->unkC == 59) {
        D_800E3D78.vx = D_801B8C90.vx - 0x16D;
        D_800E3D78.vy = -0x403D;
        D_800E3D78.vz = D_801B8C90.vz + D_801B8CB4 * 538;
        D_800E3D70.vx = D_801B8C90.vx - 0x169;
        D_800E3D70.vy = -0x3549;
        D_800E3D70.vz = D_801B8C90.vz + D_801B8CB4 * 8304;
    }
    time = arg0->unkC - 79;
    if (time < 40) {
        D_800FA500 = 200;
        from2.unk0.unk0 = D_801B8C90.vx - 0x1D;
        from2.unk0.unk2 = 0xBB7;
        from2.unk0.unk4 = D_801B8C90.vz + D_801B8CB4 * -291;
        from2.unk6.unk0 = D_801B8C90.vx - 0x18D5;
        from2.unk6.unk2 = -0x1626;
        from2.unk6.unk4 = D_801B8C90.vz + D_801B8CB4 * 4421;
        to2.unk0.unk0 = D_801B8C90.vx - 0xCC;
        to2.unk0.unk2 = -0xD;
        to2.unk0.unk4 = D_801B8C90.vz + D_801B8CB4 * -2255;
        to2.unk6.unk0 = D_801B8C90.vx + 0x1B;
        to2.unk6.unk2 = -0x431;
        to2.unk6.unk4 = D_801B8C90.vz + D_801B8CB4 * 4566;
        func_801A6F64(&from2, &to2, (time << 12) / 39);
    }
    time = arg0->unkC - 119;
    if (time < 60) {
        weight = (time << 12) / 59;
        from3.unk0.unk0 = D_801B8C90.vx - 0xCC;
        from3.unk0.unk2 = -0xD;
        from3.unk0.unk4 = D_801B8C90.vz + D_801B8CB4 * -2255;
        from3.unk6.unk0 = D_801B8C90.vx + 0x1B;
        from3.unk6.unk2 = -0x431;
        from3.unk6.unk4 = D_801B8C90.vz + D_801B8CB4 * 4566;
        to3.unk0.unk0 = D_801B8C90.vx - 0xCD;
        to3.unk0.unk2 = -0xE;
        to3.unk0.unk4 = D_801B8C90.vz + D_801B8CB4 * -2256;
        to3.unk6.unk0 = D_801B8C90.vx + 0x22BE;
        to3.unk6.unk2 = -0x4C2;
        to3.unk6.unk4 = D_801B8C90.vz + D_801B8CB4 * -2368;
        func_801A6F64(&from3, &to3, weight);
    }
    if (arg0->unkC == 213) {
        D_800FA500 = D_800F02EA;
        D_800E3D78.vx = D_801B8C90.vx + 0x2BE;
        D_800E3D78.vy = 0x63;
        D_800E3D78.vz = D_801B8C90.vz + D_801B8CB4 * 459;
        D_800E3D70.vx = D_801B8C90.vx + 0x1AA2;
        D_800E3D70.vy = -0x1E22;
        D_800E3D70.vz = D_801B8C90.vz + D_801B8CB4 * 445;
        func_801A5548(360, (u8 *)&D_801B8CB8->unk241C[80], 1);
        func_801A5548(361, (u8 *)&D_801B8CB8->unk241C[80], 0);
    }
    func_801A5580();
    if (arg0->unkC == 252) {
        func_800C00D8(D_801B8C1C->anims->parts, D_801B8C1C->anims->unk010);
    }
    if (arg0->unkC < 262) {
        arg0->unkC++;
        return 0;
    }
    func_801A5850();
    D_801B8CAC = 0;
    D_801B8C24.unk4 = NULL;
    D_801B8C24.unk0 = NULL;
    D_800FA500 = D_800F02EA;
    return func_801A56B4(1) != 0 ? 2 : 0;
}

s32 func_801A7DB8(func_801A7DB8_arg0 *arg0) {
    func_801A6F64_arg0 bounds;
    SVECTOR pos;
    func_801A705C_arg0 *task;
    func_801A705C_target *target;
    s32 tasks;
    s32 i;
    s32 j;

    if (arg0->unkE) {
        D_801B8C14 = D_801B8CB8->unkAE9C[0];
        D_801B8C18 = D_801B8CB8->unkAE9C[1];
        arg0->unkE = 0;
    } else {
        D_801B8C14 = D_801B8CB8->unkAE9C[1];
        D_801B8C18 = D_801B8CB8->unkAE9C[2];
        arg0->unkE = 1;
    }
    D_801B8CAC = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_801A57DC();
            func_801A5A34();
            func_801A61BC();
            func_801A5440(&D_801B8CB8->unk678);
            func_800B2A00(&D_801B8C34, &D_801B8CB8->unk6C0, sizeof(D_801B8CB8->unk6C0), 1);
            func_800B2A00(&D_801B8C24, D_801B8CB8->unk0, sizeof(D_801B8CB8->unk0[0]), 6);
            task = func_800B2A84(&D_801B8C34, func_801A705C);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unk10 = startVibration(D_801A873C, 1, 0x80);
            bounds.unk0.unk0 = bounds.unk0.unk2 = bounds.unk0.unk4 = 0x7FFF;
            bounds.unk6.unk0 = bounds.unk6.unk2 = bounds.unk6.unk4 = -0x7FFF;
            task->unkE = D_801B8C1C->anims->unk010;
            for (i = 0; i < task->unkE; i++) {
                target = &task->unk14[i];
                target->unk0 = &D_800EF2D0[D_801B8C1C->anims->parts[i].half[0].unk0];
                target->unk4 = target->unk0->pos;
                target->unkC = D_801B8C84;
                func_800C6DEC(target->unk0, &pos);
                if (pos.vx < bounds.unk0.unk0) {
                    bounds.unk0.unk0 = pos.vx;
                }
                if (pos.vx > bounds.unk6.unk0) {
                    bounds.unk6.unk0 = pos.vx;
                }
                if (pos.vy < bounds.unk0.unk2) {
                    bounds.unk0.unk2 = pos.vy;
                }
                if (pos.vy > bounds.unk6.unk2) {
                    bounds.unk6.unk2 = pos.vy;
                }
                if (pos.vz < bounds.unk0.unk4) {
                    bounds.unk0.unk4 = pos.vz;
                }
                if (pos.vz > bounds.unk6.unk4) {
                    bounds.unk6.unk4 = pos.vz;
                }
                if (target->unk0 - D_800EF2D0 < 3) {
                    D_801B8CB4 = 1;
                } else {
                    D_801B8CB4 = -1;
                }
            }
            D_801B8C90.vx = (bounds.unk0.unk0 + bounds.unk6.unk0) / 2;
            D_801B8C90.vy = (bounds.unk0.unk2 + bounds.unk6.unk2) / 2;
            D_801B8C90.vz = (bounds.unk0.unk4 + bounds.unk6.unk4) / 2;
        }
    }
    if (arg0->unkF) {
        func_801A40F4(&D_800F02C8, &D_801B8CBC);
        tasks = func_800B2B68(&D_801B8C34);
        func_800B2B68(&D_801B8C24);
    }
    if (D_801B8CAC != D_801B8CB0) {
        func_800C6DB4(D_801B8CAC, 0);
        if (D_801B8CAC >= 0x1000) {
            for (j = 0; j < 4; j++) {
                D_800EF738[j].unk001_1 = 0;
            }
        } else if (D_801B8CB0 >= 0x1000) {
            for (j = 0; j < 4; j++) {
                D_800EF738[j].unk001_1 = 1;
            }
        }
        D_801B8CB0 = D_801B8CAC;
    }
    if (arg0->unkF && tasks == 0) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A82A8(EffectAnimSet *arg0) {
    func_801A7DB8_arg0 *task;

    func_800BB084(&D_801B8CFC);
    D_801B8CB8 = &D_801B8CFC;
    D_801B8C1C = arg0;
    D_801B8C20 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B8C44, &D_801B8C54, sizeof(D_801B8C54), 1);
    task = func_800B2A84(&D_801B8C44, func_801A7DB8);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    return &D_801B8C44;
}
