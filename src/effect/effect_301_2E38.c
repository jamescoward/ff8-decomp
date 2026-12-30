#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libgte.h"
#include "effect/effect_301_20E0.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/rot.h"
#include "battle/bc_object16.h"
#include "peripherals/vibration.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "effect/effect_301_2E38.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A459C.h"

#define FUNC_801A34DC_CODE_24000000 0x24000000
#define FUNC_801A34DC_CODE_2C000000 0x2C000000
#define FUNC_801A34DC_FLAG_200 0x200
#define FUNC_801A34DC_MASK_FFF 0xFFF

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A48B4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
} func_801A4320_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s8 unk14;
    /** 0x15 */ s8 unk15;
    /** 0x16 */ s8 unk16;
    /** 0x17 */ s8 unk17;
    /** 0x18 */ s8 unk18;
    /** 0x19 */ s8 unk19;
    /** 0x1A */ s8 unk1A;
    /** 0x1B */ s8 unk1B;
} func_801A4188_arg0;

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
} func_801A3258_arg1;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x2];
    /** 0x010 */ s32 unk10;
    /** 0x014 */ SVECTOR unk14;
    /** 0x01C */ s32 unk1C[36];
    /** 0x0AC */ func_801A3258_arg1 unkAC[128];
    /** 0x4AC */ u8 unk4AC[0x960];
    /** 0xE0C */ func_801A3258_arg1 *unkE0C;
    /** 0xE10 */ CVECTOR unkE10;
} func_801A4660_arg0;

typedef struct {
    /** 0x0000 */ func_801A4660_arg0 unk0;
    /** 0x0E14 */ func_801A4188_arg0 unkE14[32];
    /** 0x1194 */ func_801A4320_arg0 unk1194[32];
    /** 0x1494 */ u8 unk1494[0x4D70];
    /** 0x6204 */ u8 unk6204[2][0x10000];
} D_801A6F88_Struct;

typedef struct {
    /** 0x00 */ BattleEffectPrim unk0;
    /** 0x58 */ MATRIX unk58;
    /** 0x78 */ MATRIX unk78;
} func_801A4188_work;

typedef struct {
    /** 0x0 */ DVECTOR unk0;
    /** 0x4 */ u16 unk4;
    /** 0x6 */ u8 unk6;
    /** 0x7 */ u8 unk7;
    /** 0x8 */ SVECTOR unk8;
} func_801A3E90_vertex;

typedef struct {
    /** 0x00 */ s16 *unk0;
    /** 0x04 */ func_801A3E90_vertex *unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ func_801A3E90_vertex unk1C[4];
    /** 0x5C */ s32 unk5C;
    /** 0x60 */ u8 pad60[0x4];
    /** 0x64 */ s32 unk64;
    /** 0x68 */ u8 pad68[0x4];
    /** 0x6C */ s32 unk6C;
    /** 0x70 */ s32 unk70;
    /** 0x74 */ s32 unk74;
    /** 0x78 */ s16 *unk78;
    /** 0x7C */ u32 *unk7C;
    /** 0x80 */ s32 unk80;
    /** 0x84 */ func_801A3E90_vertex *unk84;
} func_801A3CE0_arg1;

typedef struct {
    /** 0x0 */ u16 unk0[3];
    /** 0x6 */ u16 unk6;
    /** 0x8 */ s32 unk8;
    /** 0xC */ u16 unkC;
    /** 0xE */ u16 unkE;
} func_801A34DC_triangle;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u16 unkC;
    /** 0x0E */ u16 unkE;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
} func_801A34DC_quad;

extern func_800B2A84_List D_801A6F14;
extern func_800B2A84_List D_801A6F24;
extern func_800B2A84_List D_801A6F34;
extern EffectPoseModel D_801A64F4;
extern s32 D_801A639C[];
extern u8 D_801A4C60[];
extern s16 *D_801A6F84;
extern BattleSpriteAnim D_801A6040;
extern u8 D_801A6D20[];

