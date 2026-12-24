/**
 * @file effect_260_53B8.c
 * @brief Shockwave Pulsar (Quistis)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"
#include "effect.h"
#include "effect/lib/emit.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/effect_260_1EB4.h"
#include "effect/effect_260_40F4.h"
#include "effect/effect_260_53B8.h"
#include "battle/bc_object14.h"
#include "psxsdk/libc.h"

#define FUNC_801A5A60_GTE_FLAGS 0x60000

void func_801A53F0(s32 arg0);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ u32 unk14;
} func_801A64F4_work;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801BA920_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801BA920_Struct_Unk8 unk8[8];
} D_801BA920_Struct;

extern D_801BA920_Struct *D_801BA920;

// func_801A5ED8 reads the two counts of a BattleSpriteAnim as signed.
typedef struct {
    /** 0x00 */ u8 pad0[0x8];
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA[1];
} func_801A5ED8_anim;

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
} func_801A60B0_ret;

typedef struct {
    /** 0x00 */ BattleEffectSlot *unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801A7084_target;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ func_801A7084_target *unkC;
} func_801A6414_ret;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[54];
} func_801A691C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ func_801A7084_target *unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s32 unk14[64];
} func_801A6988_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ func_801A7084_target unk10[10];
    /** 0x178 */ EffectMesh unk178;
    /** 0x188 */ u8 pad188[0x10];
    /** 0x198 */ s32 unk198[1088];
} func_801A7084_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A6F8C_vec;

typedef struct {
    /** 0x0 */ func_801A6F8C_vec unk0;
    /** 0x6 */ func_801A6F8C_vec unk6;
} func_801A6F8C_arg0;

typedef struct {
    /** 0x0000 */ D_801BA920_Struct unk0;
    /** 0x0048 */ func_801A7084_arg0 unk48[1];
    /** 0x12E0 */ func_801A60B0_ret unk12E0[128];
    /** 0x1AE0 */ func_801A6414_ret unk1AE0[64];
    /** 0x1EE0 */ SVECTOR unk1EE0[80];
    /** 0x2160 */ func_801A6988_arg0 unk2160[12];
    /** 0x2E50 */ u8 unk2E50[0x8800];
    /** 0xB650 */ u8 unkB650[2][0x10000];
} D_801BA940_Struct;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ EffectPrimBuild unk20;
} func_801A62AC_work;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ VECTOR unk20;
    /** 0x30 */ func_800BB1B4_arg1 unk30;
} func_801A6724_work;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
} func_801A7E0C_arg0;

extern u8 D_801A852C[];
extern func_800B3B54_arg2 D_801A853C;
extern u8 D_801AA0B0[];
extern u8 D_801AA234[];
extern u8 D_801AA3F4[];
extern BattleSpriteAnim D_801AA608;
extern BattleSpriteAnim D_801AA7B4;
extern s32 D_801AA9C8[];
extern EffectPoseModel D_801AAAE0;
extern EffectPoseModel D_801AB578;
extern EffectPoseModel D_801AC758;
extern EffectPoseModel D_801AD818;
extern EffectPoseModel D_801B8030;
extern func_801A60B0_ret *D_801BA84C;
extern func_801A6414_ret *D_801BA850;
extern EffectAnimSet *D_801BA85C;
extern BattleEffectSlot *D_801BA860;
extern func_800B2A84_List D_801BA864;
extern func_800B2A84_List D_801BA874;
extern func_800B2A84_List D_801BA884;
extern func_801A7E0C_arg0 D_801BA894;
extern SVECTOR D_801BA8C4;
extern SVECTOR D_801BA8D0;
extern u8 D_801BA8D8[];
extern s32 D_801BA8EC;
extern s32 D_801BA8F0;
extern s32 D_801BA8F4;
extern s32 D_801BA8F8;
extern D_801BA940_Struct *D_801BA8FC;
extern s32 D_801BA924[];
extern D_801BA940_Struct D_801BA940;

POLY_F4 *func_801A589C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);
void func_801A64F4(BattleEffectSlot *arg0, s16 *arg1);
s32 func_801A7084(func_801A7084_arg0 *arg0);
s32 func_801A7E0C(func_801A7E0C_arg0 *arg0);

