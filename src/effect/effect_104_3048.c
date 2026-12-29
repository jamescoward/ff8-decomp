/**
 * @file effect_104_3048.c
 * @brief Blizzaga
 */
#include "common.h"
#include "effect/effect_104_3048.h"
#include "effect/effect_104.h"
#include "effect/lib/fill.h"
#include "battle/bc_object10.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"

// Takes the step of arg0's last point off one byte of a colour and says when it isn't dark yet.
#define FUNC_801A3F48_FADE(c)          \
    value = (c) - arg0->unk20[2].pad; \
    if (value <= 0) {                 \
        (c) = 0;                      \
    } else {                          \
        (c) = value;                  \
        done = 0;                     \
    }

#define FUNC_801A45A0_SHARD_COUNT 320

// One slice of a ribbon: its two edges, where they are on the screen, and its brightness.
typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 unk14; // stored as a word
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C; // stored as a word
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 unk20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 pad23;
} func_801A3630_node;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20[3];
} func_801A45A0_shard;

typedef struct {
    /** 0x0000 */ func_800B2A84_Node node;
    /** 0x000C */ s16 unkC;
    /** 0x000E */ s16 unkE;
    /** 0x0010 */ s16 unk10;
    /** 0x0012 */ s16 unk12;
    /** 0x0014 */ s16 unk14;
    /** 0x0016 */ s16 unk16;
    /** 0x0018 */ BattleEffectSlot *unk18;
    /** 0x001C */ s32 *unk1C;
    /** 0x0020 */ SVECTOR unk20;
    /** 0x0028 */ func_801A45A0_shard unk28[FUNC_801A45A0_SHARD_COUNT];
    /** 0x4628 */ SVECTOR unk4628[960];
} func_801A45A0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ MATRIX *unk28;
} func_801A320C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
} func_801A337C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ func_801A45A0_arg0 *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ SVECTOR unk24;
} func_801A34A0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ BattleEffectSlot *unk1C;
    /** 0x20 */ MATRIX unk20;
    /** 0x40 */ func_801A3630_node unk40[30];
} func_801A3BC4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s32 unk20;
    /** 0x24 */ func_801A45A0_arg0 *unk24;
    /** 0x28 */ BattleEffectSlot *unk28;
    /** 0x2C */ func_801A3630_node unk2C[30];
} func_801A42FC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A55C0_arg0;

// A textured triangle of the mesh stream, with its first two corners as one word.
typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
} func_801A0F04_rec;

typedef struct {
    /** 0x00000 */ func_801A45A0_arg0 unk0[2];
    /** 0x0C850 */ func_801A3BC4_arg0 unkC850[6];
    /** 0x0E320 */ func_801A42FC_arg0 unkE320[4];
    /** 0x0F4B0 */ func_801A320C_arg0 unkF4B0[96];
    /** 0x10530 */ func_801A337C_arg0 unk10530[64];
    /** 0x10F30 */ func_801A34A0_arg0 unk10F30[96];
    /** 0x11FB0 */ s32 unk11FB0[3][2250];
    /** 0x18928 */ u8 unk18928[2][0x10000];
} D_801ACF1C_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_801A3160_arg1;

extern BattleSpriteAnim D_801A5BAC;
extern BattleSpriteAnim D_801A5CBC;
extern s32 D_801A5E34[];
extern s32 D_801A86EC[];
extern s32 D_801A86F4[];
extern s32 D_801A8C7C[];
extern s32 D_801AA5A4[];
extern s32 D_801AB9AC[];
extern u8 D_801AC094[];
extern u8 D_801ACCC4[];
extern func_800B2A84_List D_801ACEAC;
extern func_800B2A84_List D_801ACEBC;
extern func_800B2A84_List D_801ACECC;
extern func_800B2A84_List D_801ACEDC;
extern func_800B2A84_List D_801ACEEC;
extern func_800B2A84_List D_801ACEFC;
extern func_800B2A84_List D_801ACF0C;
extern D_801ACF1C_Struct D_801ACF1C;
extern MATRIX D_801E5844;
extern func_801A3160_arg1 *D_801E5864[];
extern s32 D_801E586C;
extern s16 D_801E5870;
extern s16 D_801E5872;
extern EffectAnimSet *D_801E5874;
extern BattleEffectSlot *D_801E5878;
extern func_801A55C0_arg0 D_801E587C;
extern u8 *D_801E5890;
extern D_801ACF1C_Struct *D_801E5894;

void func_801A3048(s16 arg0, MATRIX *arg1, s16 arg2, s16 arg3);
void func_801A3160(func_801A0160_arg0 *arg0, func_801A3160_arg1 *arg1, func_801A3160_arg1 *arg2, s32 arg3);
s32 func_801A320C(func_801A320C_arg0 *arg0);
s32 func_801A337C(func_801A337C_arg0 *arg0);
s32 func_801A34A0(func_801A34A0_arg0 *arg0);
s32 func_801A3630(s32 arg0, s32 arg1, func_801A3630_node *arg2, SVECTOR *arg3, SVECTOR *arg4, s32 arg5, s32 arg6, s32 arg7);
void func_801A3AE4(SVECTOR *arg0, MATRIX *arg1);
s32 func_801A3EC8(CVECTOR *arg0, CVECTOR *arg1);
s32 func_801A3BC4(func_801A3BC4_arg0 *arg0);
s32 func_801A42FC(func_801A42FC_arg0 *arg0);
s32 func_801A45A0(func_801A45A0_arg0 *arg0);
s32 func_801A55C0(func_801A55C0_arg0 *arg0);