extern BattleSpriteAnim D_801A61A0;
extern u8 D_801A6BE4[];
extern EffectAnimSet *D_801A6F0C;
extern BattleEffectSlot *D_801A6F10;
extern func_800B2A84_List D_801A6F44;
extern func_801A48B4_arg0 D_801A6F54;
extern s32 D_801A6F6C;
extern s32 D_801A6F70;
extern s32 D_801A6F74;
extern s32 D_801A6F78;
extern D_801A6F88_Struct *D_801A6F80;
extern D_801A6F88_Struct D_801A6F88;

void func_801A3258(BattleSpritePrim *arg0, func_801A3258_arg1 *arg1);
s32 func_801A3CE0(EffectMesh *arg0, func_801A3CE0_arg1 *arg1, s32 arg2);
s32 func_801A4188(func_801A4188_arg0 *arg0);
s32 func_801A4320(func_801A4320_arg0 *arg0);
s32 func_801A4660(func_801A4660_arg0 *arg0);
s32 func_801A48B4(func_801A48B4_arg0 *arg0);
void func_801A3E90(func_801A3CE0_arg1 *arg0);
s32 func_801A34DC(func_801A3CE0_arg1 *arg0, s32 arg1);

void *func_801A2E38(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
    BattleSprite *sprite = arg0->sprites;
    s32 count = arg0->spriteCount;
    POLY_FT4 *p = arg3;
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
        // The match needs these two cleared again.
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
        // The sprite's first two words are laid out like the packet's colour and texture words.
        *(u32 *)&p->r0 = *(u32 *)&sprite->w;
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
        if (!(arg0->gteFlag & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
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
            gte_avsz4();
            gte_stotz(&arg0->otz);
            // The original overwrites the shift here, so the next sprite is shifted by this one's depth.
            arg2 = (arg0->otz >> arg2) - 64;
            if (arg2 > 0) {
                addPrim(&arg1[arg2], p);
                p++;
            }
        }
    }
    return p;
}

