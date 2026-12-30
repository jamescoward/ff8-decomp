/**
 * @file effect_089_37B4.c
 * @brief Wishing Star
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/effect_089_37B4.h"
#include "battle/bc_object1.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

extern s32 D_801C8594[];

#define FUNC_801A536C_GTE_FLAGS 0x60000

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801A3C5C_work;

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_801A3B50_arg2;

void func_801A37EC(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801C8410_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801C8410_Entry unk8[0];
} D_801C8410_Struct;

extern D_801C8410_Struct *D_801C8410;

void func_801A38F4(void);

void func_801A37B4(D_801C8410_Struct *arg0) {
    D_801C8410 = arg0;
    arg0->unk0 = 0;
    D_801C8410->unk1 = 0;
    D_801C8410->unk3 = D_801C8410->unk4 = 0;
    D_801C8410->unk2 = 1;
}

void func_801A37EC(s32 arg0) {
    D_801C8410_Entry *entry = &D_801C8410->unk8[D_801C8410->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801C8410->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801C8410->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801C8410->unk2);
        D_801C8410->unk1 = entry->unk0 - 3;
    } else {
        D_801C8410->unk1 = 0;
    }
    D_801C8410->unk4++;
    D_801C8410->unk0 = 0;
}

void func_801A38BC(s16 arg0, u8 *arg1, s16 arg2) {
    D_801C8410_Struct *queue = D_801C8410;
    D_801C8410_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A38F4(void) {
    D_801C8410_Entry *entry;

    if (D_801C8410->unk0 == 0) {
        if (D_801C8410->unk4 < D_801C8410->unk3) {
            entry = &D_801C8410->unk8[D_801C8410->unk4];
            if (D_801C8410->unk1 != 0) {
                D_801C8410->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A37EC);
                D_801C8410->unk0 = 1;
            }
        } else if (D_801C8410->unk1 != 0) {
            D_801C8410->unk1--;
        }
    }
}

s32 func_801A39A0(void) {
    if (D_801C8410->unk3 != D_801C8410->unk4 || D_801C8410->unk0 != 0 || D_801C8410->unk2 == 0 || D_801C8410->unk1 != 0) {
        func_801A38F4();
        return 1;
    }
    D_801C8410->unk3 = D_801C8410->unk4 = 0;
    D_801C8410->unk2 = 1;
    return 0;
}

s32 func_801A3A28(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

s32 func_801A3ABC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801C8410->unk4 && D_801C8410->unk2 != 0 && D_801C8410->unk1 == 0) || arg0 + 1 < D_801C8410->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A38F4();
    }
    return passed;
}

static void func_801A3B50(BattleEffectSlot *arg0, EffectMesh *arg1, func_801A3B50_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_801A3BCC(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_801A3BFC(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_801A3C5C(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_801A3C5C_work *work = func_800B3698(sizeof(func_801A3C5C_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    *(s32 *)&work->unk20.unk1C.cv = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_801A3C5C_work));
    return arg2;
}

void func_801A3D54(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801C8594[i] = D_800EF2D0[i].flags;
    }
}

void func_801A3D8C(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A3DCC(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801C8594[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

void func_801A3E2C(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A3E68(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801C8594[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3EC0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A3F9C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4248);

static void func_801A4494(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A451C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4608);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4748);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A486C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A49C0);

POLY_F4 *func_801A4A40(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4AFC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4BCC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A4C04);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5080);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5100);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5334);

void *func_801A536C(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_801A536C_GTE_FLAGS)) {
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

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A57E4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A59BC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5A3C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5AEC);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5E24);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5EC0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A5F8C);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6188);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6314);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6860);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6918);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6AA4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A6BF8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A72C4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A73A4);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A78D8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A79A0);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A7C88);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A93E8);

INCLUDE_ASM("asm/ovl/effect_089/nonmatchings/effect_089_37B4", func_801A9A00);