void func_801A3048(s16 arg0, MATRIX *arg1, s16 arg2, s16 arg3) {
    s32 sin;
    s32 cos;
    s16 scaled;

    sin = rsin(arg0);
    scaled = (sin * arg2) >> 12;
    cos = rcos(arg0);
    arg1->m[0][2] = scaled;
    arg1->m[0][0] = (cos * arg2) >> 12;
    arg1->m[0][1] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = arg3;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -scaled;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = (cos * arg2) >> 12;
}

static void func_801A30EC(s16 arg0, MATRIX *arg1) {
    s16 sin;
    s16 cos;

    sin = rsin(arg0);
    cos = rcos(arg0);
    arg1->m[0][0] = cos;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = sin;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = ONE;
    arg1->m[1][2] = 0;
    arg1->m[2][0] = -sin;
    arg1->m[2][1] = 0;
    arg1->m[2][2] = cos;
}

void func_801A3160(func_801A0160_arg0 *arg0, func_801A3160_arg1 *arg1, func_801A3160_arg1 *arg2, s32 arg3) {
    SVECTOR *out = (SVECTOR *)arg0->unk8; // the triangle indices count words, so the field can't be an SVECTOR pointer
    s32 count = arg0->unk0[1];
    s32 weight = ONE - arg3;
    SVECTOR *a = arg1->unk8;
    SVECTOR *b = arg2->unk8;

    // The compiled code only matches when the loop counts down.
    while (--count != -1) {
        gte_lddp(weight);
        gte_ldsv(a);
        gte_gpf1();
        gte_lddp(arg3);
        gte_ldsv(b);
        gte_gpl1();
        gte_stsv(out);
        out++;
        a++;
        b++;
    }
}

s32 func_801A320C(func_801A320C_arg0 *arg0) {
    BattleSpritePrim *prim;
    s32 result;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    SetRotMatrix(arg0->unk28);
    SetTransMatrix(arg0->unk28);
    gte_ldv0(&arg0->unk10);
    gte_rt();
    gte_stlvnl(D_801E5844.t);
    SetRotMatrix(&D_801E5844);
    SetTransMatrix(&D_801E5844);
    prim->anim = &D_801A5BAC;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801E5890 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E5890);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk18.vx += arg0->unk20.vx;
    arg0->unk18.vy += arg0->unk20.vy;
    arg0->unk18.vz += arg0->unk20.vz;
    arg0->unkC++;
    result = arg0->unkC > 9 ? 2 : 0;
    arg0->unk10.vx += arg0->unk18.vx >> 4;
    arg0->unk10.vy += arg0->unk18.vy >> 4;
    arg0->unk10.vz += arg0->unk18.vz >> 4;
    return result;
}

s32 func_801A337C(func_801A337C_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim->anim = &D_801A5BAC;
    prim->flags = 0;
    prim->frame = arg0->unkC;
    D_801E5890 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E5890);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        return 2;
    }
    arg0->unk18.vx += arg0->unk20.vx;
    arg0->unk18.vy += arg0->unk20.vy;
    arg0->unk18.vz += arg0->unk20.vz;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    return 0;
}

s32 func_801A34A0(func_801A34A0_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk14.pad >> 2));
    prim->anim = &D_801A5CBC;
    prim->flags = 0;
    prim->frame = arg0->unkC;
    D_801E5890 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E5890);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    if (arg0->unkC >= 14) {
        return 2;
    }
    if (arg0->unk24.pad == 0 && arg0->unk10->unkC >= 38) {
        arg0->unk24.pad = 1;
        arg0->unk24.vx = -rsin(arg0->unk10->unk10) >> 9;
        arg0->unk24.vz = rcos(arg0->unk10->unk10) >> 9;
        arg0->unk24.vy = -10;
    }
    arg0->unk1C.vx += arg0->unk24.vx;
    arg0->unk1C.vy += arg0->unk24.vy;
    arg0->unk1C.vz += arg0->unk24.vz;
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return 0;
}

s32 func_801A3630(s32 arg0, s32 arg1, func_801A3630_node *arg2, SVECTOR *arg3, SVECTOR *arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 i;

    if (arg1 < arg0) {
        // The nodes are copied word by word, last word first, because a struct copy doesn't match.
        // The loop has to count down for the match too.
        s32 *dst = (s32 *)&arg2[arg1 + 1];
        s32 *src = (s32 *)&arg2[arg1];

        for (i = arg1 * (sizeof(func_801A3630_node) / sizeof(s32)) - 1; i != -1; i--) {
            dst--;
            src--;
            *dst = *src;
        }
        arg1++;
    }
    arg2->unk0 = *arg3;
    arg2->unk8 = *arg4;
    arg2->unk20 = arg5;
    arg2->unk21 = arg6;
    arg2->unk22 = arg7;
    return arg1;
}