#ifdef NON_MATCHING
void func_801A3258(BattleSpritePrim *arg0, func_801A3258_arg1 *arg1) {
    BattleSpriteAnim *anim;
    s32 *sprites;
    s32 left;
    u16 *offsets;
    SVECTOR pos;

    pos.vx = arg1->unk0;
    pos.vy = 0;
    pos.vz = arg1->unk2;
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    gte_ldv0(&pos);
    gte_rt();
    gte_stlvnl(arg0->mtx.t);
    arg0->mtx.m[0][0] = arg0->mtx.m[1][1] = arg0->mtx.m[2][2] = ONE;
    anim = &D_801A6040;
    arg0->anim = anim;
    left = arg1->unk6 + 1;
    offsets = anim->offsets;
    sprites = (s32 *)((u8 *)anim + offsets[anim->frameCount - left]);
    arg0->sprites = (BattleSprite *)sprites;
    arg0->spriteCount = *sprites;
    arg0->sprites = (BattleSprite *)(sprites + 1);
    D_801A6F68 = func_801A2E38(arg0, D_800FA5E8->ot, 2, D_801A6F68);
    arg1->unk6--;
    if (arg1->unk6 == 0) {
        D_801A6F80->unk0.unk4AC[arg1->unk4] = 0xFF;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3258);
#endif


void func_801A33A0(func_801A4660_arg0 *arg0) {
    BattleSpritePrim *work;
    func_801A3258_arg1 *entry;
    s32 i;

    work = func_800B3698(sizeof(BattleSpritePrim));
    entry = arg0->unkAC;
    work->mtx.m[0][1] = work->mtx.m[0][2] = work->mtx.m[1][0] = work->mtx.m[1][2] = work->mtx.m[2][0] = work->mtx.m[2][1] = 0;
    work->corners[0].vz = work->corners[1].vz = work->corners[2].vz = work->corners[3].vz = 0;
    // The match needs the count to go down.
    for (i = 128; i != 0; entry++, i--) {
        if (entry->unk6 != 0) {
            func_801A3258(work, entry);
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
}

#ifdef NON_MATCHING
void func_801A343C(s16 arg0, s16 arg1, s16 arg2) {
    func_801A4660_arg0 *base = &D_801A6F80->unk0;
    func_801A3258_arg1 *entry = base->unkE0C;
    func_801A3258_arg1 *next;
    u8 index = base->unk4AC[arg2];
    s32 i;

    if (index != 0xFF) {
        entry = &base->unkAC[index];
        goto fill;
    }
    if (entry->unk6 == 0) {
found:
        next = entry + 1;
        if (entry >= &base->unkAC[127]) {
            next = base->unkAC;
        }
        base->unkE0C = next;
        entry->unk4 = arg2;
fill:
        entry->unk0 = arg0;
        entry->unk2 = arg1;
        entry->unk6 = 12;
        return;
    }
    // The match needs the count to go down.
    for (entry = base->unkAC, i = 128; i != 0; i--, entry++) {
        if (entry->unk6 == 0) {
            goto found;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A343C);
#endif

s32 func_801A34DC(func_801A3CE0_arg1 *arg0, s32 arg1) {
    func_801A34DC_triangle *triangle = (func_801A34DC_triangle *)arg0->unk0;
    func_801A34DC_quad *quad;
    func_801A3E90_vertex *vertices = arg0->unk4;
    POLY_FT3 *poly3 = (POLY_FT3 *)arg1;
    POLY_FT4 *poly4;
    s16 count = arg0->unk8;
    s32 kind;
    s32 color3; // the match needs the colour word in a local first, and one for each loop
    s32 color4;

    while (--arg0->unk8 != 0xFFFF) {
        arg0->unk1C[0] = vertices[triangle->unk0[0] & FUNC_801A34DC_MASK_FFF];
        arg0->unk1C[1] = vertices[triangle->unk0[1] & FUNC_801A34DC_MASK_FFF];
        arg0->unk1C[2] = vertices[triangle->unk0[2] & FUNC_801A34DC_MASK_FFF];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6) < 16 &&
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6) == 0) {
            kind = arg0->unk1C[0].unk7 & arg0->unk1C[1].unk7 & arg0->unk1C[2].unk7;
            if (kind != 2) {
                if (kind == 0 && ((arg0->unk70 + arg0->unk8) & 7) == 0 && arg0->unk74 < arg0->unk1C[0].unk8.vz) {
                    func_801A343C(
                        (s16)((arg0->unk1C[0].unk8.vx + arg0->unk1C[1].unk8.vx + arg0->unk1C[2].unk8.vx) / 3),
                        (s16)((arg0->unk1C[0].unk8.vz + arg0->unk1C[1].unk8.vz + arg0->unk1C[2].unk8.vz) / 3),
                        (s16)arg0->unk8);
                }
                gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
                gte_nclip();
                gte_stopz(&arg0->unk5C);
                if (arg0->unk5C >= 0) {
                    gte_ldsz3(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4);
                    gte_avsz3();
                    poly3->tag = 7 << 24;
                    color3 = ((triangle->unkE & FUNC_801A34DC_FLAG_200) << 16) | FUNC_801A34DC_CODE_24000000;
                    *(s32 *)&poly3->r0 = arg0->unk14 | color3;
                    *(s32 *)&poly3->x0 = *(s32 *)&arg0->unk1C[0].unk0;
                    *(s32 *)&poly3->x1 = *(s32 *)&arg0->unk1C[1].unk0;
                    *(s32 *)&poly3->x2 = *(s32 *)&arg0->unk1C[2].unk0;
                    *(s32 *)&poly3->u0 = triangle->unk8;
                    *(s32 *)&poly3->u1 = *(s32 *)&triangle->unkC;
                    *(u16 *)&poly3->u2 = triangle->unk6;
                    poly3->tpage &= ~FUNC_801A34DC_FLAG_200;
                    gte_stotz(&arg0->unk64);
                    addPrim(&arg0->unk7C[arg0->unk64 >> arg0->unk80], poly3);
                    poly3++;
                }
            }
        }
        triangle++;
    }
    quad = (func_801A34DC_quad *)triangle;
    poly4 = (POLY_FT4 *)poly3;
    while (--arg0->unkA != 0xFFFF) {
        arg0->unk1C[0] = vertices[quad->unk0[0] & FUNC_801A34DC_MASK_FFF];
        arg0->unk1C[1] = vertices[quad->unk0[1] & FUNC_801A34DC_MASK_FFF];
        arg0->unk1C[2] = vertices[quad->unk0[2] & FUNC_801A34DC_MASK_FFF];
        arg0->unk1C[3] = vertices[quad->unk0[3] & FUNC_801A34DC_MASK_FFF];
        if ((arg0->unk1C[0].unk6 | arg0->unk1C[1].unk6 | arg0->unk1C[2].unk6 | arg0->unk1C[3].unk6) < 16 &&
            (arg0->unk1C[0].unk6 & arg0->unk1C[1].unk6 & arg0->unk1C[2].unk6 & arg0->unk1C[3].unk6) == 0) {
            kind = arg0->unk1C[0].unk7 & arg0->unk1C[1].unk7 & arg0->unk1C[2].unk7 & arg0->unk1C[3].unk7;
            if (kind != 2) {
                if (kind == 0 && ((arg0->unk70 + arg0->unkA) & 7) == 0 && arg0->unk74 < arg0->unk1C[0].unk8.vz) {
                    func_801A343C(
                        (s16)((arg0->unk1C[0].unk8.vx + arg0->unk1C[1].unk8.vx + arg0->unk1C[2].unk8.vx +
                               arg0->unk1C[3].unk8.vx) / 4),
                        (s16)((arg0->unk1C[0].unk8.vz + arg0->unk1C[1].unk8.vz + arg0->unk1C[2].unk8.vz +
                               arg0->unk1C[3].unk8.vz) / 4),
                        (s16)(count + arg0->unkA));
                }
                gte_ldsxy3(*(s32 *)&arg0->unk1C[0].unk0, *(s32 *)&arg0->unk1C[1].unk0, *(s32 *)&arg0->unk1C[2].unk0);
                gte_nclip();
                gte_stopz(&arg0->unk5C);
                if (arg0->unk5C >= 0) {
                    gte_ldsz4(arg0->unk1C[0].unk4, arg0->unk1C[1].unk4, arg0->unk1C[2].unk4, arg0->unk1C[3].unk4);
                    gte_avsz4();
                    poly4->tag = 9 << 24;
                    color4 = ((quad->unkE & FUNC_801A34DC_FLAG_200) << 16) | FUNC_801A34DC_CODE_2C000000;
                    *(s32 *)&poly4->r0 = arg0->unk14 | color4;
                    *(s32 *)&poly4->x0 = *(s32 *)&arg0->unk1C[0].unk0;
                    *(s32 *)&poly4->x1 = *(s32 *)&arg0->unk1C[1].unk0;
                    *(s32 *)&poly4->x2 = *(s32 *)&arg0->unk1C[2].unk0;
                    *(s32 *)&poly4->x3 = *(s32 *)&arg0->unk1C[3].unk0;
                    *(s32 *)&poly4->u0 = quad->unk8;
                    *(s32 *)&poly4->u1 = *(s32 *)&quad->unkC;
                    *(u16 *)&poly4->u2 = quad->unk10;
                    *(u16 *)&poly4->u3 = quad->unk12;
                    poly4->tpage &= ~FUNC_801A34DC_FLAG_200;
                    gte_stotz(&arg0->unk64);
                    addPrim(&arg0->unk7C[arg0->unk64 >> arg0->unk80], poly4);
                    poly4++;
                }
            }
        }
        quad++;
    }
    return (s32)poly4;
}

s32 func_801A3CE0(EffectMesh *arg0, func_801A3CE0_arg1 *arg1, s32 arg2) {
    u32 *part = arg0->parts;
    EffectJoint *joints = arg0->skeleton->joints;
    s32 parts = *part++;
    s32 i;
    s32 j;
    s32 count;
    s32 bit;
    MATRIX *mtx;

    for (i = 0; i < parts; i++) {
        arg1->unk78 = (s16 *)((u8 *)arg0->parts + *part++);
        bit = 1 << i;
        if (arg1->unk18 & bit) {
            arg1->unk84 = arg1->unk4;
            count = *arg1->unk78++;
            for (j = 0; j < count; j++) {
                mtx = &joints[*arg1->unk78++].mtx;
                gte_SetRotMatrix(mtx);
                gte_SetTransMatrix(mtx);
                func_801A3E90(arg1);
            }
            arg1->unk78 = (s16 *)(((intrptr_t)arg1->unk78 + 3) & ~3); // round the address up to a word
            arg1->unk8 = *arg1->unk78++;
            arg1->unkA = *arg1->unk78;
            arg1->unk78 += 5;
            arg1->unk0 = arg1->unk78;
            arg2 = func_801A34DC(arg1, arg2);
        }
    }
    return arg2;
}

#ifdef NON_MATCHING
void func_801A3E90(func_801A3CE0_arg1 *arg0) {
    s16 *source = arg0->unk78;
    func_801A3E90_vertex *vertex = arg0->unk84;
    s32 count = *source++;
    s32 i;
    s32 kind;

    for (i = count - 1; i != -1; i--) {
        gte_func_801A459C(source);
        gte_rt();
        source += 3;
        gte_stsv(&vertex->unk8);
        vertex++;
    }
    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    vertex = arg0->unk84;
    for (i = count - 1; i != -1; i--) {
        gte_ldv0(&vertex->unk8);
        gte_rtps();
        kind = 2;
        if (arg0->unk6C >= vertex->unk8.vy) {
            kind = 1;
        }
        gte_stsxy(&arg0->unk1C[0].unk0);
        gte_stszotz((s32 *)&arg0->unk1C[0].unk4);
        if (arg0->unk1C[0].unk4 == 0) {
            vertex->unk6 = 16;
        } else {
            arg0->unk1C[0].unk7 = kind;
            if (arg0->unk1C[0].unk0.vx < arg0->unkC) {
                arg0->unk1C[0].unk6 |= 1;
            } else if (arg0->unk1C[0].unk0.vx >= arg0->unk10) {
                arg0->unk1C[0].unk6 |= 2;
            }
            if (arg0->unk1C[0].unk0.vy < arg0->unkE) {
                arg0->unk1C[0].unk6 |= 4;
            } else if (arg0->unk1C[0].unk0.vy >= arg0->unk12) {
                arg0->unk1C[0].unk6 |= 8;
            }
            *(s32 *)&vertex->unk0 = *(s32 *)&arg0->unk1C[0].unk0;
            *(s32 *)&vertex->unk4 = *(s32 *)&arg0->unk1C[0].unk4;
        }
        vertex++;
    }
    arg0->unk78 = source;
    arg0->unk84 = vertex;
}
#else
INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A3E90);
#endif

#ifdef NON_MATCHING
void func_801A4094(BattleEffectSlot *arg0, s32 arg1, s32 arg2, func_801A3E90_vertex *arg3) {
    func_801A3CE0_arg1 *work;
    struct EffectAttachment *attach;

    work = func_800B3698(sizeof(func_801A3CE0_arg1));
    attach = &arg0->unk060;
    work->unk6C = arg2;
    work->unk70 = arg1;
    work->unk74 = arg0->mtx.t[2] - 800;
    work->unk4 = arg3;
    func_800BD1B4(attach, &arg0->mtx);
    work->unkC = 0;
    work->unkE = 0;
    work->unk10 = 320;
    work->unk12 = 216;
    work->unk14 = arg0->unk028.word;
    work->unk18 = arg0->unk07C;
    work->unk7C = D_800FA5E8->ot;
    work->unk80 = 0;
    D_800FA5F0 = func_801A3CE0(attach->mesh, work, D_800FA5F0);
    func_800BC420(attach);
    func_800B36B8(sizeof(func_801A3CE0_arg1));
}
#else
INCLUDE_ASM("asm/ovl/effect_301/nonmatchings/effect_301_2E38", func_801A4094);
#endif

s32 func_801A4188(func_801A4188_arg0 *arg0) {
    func_801A4188_work *work = func_800B3698(sizeof(func_801A4188_work));
    BattleEffectPrim *prim;

    effectMatrixSetRotY(arg0->unk19 * 16, &work->unk78);
    effectMatrixSetRotX(arg0->unk18 * 16, &work->unk58);
    MulMatrix(&work->unk58, &work->unk78);
    work->unk58.t[0] = arg0->unkC.vx;
    work->unk58.t[1] = arg0->unkC.vy;
    work->unk58.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &work->unk58, &work->unk58);
    SetRotMatrix(&work->unk58);
    SetTransMatrix(&work->unk58);
    prim = &work->unk0;
    prim->dispatch = D_801A639C;
    prim->flags = 0;
    D_801A6F68 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801A6F68);
    func_800B36B8(sizeof(func_801A4188_work));
    arg0->unk18 += arg0->unk1A;
    arg0->unk19 += arg0->unk1B;
    arg0->unkC.vx += arg0->unk14 * 16;
    arg0->unkC.vz += arg0->unk16 * 16;
    arg0->unkC.vy += arg0->unk15 * 4;
    if (arg0->unkC.vy >= 0) {
        arg0->unk15 = -arg0->unk15 >> 1;
    }
    arg0->unk15 += arg0->unk17;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