void func_801A54F8(void);
void func_801A5870(s32 arg0, s32 arg1);
void func_801A5958(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_801A6988(func_801A6988_arg0 *arg0);
s32 func_801A6C28(func_801A6988_arg0 *arg0);
void func_801A6F8C(func_801A6F8C_arg0 *arg0, func_801A6F8C_arg0 *arg1, s32 arg2);

void func_801A53B8(D_801BA920_Struct *arg0) {
    D_801BA920 = arg0;
    arg0->unk0 = 0;
    D_801BA920->unk1 = 0;
    D_801BA920->unk3 = D_801BA920->unk4 = 0;
    D_801BA920->unk2 = 1;
}

void func_801A53F0(s32 arg0) {
    D_801BA920_Struct_Unk8 *entry = &D_801BA920->unk8[D_801BA920->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801BA920->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801BA920->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801BA920->unk2);
        D_801BA920->unk1 = entry->unk0 - 3;
    } else {
        D_801BA920->unk1 = 0;
    }
    D_801BA920->unk4++;
    D_801BA920->unk0 = 0;
}

void func_801A54C0(s16 arg0, u8 *arg1, s16 arg2) {
    D_801BA920_Struct *list = D_801BA920;
    D_801BA920_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A54F8(void) {
    D_801BA920_Struct_Unk8 *entry;

    if (D_801BA920->unk0 != 0) {
        return;
    }
    if (D_801BA920->unk4 < D_801BA920->unk3) {
        entry = &D_801BA920->unk8[D_801BA920->unk4];
        if (D_801BA920->unk1 != 0) {
            D_801BA920->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A53F0);
            D_801BA920->unk0 = 1;
        }
    } else if (D_801BA920->unk1 != 0) {
        D_801BA920->unk1--;
    }
}

s32 func_801A55A4(void) {
    if (D_801BA920->unk3 != D_801BA920->unk4 || D_801BA920->unk0 != 0 || D_801BA920->unk2 == 0 || D_801BA920->unk1 != 0) {
        func_801A54F8();
        return 1;
    }
    D_801BA920->unk3 = D_801BA920->unk4 = 0;
    D_801BA920->unk2 = 1;
    return 0;
}

static s32 func_801A562C(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801BA920->unk4 && D_801BA920->unk2 != 0 && D_801BA920->unk1 == 0) || arg0 + 1 < D_801BA920->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A54F8();
    }
    return ready;
}

static s32 func_801A56C0(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801BA920->unk4 && D_801BA920->unk2 != 0 && D_801BA920->unk1 == 0) || arg0 + 1 < D_801BA920->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A54F8();
    }
    return ready;
}

void func_801A5754(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801BA924[i] = D_800EF2D0[i].flags;
    }
}