void *func_801A36F4(s32 *arg0, func_801A3630_node *arg1, s32 arg2, u32 *arg3, s32 arg4, void *arg5) {
    POLY_GT4 *prim = arg5;
    func_801A3630_node *slice;
    func_801A3630_node *node;
    s32 count = *arg0;
    s32 i;
    u32 *ot;
    s32 unused[2]; // never used, but the stack frame only matches the original with it
    s32 clip0;
    s32 clip1;

    // The match needs all three loops to count down.
    i = count;
    slice = arg1;
    while (--i != -1) {
        s32 shade;
        s32 step = slice->unk21 + arg2;

        shade = slice->unk20;
        slice->unk21 = step;
        shade += (s8)step >> 3;
        if (shade < 0) {
            slice->unk20 = 0;
        } else {
            slice->unk20 = shade;
        }
        slice++;
    }
    if (count < 2) {
        goto done;
    }
    node = &arg1[count - 1];
    slice = &arg1[count - 2];
    if (node->unk20 == 0 && slice->unk20 == 0) {
        count--;
        if (count < 2) {
            goto done;
        }
    }
    i = count;
    node = arg1;
    while (--i != -1) {
        gte_ldv0(&node->unk0);
        gte_rtps();
        gte_stsxy(&node->unk10);
        gte_stszotz((s32 *)&node->unk14);
        gte_ldv0(&node->unk8);
        gte_rtps();
        gte_stsxy(&node->unk18);
        gte_stszotz((s32 *)&node->unk1C);
        node++;
    }
    arg4 += 2;
    i = count - 1;
    for (node = arg1; --i != -1; node++) {
        POLY_GT4 *poly;
        s32 left;
        s32 right;

        if (node[0].unk14 <= 0 || node[0].unk1C <= 0 || node[1].unk14 <= 0 || node[1].unk1C <= 0) {
            continue;
        }
        poly = prim;
        prim++;
        left = node[0].unk22;
        *(u32 *)&poly->u0 = left | 0x3E144000;
        *(u32 *)&poly->u1 = left | 0xB87F00;
        *(u32 *)&poly->x0 = node[0].unk10;
        *(u32 *)&poly->x1 = node[0].unk18;
        gte_ldsxy3(node[0].unk10, node[0].unk18, node[1].unk10);
        gte_nclip();
        gte_stopz(&clip0);
        gte_ldsxy3(node[0].unk18, node[1].unk18, node[1].unk10);
        gte_nclip();
        gte_stopz(&clip1);
        clip0 = clip0 > 0;
        clip1 = clip1 > 0;
        right = node[0].unk22 + 31;
        if (clip0 == clip1) {
            *(u32 *)&poly->x2 = node[1].unk10;
            *(u32 *)&poly->x3 = node[1].unk18;
            *(u32 *)&poly->u2 = right | 0x4000;
            *(u32 *)&poly->u3 = right | 0x7F00;
        } else {
            *(u32 *)&poly->x2 = node[1].unk18;
            *(u32 *)&poly->x3 = node[1].unk10;
            *(u32 *)&poly->u2 = right | 0x7F00;
            *(u32 *)&poly->u3 = right | 0x4000;
        }
        *(u32 *)&poly->r0 = *(u32 *)&poly->r1 = (node[0].unk20 << 16) | (node[0].unk20 << 8) | node[0].unk20;
        *(u32 *)&poly->r2 = *(u32 *)&poly->r3 = (node[1].unk20 << 16) | (node[1].unk20 << 8) | node[1].unk20;
        setPolyGT4(poly);
        setSemiTrans(poly, 1);
        ot = &arg3[(node[0].unk14 + node[0].unk1C + node[1].unk14 + node[1].unk1C) >> arg4];
        addPrim(ot, poly);
    }
done:
    *arg0 = count;
    return prim;
}

static void func_801A3A60(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->vx = (rcos(arg1) * arg3) >> 14;
    arg0->vy = (rsin(arg1) * arg3) >> 14;
    arg0->vz = (arg2 >> 2) - arg2;
}