s32 func_801A4320(func_801A4320_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 0x1000, -0x400);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A6F68;
    prim->anim = &D_801A61A0;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.vx += arg0->unk14;
    arg0->unkC.vy += arg0->unk15;
    arg0->unkC.vz += arg0->unk16;
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 16 ? 2 : 0;
}

void func_801A440C(void) {
    func_801A4188_arg0 *part;
    s32 count = *D_801A6F84++;

    while (--count != -1) {
        part = func_800B2A84(&D_801A6F24, func_801A4188);
        part->unkC.vx = *D_801A6F84++ + D_801A6F10->mtx.t[0];
        part->unkC.vy = *D_801A6F84++ + D_801A6F10->mtx.t[1];
        part->unkC.vz = *D_801A6F84++ + D_801A6F10->mtx.t[2];
        part->unkC.pad = 0;
        part->unk14 = *D_801A6F84++;
        part->unk15 = *D_801A6F84++;
        part->unk16 = *D_801A6F84++;
        part->unk17 = 2;
        part->unk18 = *D_801A6F84++;
        part->unk19 = *D_801A6F84++;
        part->unk1A = *D_801A6F84++;
        part->unk1B = *D_801A6F84++;
    }
}

void func_801A455C(void) {
    func_801A4320_arg0 *part;
    s32 count = *D_801A6F84++;

    while (--count != -1) {
        part = func_800B2A84(&D_801A6F14, func_801A4320);
        part->unkC.vx = *D_801A6F84++ + D_801A6F10->mtx.t[0];
        part->unkC.vy = *D_801A6F84++ + D_801A6F10->mtx.t[1];
        part->unkC.vz = *D_801A6F84++ + D_801A6F10->mtx.t[2];
        part->unkC.pad = 0;
        part->unk14 = *D_801A6F84++;
        part->unk15 = *D_801A6F84++;
        part->unk16 = *D_801A6F84++;
        part->unk17 = 2;
    }
}