void func_801A578C(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A57C8(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801BA924[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

void func_801A5820(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800EF738[i].unk001_0) {
            *(s32 *)&D_800EF738[i].r = arg1;
            D_800EF738[i].level = arg0;
        }
    }
}

#ifdef NON_MATCHING
void func_801A5870(s32 arg0, s32 arg1) {
    if (D_800EF738[3].unk001_0) {
        *(s32 *)&D_800EF738[3].r = arg1;
        D_800EF738[3].level = arg0;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5870);
#endif

POLY_F4 *func_801A589C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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
void func_801A5958(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    // The match needs one local for the end of the hold and the weight.
    s32 weight;

    if (arg0 < arg4) {
        weight = ((arg0 + 1) << 12) / arg4;
        D_801BA854 = func_801A589C(arg1, arg2, arg3, weight, D_801BA854);
    } else {
        weight = arg5 + arg4;
        if (arg0 < weight) {
            D_801BA854 = func_801A589C(arg1, arg2, arg3, ONE, D_801BA854);
        } else {
            weight = ONE - ((arg0 - (weight - 1)) << 12) / arg6;
            D_801BA854 = func_801A589C(arg1, arg2, arg3, weight, D_801BA854);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A5958);
#endif

void func_801A5A28(void) {
    func_801A60B0_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 128, entry = D_801BA8FC->unk12E0; i != 0; i--, entry++) {
        entry->unkF = 0;
    }
    D_801BA84C = D_801BA8FC->unk12E0;
}

void *func_801A5A60(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_801A5A60_GTE_FLAGS)) {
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

void func_801A5ED8(void) {
    BattleSpritePrim *work;
    func_801A60B0_ret *entry;
    func_801A5ED8_anim *anim;
    s32 *word;
    s32 offset;
    s32 frame;
    s32 i;
    s32 j;

    work = func_800B3698(sizeof(BattleSpritePrim));
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    entry = D_801BA8FC->unk12E0;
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
            anim = (func_801A5ED8_anim *)entry->unk0;
            work->anim = (BattleSpriteAnim *)anim;
            frame = (entry->unkF - 1) % anim->unk8 + 1;
            // The match needs a byte offset added to the address as a number.
            offset = (anim->unk8 - frame) * sizeof(s16);
            work->sprites = (BattleSprite *)((u8 *)anim + ((func_801A5ED8_anim *)((intrptr_t)anim + offset))->unkA[0]);
            work->spriteCount = *(s32 *)work->sprites;
            if (work->spriteCount < 0) {
                work->spriteCount &= 0x7FFFFFFF;
                work->flags |= BATTLE_SPRITE_FLAG_ADDITIVE;
            }
            work->sprites = (BattleSprite *)((s32 *)work->sprites + 1);
            D_801BA854 = func_801A5A60(work, D_800FA5E8->ot, 0, D_801BA854);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

func_801A60B0_ret *func_801A60B0(void) {
    func_801A60B0_ret *entry = D_801BA84C;
    s32 i;

    if (entry->unkF == 0) {
found:
        if (entry >= &D_801BA8FC->unk12E0[127]) {
            D_801BA84C = D_801BA8FC->unk12E0;
        } else {
            D_801BA84C = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 128, entry = D_801BA8FC->unk12E0; i != 0; i--, entry++) {
        if (entry->unkF == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A6130(void) {
    func_801A60B0_ret *entry = D_801BA8FC->unk12E0;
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

void func_801A61B0(void) {
    func_801A6414_ret *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 64, entry = D_801BA8FC->unk1AE0; i != 0; i--, entry++) {
        entry->unk0 = 0;
    }
    D_801BA850 = D_801BA8FC->unk1AE0;
}

void func_801A61E8(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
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

void func_801A62AC(void) {
    func_801A62AC_work *work;
    func_801A6414_ret *entry;
    s32 i;

    work = func_800B3698(sizeof(func_801A62AC_work));
    work->unk20.unk018 = -0x400;
    work->unk20.flags = EFFECT_EMIT_TWO_SIDED | EFFECT_EMIT_G_TWO_SIDED;
    entry = D_801BA8FC->unk1AE0;
    // The match needs the count to go down.
    for (i = 64; i != 0; entry++, i--) {
        if (entry->unk0 != 0) {
            func_801A61E8(0x800, entry->unk4, entry->unk6, &work->unk0);
            work->unk0.t[0] = entry->unkC->unk0->pos.vx;
            work->unk0.t[1] = entry->unkC->unk0->pos.vy + (entry->unkC->unk20 + entry->unkC->unk22) / 2 + entry->unk2;
            work->unk0.t[2] = entry->unkC->unk0->pos.vz;
            CompMatrix(&D_800F02C8, &work->unk0, &work->unk0);
            SetRotMatrix(&work->unk0);
            SetTransMatrix(&work->unk0);
            work->unk20.stream = D_801AA9C8;
            D_801BA854 = func_801A3C9C(&work->unk20, D_800FA5E8->ot, 2, D_801BA854);
        }
    }
    func_800B36B8(sizeof(func_801A62AC_work));
}

func_801A6414_ret *func_801A6414(void) {
    func_801A6414_ret *entry = D_801BA850;
    s32 i;

    if (entry->unk0 == 0) {
found:
        if (entry >= &D_801BA8FC->unk1AE0[63]) {
            D_801BA850 = D_801BA8FC->unk1AE0;
        } else {
            D_801BA850 = entry + 1;
        }
        return entry;
    }
    // The match needs the count to go down.
    for (i = 64, entry = D_801BA8FC->unk1AE0; i != 0; i--, entry++) {
        if (entry->unk0 == 0) {
            goto found;
        }
    }
    return NULL;
}

void func_801A6494(void) {
    func_801A6414_ret *entry = D_801BA8FC->unk1AE0;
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
void func_801A64F4(BattleEffectSlot *arg0, s16 *arg1) {
    func_801A64F4_work *work;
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

    arg0->mtx.t[1] = 0;
    func_800BD1B4(&arg0->unk060, &arg0->mtx);
    arg0->mtx.t[1] = arg0->pos.vy;
    work = func_800B3698(sizeof(func_801A64F4_work));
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
    func_800B36B8(sizeof(func_801A64F4_work));
    func_800BC420(&arg0->unk060);
}
#else
INCLUDE_ASM("asm/ovl/effect_260/nonmatchings/effect_260_53B8", func_801A64F4);
#endif

void func_801A6724(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2, s16 arg3) {
    struct EffectAttachment *attach;
    struct EffectAttachment *second;
    func_801A6724_work *work;

    work = func_800B3698(sizeof(func_801A6724_work));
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
    func_800B36B8(sizeof(func_801A6724_work));
}

s32 func_801A691C(func_801A691C_arg0 *arg0) {
    func_801A443C_arg2 req;

    req.unk0.vx = arg0->unkC.vx;
    req.unk0.vy = arg0->unkC.vy;
    req.unk0.vz = arg0->unkC.vz;
    req.unk10 = D_801BA8FC->unk1EE0;
    req.unk8 = D_801BA8D8;
    req.unkC = -0x80;
    return effectPoseWalk(arg0->unk14, func_801A443C, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

s32 func_801A6988(func_801A6988_arg0 *arg0) {
    func_801A443C_arg2 req;
    func_801A7084_target *target = arg0->unkC;
    BattleEffectSlot *slot = target->unk0;
    func_801A60B0_ret *entry;
    s32 time = arg0->unk10 * 4096 / 29;
    s32 index = slot - D_800EF2D0;
    s32 speed;
    s32 i;

    req.unk0.vx = slot->pos.vx;
    req.unk0.vz = slot->pos.vz;
    req.unk0.vy = slot->pos.vy + (target->unk20 + target->unk22) / 2;
    req.unk10 = D_801BA8FC->unk1EE0;
    req.unk8 = D_801BA8D8;
    req.unkC = -0x400;
    effectPoseWalk(arg0->unk14, func_801A443C, (EffectDrawRequest *)&req);
    if (arg0->unk10 == 5) {
        // The match needs the count to go down.
        for (i = 16; i != 0; i--) {
            entry = func_801A60B0();
            if (entry == NULL) {
                break;
            }
            speed = (rand() & 0xF) + 0x10;
            entry->unk4 = slot->pos.vx;
            entry->unk6 = slot->pos.vy;
            entry->unk8 = slot->pos.vz;
            entry->unkA = (rand() & 0x800) + 0x1770;
            entry->unkC = (rsin(i << 8) * speed) >> 11;
            entry->unkE = (rcos(i << 8) * speed) >> 11;
            entry->unkD = 0;
            entry->unk0 = &D_801AA608;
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
    slot->pos.vy = time - (target->unk20 + target->unk22) / 2;
    arg0->unk10++;
    if (arg0->unk10 >= 30) {
        slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
        return 2;
    }
    return 0;
}

s32 func_801A6C28(func_801A6988_arg0 *arg0) {
    func_801A443C_arg2 req;
    SVECTOR origin;
    func_801A7084_target *target = arg0->unkC;
    BattleEffectSlot *slot = target->unk0;
    BattleEffectSlot *other;
    BattleEffectSlot *member;
    func_801A691C_arg0 *task;
    s32 size;
    s32 index;
    u32 time;

    if (arg0->unk10 < 13) {
        target->unk1C = 0x1000 - (0x1000 - target->unk18) * arg0->unk10 / 13;
    } else {
        target->unk1C = target->unk18;
    }
    req.unk0.vx = slot->pos.vx;
    req.unk0.vz = slot->pos.vz;
    req.unk0.vy = slot->pos.vy + (target->unk20 + target->unk22) / 2;
    req.unk10 = D_801BA8FC->unk1EE0;
    req.unk8 = D_801BA8D8;
    req.unkC = -0x400;
    effectPoseWalk(arg0->unk14, func_801A443C, (EffectDrawRequest *)&req);
    time = arg0->unk10 - 13;
    if (time < arg0->unk12) {
        index = slot - D_800EF2D0;
        size = (time << 12) / arg0->unk12;
        if (time == 0) {
            task = func_800B2A84(&D_801BA864, func_801A691C);
            task->unkC.vx = slot->pos.vx;
            task->unkC.vz = slot->pos.vz;
            task->unkC.vy = 0;
            effectPoseInit(&D_801AAAE0, task->unk14, sizeof(task->unk14));
        }
        if (index & 1) {
            target->unkC.vx += size / 8;
            target->unkC.vy += size / 8;
        } else {
            target->unkC.vx -= size / 8;
            target->unkC.vy -= size / 8;
        }
        size = (size * size) >> 12;
        slot->pos.vy = target->unk4.vy + size * -0x4000 / 0x2000 - (target->unk20 + target->unk22) * size / 0x2000;
    } else if (time < 200) {
        if (time == arg0->unk12) {
            slot->pos.vy = -0x3000 - (target->unk20 + target->unk22) / 2;
        }
        slot->pos.vy -= 0x100;
    }
    origin.vx = origin.vz = 0;
    origin.vy = (target->unk20 + target->unk22) >> 1;
    if (target->unk14 != 0) {
        other = slot;
        do {
            if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                func_801A6724(other, &target->unkC, &origin, target->unk1C);
            }
            other = other->unk08C;
        } while (other != slot && other != NULL);
        member = slot;
        do {
            if (member->flags & BATTLE_SLOT_FLAG_UNK02) {
                member->flags |= BATTLE_SLOT_FLAG_UNK04;
            }
            member = member->unk08C;
        } while (member != slot && member != NULL);
    } else {
        func_801A6724(slot, &target->unkC, &origin, target->unk1C);
        slot->flags |= BATTLE_SLOT_FLAG_UNK04;
    }
    arg0->unk10++;
    return 0;
}

void func_801A6F8C(func_801A6F8C_arg0 *arg0, func_801A6F8C_arg0 *arg1, s32 arg2) {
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

s32 func_801A7084(func_801A7084_arg0 *arg0) {
    func_801A443C_arg2 req;
    SVECTOR origin;
    func_801A6F8C_arg0 from1;
    func_801A6F8C_arg0 to1;
    func_801A6F8C_arg0 from2;
    func_801A6F8C_arg0 to2;
    func_801A6F8C_arg0 from3;
    func_801A6F8C_arg0 to3;
    u32 time;
    u32 weight;
    s32 depth;
    s32 offset;

    if (arg0->unkC < 50) {
        D_801BA8EC = arg0->unkC * 4096 / 50;
    } else if (arg0->unkC >= 250) {
        D_801BA8EC = (262 - arg0->unkC) * 2300 / 12;
    } else {
        D_801BA8EC = 0x1000;
    }
    if (arg0->unkC < 12) {
        D_801BA8F4 = arg0->unkC * 2300 / 12;
    } else if (arg0->unkC >= 250) {
        D_801BA8F4 = (262 - arg0->unkC) * 2300 / 12;
    } else {
        D_801BA8F4 = 2300;
    }
    time = arg0->unkC - 50;
    if (time < 30) {
        if (time == 0) {
            effectPoseInit(&D_801B8030, arg0->unk198, 0x218);
        }
        req.unk0.vx = D_801BA8D0.vx;
        req.unk0.vz = D_801BA8D0.vz;
        req.unk0.vy = -0x4000;
        req.unk10 = D_801BA8FC->unk1EE0;
        req.unk8 = D_801BA8D8;
        req.unkC = -0x80;
        effectPoseWalk(arg0->unk198, func_801A443C, (EffectDrawRequest *)&req);
    }
    time = arg0->unkC - 80;
    if (time < 182) {
        if ((u32)(arg0->unkC - 206) < 8) {
            func_801A5958(arg0->unkC - 206, 255, 255, 255, 7, 1, 0);
        }
        if (time == 0) {
            func_801A7084_target *target;
            func_801A6988_arg0 *task;
            s32 i;

            func_800B2A00(&D_801BA864, D_801BA8FC->unk2160, sizeof(D_801BA8FC->unk2160[0]), 12);
            func_801A578C();
            effectPoseInit(&D_801AD818, arg0->unk198, sizeof(arg0->unk198));
            for (i = 0; i < arg0->unkE; i++) {
                task = func_800B2A84(&D_801BA864, func_801A6988);
                target = &arg0->unk10[i];
                target->unk0->mtx.t[1] = target->unk0->pos.vy = 0x1000;
                if ((target->unk0 - D_800EF2D0) & 1) {
                    target->unkC.vx = target->unkC.vy = -0x1DF5;
                } else {
                    target->unkC.vx = target->unkC.vy = 0x1DF5;
                }
                target->unkC.vz = 0;
                task->unk10 = 0;
                effectPoseInit(&D_801AC758, task->unk14, 0xBC);
                task->unkC = target;
            }
        }
        if (time - 13 < 28) {
            func_801A60B0_ret *entry;
            s32 angle;
            s32 i;

            // The match needs the count to go down.
            for (i = 4; i != 0; i--) {
                entry = func_801A60B0();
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
                entry->unk4 = D_801BA8D0.vx + (rsin(angle) >> 3);
                entry->unk8 = D_801BA8D0.vz + (rcos(angle) >> 3) + 0x800;
                entry->unkA = 0x200;
                rand();
                entry->unkC = entry->unkE = 0;
                entry->unk0 = &D_801AA7B4;
                entry->unkF = 0x50;
            }
        } else if (time - 115 < 16) {
            func_801A7084_target *target;
            func_801A6414_ret *spark;
            s32 speed;
            s32 i;
            s32 j;

            for (i = 0; i < arg0->unkE; i++) {
                target = &arg0->unk10[i];
                speed = 0x800;
                // The match needs the count to go down.
                for (j = 2; j != 0; j--) {
                    spark = func_801A6414();
                    if (spark == NULL) {
                        break;
                    }
                    spark->unk0 = 6;
                    spark->unk2 = rand() / 32 - 0x200;
                    spark->unk6 = speed + speed * rand() / 0x10000;
                    spark->unk4 = spark->unk6 >> 1;
                    spark->unk8 = spark->unk4 >> 4;
                    spark->unkA = spark->unk4 >> 2;
                    spark->unkC = target;
                }
            }
        }
        if (time >= 134) {
            s32 step = time - 134;

            if (time == 134) {
                func_801A7084_target *target;
                BattleEffectSlot *slot;
                s32 i;

                for (i = 0; i < arg0->unkE; i++) {
                    target = &arg0->unk10[i];
                    if (target->unk14 != 0) {
                        slot = target->unk0;
                        do {
                            if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                                slot->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
                            }
                            slot = slot->unk08C;
                        } while (slot != target->unk0 && slot != NULL);
                    } else {
                        target->unk0->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
                    }
                    target->unk0->pos = target->unk4;
                }
                func_801A57C8();
            }
            if (D_801BA8EC >= 2300) {
                if (step < 32) {
                    D_801BA8EC = 0x1000 - step * 1796 / 32;
                } else {
                    D_801BA8EC = 2300;
                }
            }
            if (D_801BA8F4 >= 2300) {
                if (step < 32) {
                    D_801BA8F4 = 0x1000 - step * 1796 / 32;
                }
            }
            depth = -0x1000;
            offset = 0;
        } else {
            func_801A7084_target *target;
            BattleEffectSlot *slot;
            BattleEffectSlot *member;
            s32 i;

            D_801BA8F4 = 0x1000;
            D_801BA8EC = 0x1000;
            depth = 0x800;
            offset = 0x800;
            origin.vx = origin.vz = 0;
            for (i = 0; i < arg0->unkE; i++) {
                target = &arg0->unk10[i];
                origin.vy = (target->unk20 + target->unk22) >> 1;
                if (target->unk14 != 0) {
                    slot = target->unk0;
                    do {
                        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
                            func_801A6724(slot, &target->unkC, &origin, target->unk1C);
                        }
                        slot = slot->unk08C;
                    } while (slot != target->unk0 && slot != NULL);
                    member = target->unk0;
                    do {
                        if (member->flags & BATTLE_SLOT_FLAG_UNK02) {
                            member->flags |= BATTLE_SLOT_FLAG_UNK04;
                        }
                        member = member->unk08C;
                    } while (member != target->unk0 && member != NULL);
                } else {
                    func_801A6724(target->unk0, &target->unkC, &origin, target->unk1C);
                    target->unk0->flags |= BATTLE_SLOT_FLAG_UNK04;
                }
            }
        }
        req.unk0.vx = D_801BA8D0.vx;
        req.unk0.vz = D_801BA8D0.vz + offset;
        req.unk0.vy = 0;
        req.unk10 = D_801BA8FC->unk1EE0;
        req.unk8 = D_801A852C;
        req.unkC = depth;
        effectPoseWalk(arg0->unk198, func_801A443C, (EffectDrawRequest *)&req);
    }
    func_801A5ED8();
    if (arg0->unkC < 213) {
        func_801A62AC();
    }
    func_801A6130();
    func_801A6494();
    if (arg0->unkC == 0) {
        func_800C4764(D_801AA0B0, 0, 0x80);
    } else if (arg0->unkC == 80) {
        func_800C4764(D_801AA234, 0, 0x80);
    } else if (arg0->unkC == 170) {
        func_800C4764(D_801AA3F4, 0, 0x80);
    }
    time = arg0->unkC - 1;
    if (time < 32 && (time & 7) == 0) {
        func_801A7084_target *target;
        func_801A6988_arg0 *task;
        s32 index = time >> 3;

        if (index < arg0->unkE) {
            target = &arg0->unk10[index];
            task = func_800B2A84(&D_801BA864, func_801A6C28);
            func_801A64F4(target->unk0, &target->unk20);
            target->unk0->flags |= BATTLE_SLOT_FLAG_UNK08;
            task->unk10 = 0;
            task->unk12 = 50 - time;
            effectPoseInit(&D_801AB578, task->unk14, sizeof(task->unk14));
            task->unkC = target;
        }
    }
    if (arg0->unkC == 0) {
        func_800BD594();
        D_800FA500 = 0x120;
        D_800F02A0 = 0;
        D_800E3D78.vy = -0x889;
        D_800E3D70.vy = -0x1242;
        D_800E3D78.vx = D_801BA8D0.vx - 0x13E;
        D_800E3D78.vz = D_801BA8D0.vz + 0x139;
        D_800E3D70.vx = D_801BA8D0.vx + 0x99F;
        D_800E3D70.vz = D_801BA8D0.vz - 0x1641;
    }
    time = arg0->unkC - 20;
    if (time < 39) {
        weight = (time << 12) / 38 >> 2;
        from1.unk0.unk2 = -0x889;
        from1.unk6.unk2 = -0x1242;
        to1.unk0.unk2 = -0x20C1;
        to1.unk6.unk2 = 0x6CD;
        from1.unk0.unk0 = D_801BA8D0.vx - 0x13E;
        from1.unk0.unk4 = D_801BA8D0.vz + 0x139;
        from1.unk6.unk0 = D_801BA8D0.vx + 0x99F;
        from1.unk6.unk4 = D_801BA8D0.vz - 0x1641;
        to1.unk0.unk0 = D_801BA8D0.vx - 0x66;
        to1.unk0.unk4 = D_801BA8D0.vz - 0x986;
        to1.unk6.unk0 = D_801BA8D0.vx + 0x1A2;
        to1.unk6.unk4 = D_801BA8D0.vz - 0x1F40;
        func_801A6F8C(&from1, &to1, 0x1000 - rcos(weight));
    }
    if (arg0->unkC == 59) {
        D_800E3D78.vy = -0x403D;
        D_800E3D70.vy = -0x3549;
        D_800E3D78.vx = D_801BA8D0.vx - 0x16D;
        D_800E3D78.vz = D_801BA8D0.vz - 0x21A;
        D_800E3D70.vx = D_801BA8D0.vx - 0x169;
        D_800E3D70.vz = D_801BA8D0.vz - 0x2070;
    }
    time = arg0->unkC - 79;
    if (time < 40) {
        D_800FA500 = 200;
        from2.unk0.unk2 = 0xBB7;
        from2.unk6.unk2 = -0x1626;
        to2.unk0.unk2 = -0xD;
        to2.unk6.unk2 = -0x431;
        from2.unk0.unk0 = D_801BA8D0.vx - 0x1D;
        from2.unk0.unk4 = D_801BA8D0.vz + 0x123;
        from2.unk6.unk0 = D_801BA8D0.vx - 0x18D5;
        from2.unk6.unk4 = D_801BA8D0.vz - 0x1145;
        to2.unk0.unk0 = D_801BA8D0.vx - 0xCC;
        to2.unk0.unk4 = D_801BA8D0.vz + 0x8CF;
        to2.unk6.unk0 = D_801BA8D0.vx + 0x1B;
        to2.unk6.unk4 = D_801BA8D0.vz - 0x11D6;
        func_801A6F8C(&from2, &to2, (time << 12) / 39);
    }
    time = arg0->unkC - 119;
    if (time < 60) {
        weight = (time << 12) / 59;
        from3.unk0.unk2 = -0xD;
        from3.unk6.unk2 = -0x431;
        to3.unk0.unk2 = -0xE;
        to3.unk6.unk2 = -0x4C2;
        from3.unk0.unk0 = D_801BA8D0.vx - 0xCC;
        from3.unk0.unk4 = D_801BA8D0.vz + 0x8CF;
        from3.unk6.unk0 = D_801BA8D0.vx + 0x1B;
        from3.unk6.unk4 = D_801BA8D0.vz - 0x11D6;
        to3.unk0.unk0 = D_801BA8D0.vx - 0xCD;
        to3.unk0.unk4 = D_801BA8D0.vz + 0x8D0;
        to3.unk6.unk0 = D_801BA8D0.vx + 0x22BE;
        to3.unk6.unk4 = D_801BA8D0.vz + 0x940;
        func_801A6F8C(&from3, &to3, weight);
    }
    if (arg0->unkC == 213) {
        D_800FA500 = 0x120;
        D_800E3D78.vy = 0x63;
        D_800E3D70.vy = -0x1FEB;
        D_800E3D78.vx = D_801BA8D0.vx + 0x2BE;
        D_800E3D78.vz = D_801BA8D0.vz - 0x1CB;
        D_800E3D70.vx = D_801BA8D0.vx + 0x1167;
        D_800E3D70.vz = D_801BA8D0.vz + 0x206D;
        func_801A54C0(0x168, D_801BA8FC->unk2E50, 1);
        func_801A54C0(0x169, D_801BA8FC->unk2E50, 0);
    }
    func_801A54F8();
    if (arg0->unkC == 252) {
        func_800C00D8(D_801BA85C->anims->parts, D_801BA85C->anims->unk010);
    }
    if (arg0->unkC < 262) {
        arg0->unkC++;
        return 0;
    }
    func_801A57C8();
    D_800E3D78 = D_800E3D88;
    D_800E3D70 = D_800E3D80;
    D_801BA8F4 = 0;
    D_801BA8EC = 0;
    D_801BA864.unk0 = D_801BA864.unk4 = NULL;
    D_800FA500 = D_800F02EA;
    return func_801A562C(1) != 0 ? 2 : 0;
}

s32 func_801A7E0C(func_801A7E0C_arg0 *arg0) {
    func_801A6F8C_arg0 bounds;
    SVECTOR pos;
    func_801A7084_arg0 *task;
    func_801A7084_target *target;
    func_801A7084_target *holder;
    func_801A7084_target *member;
    BattleEffectSlot *other;
    s32 tasks;
    s32 i;
    s32 j;
    s32 k;

    if (arg0->unkE) {
        D_801BA854 = D_801BA8FC->unkB650[0];
        D_801BA858 = D_801BA8FC->unkB650[1];
        arg0->unkE = 0;
    } else {
        D_801BA854 = D_801BA8FC->unkB650[1];
        D_801BA858 = D_801BA8FC->unkB650[2];
        arg0->unkE = 1;
    }
    D_801BA8EC = 0;
    D_801BA8F4 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_801A5754();
            func_801A5A28();
            func_801A61B0();
            func_801A53B8(&D_801BA8FC->unk0);
            func_800B2A00(&D_801BA874, D_801BA8FC->unk48, sizeof(D_801BA8FC->unk48[0]), 1);
            func_800B2A00(&D_801BA864, D_801BA8FC->unk2160, sizeof(D_801BA8FC->unk2160[0]), 12);
            task = func_800B2A84(&D_801BA874, func_801A7084);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            func_800B3B54(D_801BA860, &task->unk178, &D_801A853C);
            func_800C2AB0(D_801BA860, 1);
            bounds.unk0.unk0 = bounds.unk0.unk2 = bounds.unk0.unk4 = 0x7FFF;
            bounds.unk6.unk0 = bounds.unk6.unk2 = bounds.unk6.unk4 = -0x7FFF;
            task->unkE = D_801BA85C->anims->unk010;
            if (g_battleConfig.battleSceneId == 0x31C) {
                task->unkE = 1;
            }
            for (i = 0; i < task->unkE; i++) {
                target = &task->unk10[i];
                target->unk0 = &D_800EF2D0[D_801BA85C->anims->parts[i].half[0].unk0];
                target->unk4 = target->unk0->pos;
                target->unkC = D_801BA8C4;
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
                target->unk18 = 0x800000 / (target->unk0->unk026 + 0x200);
            }
            for (i = 0; i < task->unkE; i++) {
                holder = &task->unk10[i];
                other = holder->unk0;
                holder->unk14 = 0;
                other = other->unk08C;
                // The match needs the end of the list tested inside the loop, and the jump out of both loops.
                if (other != NULL) {
                    while (other != holder->unk0) {
                        if (other == NULL) {
                            break;
                        }
                        if (other->flags & BATTLE_SLOT_FLAG_UNK02) {
                            for (j = 0; j < task->unkE; j++) {
                                member = &task->unk10[j];
                                if (member->unk0 == other) {
                                    goto next;
                                }
                            }
                        }
                        other = other->unk08C;
                    }
                }
                holder->unk14 = 1;
            next:;
            }
            D_801BA8D0.vx = (bounds.unk0.unk0 + bounds.unk6.unk0) / 2;
            D_801BA8D0.vy = (bounds.unk0.unk2 + bounds.unk6.unk2) / 2;
            D_801BA8D0.vz = (bounds.unk0.unk4 + bounds.unk6.unk4) / 2;
        }
    }
    if (arg0->unkF) {
        func_801A40F4(&D_800F02C8, &D_801BA900);
        tasks = func_800B2B68(&D_801BA874);
        func_800B2B68(&D_801BA864);
    }
    if (D_801BA8EC != D_801BA8F0) {
        func_801A5820(D_801BA8EC, 0);
        if (D_801BA8EC >= 0x1000) {
            for (k = 0; k < 3; k++) {
                D_800EF738[k].unk001_1 = 0;
            }
        } else if (D_801BA8F0 >= 0x1000) {
            for (k = 0; k < 3; k++) {
                D_800EF738[k].unk001_1 = 1;
            }
        }
        D_801BA8F0 = D_801BA8EC;
    }
    if (D_801BA8F4 != D_801BA8F8) {
        func_801A5870(D_801BA8F4, 0);
        if (D_801BA8F4 >= 0x1000) {
            D_800EF738[3].unk001_1 = 0;
        } else if (D_801BA8F8 >= 0x1000) {
            D_800EF738[3].unk001_1 = 1;
        }
        D_801BA8F8 = D_801BA8F4;
    }
    if (arg0->unkF && tasks == 0) {
        func_800C6DB4(0, 0);
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A8468(EffectAnimSet *arg0) {
    func_801A7E0C_arg0 *task;

    func_800BB084(&D_801BA940);
    D_801BA8FC = &D_801BA940;
    D_801BA85C = arg0;
    D_801BA860 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801BA884, &D_801BA894, sizeof(D_801BA894), 1);
    task = func_800B2A84(&D_801BA884, func_801A7E0C);
    effectFillWords((s32 *)&task->unkC, 0, 1); // clears unkC to unkF as one word
    return &D_801BA884;
}