void func_801A3AE4(SVECTOR *arg0, MATRIX *arg1) {
    func_801A320C_arg0 *node = func_800B2A84(&D_801ACEEC, func_801A320C);

    if (node != NULL) {
        effectFillWords((s32 *)&node->unkC, 0, (sizeof(func_801A320C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        node->unk10.vx = arg0->vx;
        node->unk10.vy = arg0->vy;
        node->unk10.vz = arg0->vz;
        node->unk18.vx = node->unk10.vx >> 4;
        node->unk18.vy = node->unk10.vy >> 4;
        node->unk18.vz = node->unk10.vz >> 4;
        node->unk20.vx = node->unk10.vx >> 8;
        node->unk20.vy = node->unk10.vy >> 8;
        node->unk20.vz = node->unk10.vz >> 8;
        node->unk28 = arg1;
    }
}

s32 func_801A3BC4(func_801A3BC4_arg0 *arg0) {
    SVECTOR near;
    SVECTOR far;
    SVECTOR pos;
    VECTOR dir;
    s32 height;
    s32 angle;
    s32 result;

    func_800B3960(arg0->unk1C, FUNC_800B3960_UNK_F1, 0, &pos);
    pos.vy = arg0->unk1C->unk024;
    SetRotMatrix(&D_800F02C8);
    SetTransMatrix(&D_800F02C8);
    gte_ldv0(&pos);
    gte_rt();
    gte_stlvnl(arg0->unk20.t);
    if (arg0->unkC < 21) {
        angle = ONE - (arg0->unkC << 12) / 20;
        height = (angle * arg0->unk20.t[2]) >> 12;
        angle += (rsin(angle >> 1) * arg0->unk16) >> 12;
        func_801A3A60(&near, arg0->unk10, height, angle);
        func_801A3A60(&far, arg0->unk10, height, angle * 4);
        arg0->unk10 += arg0->unk12;
        arg0->unk12 += arg0->unk14;
        arg0->unk18 = func_801A3630(30, arg0->unk18, arg0->unk40, &near, &far, 16, 96, (3 - (arg0->unkC & 3)) * 32);
        if (arg0->unk18 >= 5) {
            near = arg0->unk40[3].unk0;
            near.vx += (rand() - 0x4000) >> 6;
            near.vy += (rand() - 0x4000) >> 6;
            func_801A3AE4(&near, &arg0->unk20);
            far = arg0->unk40[3].unk8;
            far.vx += (rand() - 0x4000) >> 6;
            far.vy += (rand() - 0x4000) >> 6;
            func_801A3AE4(&far, &arg0->unk20);
        }
    }
    dir.vx = -arg0->unk20.t[0];
    dir.vy = -arg0->unk20.t[1];
    dir.vz = arg0->unk20.t[2];
    func_800B51F8(&dir, &arg0->unk20);
    SetRotMatrix(&arg0->unk20);
    SetTransMatrix(&arg0->unk20);
    D_801E5890 = func_801A36F4(&arg0->unk18, arg0->unk40, -8, D_800FA5E8->ot, 2, D_801E5890);
    arg0->unkC++;
    result = 0;
    if (arg0->unkC >= 9) {
        result = arg0->unk18 < 2 ? 2 : 0;
    }
    return result;
}

s32 func_801A3EC8(CVECTOR *arg0, CVECTOR *arg1) {
    s32 value;
    s32 done = 1;

    value = arg0->r - arg1->r;
    if (value <= 0) {
        arg0->r = 0;
    } else {
        arg0->r = value;
        done = 0;
    }
    value = arg0->g - arg1->g;
    if (value <= 0) {
        arg0->g = 0;
    } else {
        arg0->g = value;
        done = 0;
    }
    value = arg0->b - arg1->b;
    if (value <= 0) {
        arg0->b = 0;
    } else {
        arg0->b = value;
        done = 0;
    }
    return done;
}

void func_801A3F48(func_801A45A0_shard *arg0, SVECTOR *arg1, func_801A0160_rec *arg2) {
    MATRIX m;
    SVECTOR *vert;
    SVECTOR *corner;
    s32 i;

    // The match needs the loop to count down.
    for (i = FUNC_801A45A0_SHARD_COUNT; i != 0; arg0++, arg2++, i--) {
        if (arg0->unk0.pad != 0 && arg0->unk8.pad != 0) {
            s32 done = 1;
            s32 value;

            FUNC_801A3F48_FADE(arg2->unk0.r)
            FUNC_801A3F48_FADE(arg2->unk0.g)
            FUNC_801A3F48_FADE(arg2->unk0.b)
            FUNC_801A3F48_FADE(arg2->unk14.r)
            FUNC_801A3F48_FADE(arg2->unk14.g)
            FUNC_801A3F48_FADE(arg2->unk14.b)
            FUNC_801A3F48_FADE(arg2->unk18.r)
            FUNC_801A3F48_FADE(arg2->unk18.g)
            FUNC_801A3F48_FADE(arg2->unk18.b)
            if (done) {
                arg0->unk8.pad = 0;
            } else {
                arg0->unk8.vz += 8;
                arg0->unk0.vx += arg0->unk8.vx;
                arg0->unk0.vy += arg0->unk8.vy;
                arg0->unk0.vz += arg0->unk8.vz;
                arg0->unk10.vx += arg0->unk18.vx;
                arg0->unk10.vy += arg0->unk18.vy;
                arg0->unk10.vz += arg0->unk18.vz;
                RotMatrix(&arg0->unk10, &m);
                m.t[0] = arg0->unk0.vx;
                m.t[1] = arg0->unk0.vy;
                m.t[2] = arg0->unk0.vz;
                gte_SetRotMatrix(&m);
                gte_SetTransMatrix(&m);
                vert = &arg1[arg2->unk4 >> 1];
                corner = &arg0->unk20[0];
                gte_ldv0(corner);
                gte_rt();
                gte_stsv(vert);
                vert = &arg1[arg2->unk6 >> 1];
                corner = &arg0->unk20[1];
                gte_ldv0(corner);
                gte_rt();
                gte_stsv(vert);
                vert = &arg1[arg2->unk8 >> 1];
                gte_ldv0(&arg0->unk20[2]);
                gte_rt();
                gte_stsv(vert);
            }
        }
    }
}

s32 func_801A42FC(func_801A42FC_arg0 *arg0) {
    MATRIX m;
    SVECTOR top;
    SVECTOR bottom;
    SVECTOR pos;
    s32 height;
    s32 timer;
    s32 result;

    if (arg0->unkC < 21) {
        s32 part = (arg0->unkC << 12) / 20;

        top.vx = bottom.vx = rsin(arg0->unk10) >> 1;
        top.vz = bottom.vz = rcos(arg0->unk10) >> 1;
        height = -part >> 2;
        arg0->unk10 += arg0->unk12;
        bottom.vy = height;
        if (arg0->unkC < 8) {
            top.vy = height - (arg0->unkC * 75 >> 1) - 18;
        } else if (arg0->unkC >= 13) {
            top.vy = height - ((20 - arg0->unkC) * 75 >> 1) - 18;
        } else {
            top.vy = height - 300;
        }
        arg0->unk20 = func_801A3630(30, arg0->unk20, arg0->unk2C, &top, &bottom, 16, 88, (3 - (arg0->unkC & 3)) * 32);
    }
    func_801A3048(arg0->unk14, &m, arg0->unk18, (arg0->unk18 >> 2) + 3072);
    func_800B3960(arg0->unk28, FUNC_800B3960_UNK_F1, 0, &pos);
    m.t[0] = pos.vx;
    m.t[2] = pos.vz;
    m.t[1] = arg0->unk28->unk024;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    D_801E5890 = func_801A36F4(&arg0->unk20, arg0->unk2C, -4, D_800FA5E8->ot, 2, D_801E5890);
    arg0->unk14 += arg0->unk16;
    timer = arg0->unk24->unkC;
    if (timer >= 28) {
        if (timer == 28) {
            arg0->unk18 = ONE;
            arg0->unk1A = 500;
            arg0->unk1C = -32;
        }
        arg0->unk18 += arg0->unk1A;
        arg0->unk1A += arg0->unk1C;
        if (arg0->unk1A < 64) {
            arg0->unk1A = 64;
        }
    }
    arg0->unkC++;
    result = 0;
    if (arg0->unkC >= 9) {
        result = arg0->unk20 < 2 ? 2 : 0;
    }
    return result;
}

s32 func_801A45A0(func_801A45A0_arg0 *arg0) {
    MATRIX m;
    RECT band;
    MATRIX m2;
    MATRIX m3;
    SVECTOR sound;
    BattleEffectSlot *slot;
    func_801A0160_rec *recs;
    u32 time;
    s32 level;

    func_801A30EC(arg0->unk10, &m);
    m.t[0] = arg0->unk20.vx;
    m.t[1] = arg0->unk20.vy;
    m.t[2] = arg0->unk20.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    if (arg0->unkC < 4) {
        level = arg0->unkC << 8;
        if (D_801E586C < level) {
            D_801E586C = level;
        }
    } else if (arg0->unkC >= 95) {
        level = (98 - arg0->unkC) << 8;
        if (D_801E586C < level) {
            D_801E586C = level;
        }
    } else if (D_801E586C < 1024) {
        D_801E586C = 1024;
    }
    time = arg0->unkC - 8;
    if (time < 61) {
        s16 top;
        s16 bottom;

        arg0->unk18->flags |= BATTLE_SLOT_FLAG_UNK04;
        slot = arg0->unk18;
        do {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk18);
        if (time < 18) {
            if (!(time & 1)) {
                slot = arg0->unk18;
                do {
                    slot->flags |= BATTLE_SLOT_FLAG_UNK08;
                    slot = slot->unk08C;
                } while (slot != NULL && slot != arg0->unk18);
            }
            top = arg0->unk14 + (s32)((arg0->unk12 - arg0->unk14) * time) / 18;
            bottom = arg0->unk14;
        } else if (time >= 52) {
            if (!(time & 1)) {
                slot = arg0->unk18;
                do {
                    slot->flags |= BATTLE_SLOT_FLAG_UNK08;
                    slot = slot->unk08C;
                } while (slot != NULL && slot != arg0->unk18);
            }
            top = arg0->unk14 + (s32)((arg0->unk12 - arg0->unk14) * (61 - time)) / 9;
            bottom = arg0->unk14;
        } else {
            slot = arg0->unk18;
            do {
                slot->flags |= BATTLE_SLOT_FLAG_UNK08;
                slot = slot->unk08C;
            } while (slot != NULL && slot != arg0->unk18);
            top = arg0->unk12;
            bottom = arg0->unk14;
        }
        band.x = band.y = 0;
        band.w = 64;
        band.h = 256;
        func_801A2E1C(arg0->unk18, top, bottom, &arg0->unk12, &arg0->unk14, &band, 0xBA, 0x3D14);
    } else {
        arg0->unk18->flags &= ~BATTLE_SLOT_FLAG_UNK04;
        slot = arg0->unk18;
        do {
            slot->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            slot = slot->unk08C;
        } while (slot != NULL && slot != arg0->unk18);
    }
    time = arg0->unkC;
    if (time < 3) {
        func_801A3BC4_arg0 *trail = func_800B2A84(&D_801ACECC, func_801A3BC4);

        if (trail != NULL) {
            effectFillWords((s32 *)&trail->unkC, 0, (sizeof(func_801A3BC4_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            trail->unk1C = arg0->unk18;
            trail->unk12 = 256;
            trail->unk14 = -10;
            trail->unk16 = 2048;
            trail->unk10 = (time << 12) / 3;
        }
    }
    time = arg0->unkC;
    if (time < 2) {
        func_801A42FC_arg0 *trail = func_800B2A84(&D_801ACEDC, func_801A42FC);

        if (trail != NULL) {
            effectFillWords((s32 *)&trail->unkC, 0, (sizeof(func_801A42FC_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            trail->unk24 = arg0;
            trail->unk28 = arg0->unk18;
            trail->unk14 = trail->unk10 = time << 11;
            trail->unk18 = ONE;
            trail->unk12 = 192;
            trail->unk16 = 20;
            trail->unk1A = trail->unk1C = 0;
            if (time & 1) {
                trail->unk12 = -trail->unk12;
                trail->unk16 = -trail->unk16;
            }
        }
    }
    time = arg0->unkC - 28;
    if (time < 5) {
        func_801A0160_arg0 *mesh = func_800B3698(sizeof(func_801A0160_arg0));

        mesh->unk0 = arg0->unk1C;
        mesh->unk4 = D_801A8C7C;
        mesh->unk8 = (s32 *)arg0->unk4628;
        mesh->unk18 = FUNC_801A0160_FLAG_2000 | FUNC_801A0160_FLAG_4000 | FUNC_801A0160_FLAG_20000 | FUNC_801A0160_FLAG_40000;
        mesh->unk1C = 0;
        mesh->unk1E = ((u16)arg0->unkC * 4) & 0x7F;
        mesh->unk20.x = mesh->unk20.y = 0;
        mesh->unk20.w = mesh->unk20.h = 256;
        mesh->unk28.x = 0;
        mesh->unk28.y = 128;
        mesh->unk28.w = 64;
        mesh->unk28.h = 128;
        if (time < 3) {
            s32 angle = (time << 12) / 3 + 682;
            func_801A3160_arg1 **vertexSets = &D_801E5864[angle >> 12];

            func_801A3160(mesh, vertexSets[0], vertexSets[1], angle & 0xFFF);
        } else if (time == 3) {
            func_801A2FF8(mesh->unk8, D_801A86F4, mesh->unk0[1] * 2);
        }
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        D_801E5890 = func_801A07F4(mesh, D_800FA5E8->ot, 2, D_801E5890);
        func_800B36B8(sizeof(func_801A0160_arg0));
    }
    time = arg0->unkC - 33;
    if (time < 65) {
        func_801A0160_arg0 *mesh;

        recs = func_801A0F04(6, arg0->unk1C, NULL);
        if (time == 0) {
            func_801A0F04_rec *layer;
            BattleEffectPrim *prim;
            func_801A45A0_shard *shard;
            func_801A0160_rec *rec;
            s32 i;

            prim = func_800B3698(sizeof(BattleEffectPrim));
            prim->dispatch = arg0->unk1C;
            prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK04 | BATTLE_EFFECT_PRIM_FLAG_UNK08;
            func_801A0D40(prim, D_801A86EC, (u8 *)arg0->unk4628);
            func_800B36B8(sizeof(BattleEffectPrim));
            layer = func_801A0F04(2, D_801A8C7C, NULL);
            shard = arg0->unk28;
            rec = recs;
            for (i = 0; i < FUNC_801A45A0_SHARD_COUNT; i++, rec++, layer++, shard++) {
                shard->unk0.pad = 0;
                shard->unk8.pad = 1;
                layer->unk4 = *(u32 *)&rec->unk4;
                layer->unk8 = rec->unk8;
            }
        }
        if (time >= 18) {
            s32 limit = ((time - 18) * D_801E5872 >> 5) + D_801E5870;
            func_801A45A0_shard *shard;
            func_801A0160_rec *rec;
            s32 i;

            // The match needs the loop to count down.
            for (i = FUNC_801A45A0_SHARD_COUNT, shard = arg0->unk28, rec = recs; i != 0; shard++, rec++, i--) {
                if (shard->unk0.pad == 0) {
                    SVECTOR *v0 = &arg0->unk4628[rec->unk4 >> 1];
                    SVECTOR *v1 = &arg0->unk4628[rec->unk6 >> 1];
                    SVECTOR *v2 = &arg0->unk4628[rec->unk8 >> 1];

                    if (limit >= v0->vy || limit >= v1->vy || limit >= v2->vy || time == 49) {
                        s32 vx;
                        s32 vy;
                        s32 vz;

                        vx = shard->unk0.vx = (v0->vx + v1->vx + v2->vx) / 3;
                        vy = shard->unk0.vy = (v0->vy + v1->vy + v2->vy) / 3;
                        vz = shard->unk0.vz = (v0->vz + v1->vz + v2->vz) / 3;
                        shard->unk0.pad = 1;
                        shard->unk20[0].vx = v0->vx - vx;
                        shard->unk20[0].vy = v0->vy - vy;
                        shard->unk20[0].vz = v0->vz - vz;
                        shard->unk20[1].vx = v1->vx - vx;
                        shard->unk20[1].vy = v1->vy - vy;
                        shard->unk20[1].vz = v1->vz - vz;
                        shard->unk20[2].vx = v2->vx - vx;
                        shard->unk20[2].vy = v2->vy - vy;
                        shard->unk20[2].vz = v2->vz - vz;
                        shard->unk8.vx = -(vx * vy) >> 15;
                        shard->unk8.vz = 0;
                        shard->unk8.vy = vy >> 4;
                        shard->unk10.vx = shard->unk10.vy = shard->unk10.vz = 0;
                        shard->unk18.vx = (rand() - 0x4000) >> 7;
                        shard->unk18.vy = (rand() - 0x4000) >> 7;
                        shard->unk18.vz = (rand() - 0x4000) >> 7;
                        shard->unk20[2].pad = 8 - (rand() & 3);
                        rec->unk14.cd = 128;
                        rec->unk18.cd = 0;
                        *(u32 *)&rec->unk0 |= 0x02000000;
                    }
                }
            }
        }
        func_801A3F48(arg0->unk28, arg0->unk4628, recs);
        mesh = func_800B3698(sizeof(func_801A0160_arg0));
        mesh->unk0 = arg0->unk1C;
        mesh->unk4 = D_801A8C7C;
        mesh->unk8 = (s32 *)arg0->unk4628;
        mesh->unk18 = FUNC_801A0160_FLAG_2000 | FUNC_801A0160_FLAG_4000 | FUNC_801A0160_FLAG_20000 | FUNC_801A0160_FLAG_40000;
        mesh->unk1C = 0;
        mesh->unk1E = ((u16)arg0->unkC * 4) & 0x7F;
        mesh->unk20.x = mesh->unk20.y = 0;
        mesh->unk20.w = mesh->unk20.h = 256;
        mesh->unk28.x = 0;
        mesh->unk28.y = 128;
        mesh->unk28.w = 64;
        mesh->unk28.h = 128;
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        D_801E5890 = func_801A07F4(mesh, D_800FA5E8->ot, 2, D_801E5890);
        func_800B36B8(sizeof(func_801A0160_arg0));
    }
    time = arg0->unkC - 46;
    if (time < 25) {
        func_801A2288_arg0 *ring;
        s16 scale;

        ring = func_800B3698(sizeof(func_801A2288_arg0));
        ring->unk0 = D_801AA5A4;
        ring->unk10.x = ring->unk10.y = 0;
        ring->unk10.w = ring->unk10.h = 256;
        setRECT(&ring->unk18, 0, 128, 128, 64);
        ring->unk4.r = ring->unk4.g = ring->unk4.b = 0;
        ring->unkC = ((u16)arg0->unkC * 8) & 0x7F;
        if (time < 4) {
            ring->unk8 = ONE - (time << 12) / 4;
        } else if (time >= 18) {
            ring->unk8 = ONE - ((25 - time) << 12) / 8;
        } else {
            ring->unk8 = 0;
        }
        scale = (rsin((time << 10) / 25) >> 2) + 3072;
        func_801A3048(arg0->unk10, &m2, scale, scale);
        m2.t[0] = arg0->unk20.vx;
        m2.t[1] = arg0->unk20.vy;
        m2.t[2] = arg0->unk20.vz;
        CompMatrix(&D_800F02C8, &m2, &m2);
        SetRotMatrix(&m2);
        SetTransMatrix(&m2);
        D_801E5890 = func_801A2288(ring, D_800FA5E8->ot, 2, D_801E5890);
        func_800B36B8(sizeof(func_801A2288_arg0));
    }
    time = arg0->unkC - 31;
    if (time < 10) {
        BattleEffectPrim *prim;

        prim = func_800B3698(sizeof(BattleEffectPrim));
        m3.m[0][0] = m3.m[2][2] = rsin((time << 10) / 10) * 4 + ONE;
        m3.m[1][1] = ONE;
        m3.m[0][1] = m3.m[0][2] = m3.m[1][0] = m3.m[1][2] = m3.m[2][0] = m3.m[2][1] = 0;
        m3.t[0] = arg0->unk20.vx;
        m3.t[1] = arg0->unk20.vy;
        m3.t[2] = arg0->unk20.vz;
        CompMatrix(&D_800F02C8, &m3, &m3);
        prim->dispatch = D_801AB9AC;
        prim->unk08.cv.r = prim->unk08.cv.g = prim->unk08.cv.b = 0;
        if (time >= 7) {
            prim->depth = ONE - ((10 - time) << 12) / 4;
        } else {
            prim->depth = 0;
        }
        prim->flags = BATTLE_EFFECT_PRIM_FLAG_UNK10 | BATTLE_EFFECT_PRIM_FLAG_UNK20 | BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        SetRotMatrix(&m3);
        SetTransMatrix(&m3);
        D_801E5890 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801E5890);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    time = arg0->unkC - 28;
    if (time < 16) {
        s32 turn = rand();
        s32 i;

        // The match needs the loop to count down.
        for (i = 8; i != 0; i--) {
            func_801A34A0_arg0 *puff = func_800B2A84(&D_801ACF0C, func_801A34A0);
            s32 angle;

            if (puff != NULL) {
                effectFillWords((s32 *)&puff->unkC, 0, (sizeof(func_801A34A0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                angle = turn + ((rand() + rand() - 0x8000) >> 8);
                puff->unk10 = arg0;
                puff->unk14.vx = rcos(angle) / 3;
                puff->unk14.vz = rsin(angle) / 3;
                puff->unk14.vy = 0;
                puff->unk14.pad = 6000 - (rand() >> 4);
                VectorNormalSS(&puff->unk14, &puff->unk1C);
                puff->unk14.vx += arg0->unk20.vx;
                puff->unk14.vz += arg0->unk20.vz;
                puff->unk14.vy = arg0->unk20.vy;
                puff->unk1C.vx /= 48;
                puff->unk1C.vz /= 48;
                puff->unk24.vx = -puff->unk1C.vx / 14;
                puff->unk24.vz = -puff->unk1C.vz / 14;
                turn += 512;
            }
        }
    }
    time = arg0->unkC - 38;
    if (time < 31) {
        s32 turn = rand();
        s32 i;

        // The match needs the loop to count down.
        for (i = 8; i != 0; i--) {
            func_801A337C_arg0 *puff = func_800B2A84(&D_801ACEFC, func_801A337C);
            s32 angle;
            s32 drop;

            if (puff != NULL) {
                effectFillWords((s32 *)&puff->unkC, 0, (sizeof(func_801A337C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
                angle = turn + ((rand() + rand() - 0x8000) >> 8);
                puff->unk10.vx = rcos(angle) >> 1;
                puff->unk10.vz = rsin(angle) >> 1;
                puff->unk10.vy = 0;
                puff->unk10.pad = (rand() >> 4) + ONE;
                VectorNormalSS(&puff->unk10, &puff->unk18);
                puff->unk10.vx += arg0->unk20.vx;
                puff->unk10.vz += arg0->unk20.vz;
                drop = (rand() & 0x1FF) + 512;
                puff->unk10.vy = arg0->unk20.vy - drop;
                puff->unk18.vy = -100;
                puff->unk18.vx >>= 5;
                puff->unk18.vz >>= 5;
                puff->unk20.vx = -rsin(arg0->unk10) >> 8;
                puff->unk20.vz = rcos(arg0->unk10) >> 8;
                puff->unk20.vy = 10;
                turn += 512;
            }
        }
    }
    if (arg0->unkC == 0) {
        func_800C6DEC(arg0->unk18, &sound);
        func_800C4784(D_801ACCC4, 0x101, &sound);
    }
    if (arg0->unkC == 68) {
        func_800BFE1C(D_801E5874->anims[arg0->unkE].parts);
    }
    if (arg0->unkC >= 98) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A55C0(func_801A55C0_arg0 *arg0) {
    SVECTOR pos;
    BattleEffectSlot *slot;
    func_801A45A0_arg0 *task;
    func_801A0160_rec *recs;
    s32 busy = 1;
    s32 i;
    s32 count;
    s32 live0;
    s32 live1;
    s32 live2;
    s32 live3;
    s32 live4;
    s32 live5;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801E5890 = D_801E5894->unk18928[0];
    } else {
        arg0->unk10 = 1;
        D_801E5890 = D_801E5894->unk18928[1];
    }
    D_801E586C = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801ACEBC, D_801E5894->unk0, sizeof(func_801A45A0_arg0), 2);
            func_800B2A00(&D_801ACECC, D_801E5894->unkC850, sizeof(func_801A3BC4_arg0), 6);
            func_800B2A00(&D_801ACEDC, D_801E5894->unkE320, sizeof(func_801A42FC_arg0), 4);
            func_800B2A00(&D_801ACEEC, D_801E5894->unkF4B0, sizeof(func_801A320C_arg0), 96);
            func_800B2A00(&D_801ACEFC, D_801E5894->unk10530, sizeof(func_801A337C_arg0), 64);
            func_800B2A00(&D_801ACF0C, D_801E5894->unk10F30, sizeof(func_801A34A0_arg0), 96);
        }
        if (arg0->unkE <= D_801E5874->anims->unk011) {
            slot = &D_800EF2D0[D_801E5874->anims[arg0->unkE].parts->half[0].unk0];
            task = D_801E5894->unk0;
            for (i = 0; i < 2; i++, task++) {
                if ((task->node.unk0 & FUNC_800B2A38_FLAG_1) && task->unk18 == slot) {
                    busy = 0;
                    arg0->unkC = 0;
                    // The match needs the jump: leaving the loop with break tests i again.
                    goto started;
                }
            }
            task = func_800B2A84(&D_801ACEBC, func_801A45A0);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A45A0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unkE = arg0->unkE;
            task->unk18 = slot;
            func_800B3960(slot, FUNC_800B3960_UNK_F1, 0, &task->unk20);
            task->unk20.vy = slot->unk024;
            func_800B3960(D_801E5878, FUNC_800B3960_UNK_F1, 0, &pos);
            pos.vy = D_801E5878->unk024;
            task->unk10 = ratan2(task->unk20.vx - pos.vx, task->unk20.vz - pos.vz);
            task->unk14 = -32767;
            task->unk12 = -32767;
            switch (arg0->unkE) {
            case 0:
                func_801A2FF8(D_801E5894->unk11FB0[0], D_801A5E34, 2250);
                task->unk1C = D_801E5894->unk11FB0[0];
                break;
            case 1:
                func_801A2FF8(D_801E5894->unk11FB0[1], D_801A5E34, 2250);
                task->unk1C = D_801E5894->unk11FB0[1];
                break;
            case 2:
                func_801A2FF8(D_801E5894->unk11FB0[2], D_801A5E34, 2250);
                task->unk1C = D_801E5894->unk11FB0[2];
                break;
            }
            recs = func_801A0F04(6, task->unk1C, NULL);
            // The match needs the loop to count down.
            for (count = FUNC_801A45A0_SHARD_COUNT; count != 0; recs++, count--) {
                recs->unk14.cd = 0;
                recs->unk18.cd = 64;
            }
            arg0->unkE++;
        }
    }
started:
    live0 = func_800B2B68(&D_801ACEBC);
    live1 = func_800B2B68(&D_801ACECC);
    live2 = func_800B2B68(&D_801ACEDC);
    live3 = func_800B2B68(&D_801ACEEC);
    live4 = func_800B2B68(&D_801ACEFC);
    live5 = func_800B2B68(&D_801ACF0C);
    func_800C6DB4(D_801E586C, 0);
    if (busy != 0 && arg0->unkF != 0 && live0 == 0 && live1 == 0 && live2 == 0 && live3 == 0 && live4 == 0 && live5 == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 50) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A5A48(EffectAnimSet *arg0) {
    func_801A55C0_arg0 *task;
    SVECTOR *vert;
    s32 i;
    s16 low;
    s16 high;

    D_801E5894 = &D_801ACF1C;
    D_801E5874 = arg0;
    D_801E5878 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ACEAC, &D_801E587C, sizeof(func_801A55C0_arg0), 1);
    task = func_800B2A84(&D_801ACEAC, func_801A55C0);
    effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A55C0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
    vert = (SVECTOR *)&D_801A86EC[2];
    high = vert->vz;
    i = D_801A86EC[1] - 1;
    vert++;
    low = high;
    do {
        if (vert->vy < low) {
            low = vert->vy;
        } else if (vert->vy > high) {
            high = vert->vy;
        }
        i--;
        vert++;
    } while (i != 0);
    D_801E5870 = low;
    D_801E5872 = high - low;
    D_801E5872 += D_801E5872 >> 4;
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801AC094);
        func_800BB084(&D_801ACF1C);
    }
    return &D_801ACEAC;
}