s32 func_801A4660(func_801A4660_arg0 *arg0) {
    func_801A21E4_arg2 request;
    SVECTOR unused; // never used, but the match needs its stack space
    u32 time;

    arg0->unkC++;
    if (arg0->unkC >= 142) {
        D_801A6F10->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
        return 2;
    }
    D_801A6F10->flags &= ~BATTLE_SLOT_FLAG_UNK08;
    time = arg0->unkC;
    if (time < 122) {
        request.unk0 = arg0->unk14;
        request.unk8 = 0x100;
        request.unkC = (SVECTOR *)D_801A6F80->unk1494;
        effectPoseWalk(arg0->unk1C, func_801A21E4, (EffectDrawRequest *)&request);
        D_801A6F10->flags |= BATTLE_SLOT_FLAG_UNK04;
        func_801A4094(D_801A6F10, time, 64, (func_801A3E90_vertex *)D_801A6F80->unk1494);
        if (time < 102) {
            func_801A440C();
            func_801A455C();
        }
    } else {
        D_801A6F10->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    }
    time = arg0->unkC - 122;
    if (time < 21) {
        gte_lddp(ONE - rsin(((s32)(20 - time) << 10) / 20));
        gte_ldcv(&arg0->unkE10);
        gte_gpf1();
        gte_stcv(&D_801A6F10->unk02C);
        D_801A6F10->unk02C.cv.cd = 0x32;
        if (time == 20) {
            D_801A6F10->unk02C.cv = arg0->unkE10;
        }
    }
    func_801A33A0(arg0);
    if (arg0->unkC == 1) {
        func_800C4764(D_801A6D20, 0, 0x80);
    } else if (arg0->unkC == 138) {
        stopVibration(arg0->unk10);
    }
    return 0;
}


s32 func_801A48B4(func_801A48B4_arg0 *arg0) {
    func_801A4660_arg0 *task;
    s32 count;

    if (arg0->unk10) {
        arg0->unk10 = 0;
        D_801A6F68 = D_801A6F80->unk6204[0];
    } else {
        arg0->unk10 = 1;
        D_801A6F68 = D_801A6F80->unk6204[1];
    }
    D_801A6F10->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A6F34, &D_801A6F80->unk0, sizeof(D_801A6F80->unk0), 1);
            func_800B2A00(&D_801A6F24, D_801A6F80->unkE14, sizeof(D_801A6F80->unkE14[0]), 32);
            func_800B2A00(&D_801A6F14, D_801A6F80->unk1194, sizeof(D_801A6F80->unk1194[0]), 32);
            task = func_800B2A84(&D_801A6F34, func_801A4660);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            effectFillWords((s32 *)task->unk4AC, -1, sizeof(task->unk4AC) / sizeof(s32));
            task->unk10 = startVibration(D_801A4C60, 1, 0x80);
            effectPoseInit(&D_801A64F4, task->unk1C, sizeof(task->unk1C));
            func_800C6DEC(D_801A6F10, &task->unk14);
            task->unkE10 = D_801A6F10->unk02C.cv;
            task->unk14.vy = 0;
        }
    }
    if (arg0->unkF) {
        count = func_800B2B68(&D_801A6F34);
        func_800B2B68(&D_801A6F24);
        func_800B2B68(&D_801A6F14);
        // The match needs unkF tested again.
        if (arg0->unkF && count == 0) {
            D_800EF2D0[0].flags = (D_800EF2D0[0].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801A6F70 & BATTLE_SLOT_FLAG_UNK04);
            D_800EF2D0[1].flags = (D_800EF2D0[1].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801A6F74 & BATTLE_SLOT_FLAG_UNK04);
            D_800EF2D0[2].flags = (D_800EF2D0[2].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801A6F78 & BATTLE_SLOT_FLAG_UNK04);
            D_801A6F10->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4B2C(EffectAnimSet *arg0) {
    func_801A48B4_arg0 *task;

    func_800BB084(&D_801A6F88);
    D_801A6F80 = &D_801A6F88;
    D_801A6F0C = arg0;
    D_801A6F70 = D_800EF2D0[0].flags;
    D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F74 = D_800EF2D0[1].flags;
    D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F78 = D_800EF2D0[2].flags;
    D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
    D_801A6F10 = &D_800EF2D0[arg0->slot];
    D_801A6F6C = D_801A6F10->flags;
    D_801A6F10->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    func_800B2A00(&D_801A6F44, &D_801A6F54, sizeof(D_801A6F54), 1);
    task = func_800B2A84(&D_801A6F44, func_801A48B4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800BD594();
    func_800C3BE0(D_801A6BE4);
    return &D_801A6F44;
}
