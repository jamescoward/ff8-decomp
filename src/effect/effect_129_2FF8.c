/**
 * @file effect_129_2FF8.c
 * @brief Breath
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object13.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "effect/lib/pose.h"
#include "effect/effect_129_20E0.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/lib/emit.h"
#include "effect/effect_129_2FF8.h"
#include "battle/bc_object12.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A6930_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
} func_801A4260_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
} func_801A3638_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_801A68B0_arg0;

typedef struct func_801A38CC_ret {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ DVECTOR unk4;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ DVECTOR unkC;
    /** 0x10 */ u8 pad10[0x4];
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ struct func_801A38CC_ret *unk18;
} func_801A38CC_ret;

#define D_801DE5B8_STRUCT_UNK19C0_COUNT 256

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x2];
    /** 0x0E */ u16 unkE;
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ u8 pad58[0x4];
} func_801A3600_arg0;

#define FUNC_801A2FF8_SCREEN_WIDTH 320
#define FUNC_801A2FF8_SCREEN_HEIGHT 216

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_801A4D10_arg0_unk20;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 unk12;
    /** 0x13 */ u8 unk13;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ SVECTOR *unk18;
    /** 0x1C */ EffectMesh *unk1C;
    /** 0x20 */ func_801A4D10_arg0_unk20 unk20[16];
} func_801A4D10_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ func_801A38CC_ret *unk18;
    /** 0x1C */ func_801A38CC_ret *unk1C;
} func_801A3EF0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s32 unk18[68];
    /** 0x128 */ SVECTOR unk128;
    /** 0x130 */ u8 pad130[0xB8];
} func_801A36EC_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ s16 unkE;
    /** 0x010 */ BattleEffectSlot *unk10[3];
    /** 0x01C */ u8 unk1C[3];
    /** 0x01F */ u8 pad1F[0x1];
    /** 0x020 */ s16 unk20;
    /** 0x022 */ s16 unk22;
    /** 0x024 */ s16 unk24;
    /** 0x026 */ s16 unk26;
    /** 0x028 */ s16 unk28;
    /** 0x02A */ s16 unk2A;
    /** 0x02C */ s32 unk2C;
    /** 0x030 */ SVECTOR unk30;
    /** 0x038 */ s32 unk38[66];
    /** 0x140 */ s32 unk140[26];
    /** 0x1A8 */ s32 unk1A8[98];
} func_801A60A4_arg0;

typedef struct {
    /** 0x0000 */ func_801A3638_arg0 unk0[9];
    /** 0x00D8 */ func_801A36EC_arg0 unkD8[3];
    /** 0x0690 */ func_801A4D10_arg0 unk690[16];
    /** 0x0E90 */ func_801A3EF0_arg0 unkE90[64];
    /** 0x1690 */ func_801A60A4_arg0 unk1690[1];
    /** 0x19C0 */ func_801A38CC_ret unk19C0[D_801DE5B8_STRUCT_UNK19C0_COUNT];
    /** 0x35C0 */ s16 unk35C0[16];
    /** 0x35E0 */ s32 unk35E0;
    /** 0x35E4 */ BattleEffectSlot *unk35E4[3];
    /** 0x35F0 */ SVECTOR unk35F0[176];
    /** 0x3B70 */ u8 unk3B70[2][0x18000];
} D_801DE5B8_Struct;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
} func_801A5658_arg0_unk0_unk0;

#define FUNC_801A5658_ARG0_UNK0_UNK0_COUNT 2048

typedef struct {
    /** 0x0000 */ func_801A5658_arg0_unk0_unk0 unk0[FUNC_801A5658_ARG0_UNK0_UNK0_COUNT];
    /** 0x8000 */ s16 unk8000[1];
} func_801A5658_arg0_unk0;

typedef struct {
    /** 0x00 */ func_801A5658_arg0_unk0 *unk0;
    /** 0x04 */ EffectMesh *unk4;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u16 unk1C;
    /** 0x1E */ func_801A4D10_arg0_unk20 unk1E;
    /** 0x24 */ func_801A4D10_arg0_unk20 unk24;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ u8 pad2E[0x2];
    /** 0x30 */ SVECTOR *unk30;
} func_801A5658_arg0;

extern BattleSpriteAnim D_801A6F78;
extern EffectPoseModel D_801A7070;
extern EffectPoseModel D_801A8B20;
extern EffectPoseModel D_801A9750;
extern EffectPoseModel D_801A9F44;
extern func_801A68B0_arg0 D_801AA994;
extern func_801A68B0_arg0 D_801AC5BC;
extern u8 D_801AD7A8[][128];
extern u8 D_801AC884[];
extern u8 D_801AC9AC[];
extern s16 D_801AD2A8[];
extern func_800B2A84_List D_801ACB68;
extern D_801DE5B8_Struct D_801B5928;
extern s32 D_801DE548;
extern EffectAnimSet *D_801DE54C;
extern BattleEffectSlot *D_801DE550;
extern func_801A6930_arg0 D_801DE558;
extern MATRIX D_801DE578;
extern MATRIX D_801DE598;
extern D_801DE5B8_Struct *D_801DE5B8;
extern func_800B2A84_List D_801ACB38;
extern func_800B2A84_List D_801ACB28;
extern func_800B2A84_List D_801ACB48;
extern func_800B2A84_List D_801ACB58;
extern func_800B2A84_List D_801ACB18;
extern s16 D_801ACB78[][4];
extern s16 D_801ACB98[][4];
extern SVECTOR D_801ACBB8[];
extern SVECTOR D_801AC5C4[];
extern u16 D_801B1728[];
extern DVECTOR D_801B1928[];

s32 func_801A6930(func_801A6930_arg0 *arg0);
func_801A38CC_ret *func_801A38CC(s16 arg0, s32 arg1, s16 arg2, s32 arg3);
void *func_801A2FF8(func_801A3600_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3600(func_801A3600_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A3B30(func_801A38CC_ret *arg0, s16 arg1, s32 arg2);
s32 func_801A3EF0(func_801A3EF0_arg0 *arg0);
void func_801A4140(s16 *arg0, s32 arg1);
void func_801A422C(s16 *arg0, s32 arg1);
s32 func_801A60A4(func_801A60A4_arg0 *arg0);
void func_801A682C(s16 arg0, s16 arg1, MATRIX *arg2);
void func_801A5658(func_801A5658_arg0 *arg0);
void func_801A5930(func_801A5658_arg0 *arg0);
s16 func_801A5C30(func_801A5658_arg0 *arg0, s16 arg1, s16 arg2);
void func_801A5DC8(func_801A5658_arg0 *arg0, s16 arg1);
void func_801A5E98(struct EffectAttachment *arg0, SVECTOR *arg1, s32 arg2);
void func_801A4474(func_801A4260_arg0 *arg0);
void func_801A46BC(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
void func_801A4A64(EffectJoint *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, SVECTOR *arg4, SVECTOR *arg5);
s32 func_801A4D10(func_801A4D10_arg0 *arg0);
void func_801A5328(EffectMesh *arg0, s16 *arg1, SVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5);
void func_801A5440(func_801A5658_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_801A36EC(func_801A36EC_arg0 *arg0);
void func_801A5FC0(s32 *arg0, s32 arg1);

void *func_801A2FF8(func_801A3600_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    EffectEmitGouraudTexQuad *rec;
    EffectGouraudTexQuad *p;
    EffectGouraudTexQuad *poly;
    DR_TWIN *window;
    u32 *ot;
    s32 count;
    s32 i;
    s32 clip;
    u32 uv;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 u3;
    s32 *verts;
    s32 *data;

    data = arg0->unk24;
    count = *data;
    verts = arg0->unk20;
    arg0->unk24 = data + 1;
    rec = (EffectEmitGouraudTexQuad *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk38 = *(SVECTOR *)&verts[rec->idx0];
        arg0->unk40 = *(SVECTOR *)&verts[rec->idx1];
        arg0->unk48 = *(SVECTOR *)&verts[rec->idx2];
        arg0->unk50 = *(SVECTOR *)&verts[rec->idx3];
        gte_ldv3(&arg0->unk38, &arg0->unk40, &arg0->unk48);
        gte_rtpt();
        setlen(p, 12);
        p->rgb0 = rec->colour0;
        p->uv0.word = rec->uv0;
        p->uv1.word = rec->uv1;
        uv = rec->uv23;
        p->uv2.word = uv;
        p->uv3.word = uv >> 16;
        gte_stflg(&arg0->unk34);
        if (!(arg0->unk34 & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000))) {
            clip = 0;
            gte_stsxy3(&p->x0, &p->x1, &p->x2);
            gte_ldv0(&arg0->unk50);
            gte_rtps();
            if (p->x0 > FUNC_801A2FF8_SCREEN_WIDTH) {
                clip = EFFECT_CLIP_X0;
            }
            if (p->x1 > FUNC_801A2FF8_SCREEN_WIDTH) {
                clip |= EFFECT_CLIP_X1;
            }
            if (p->x2 > FUNC_801A2FF8_SCREEN_WIDTH) {
                clip |= EFFECT_CLIP_X2;
            }
            if (p->y0 > FUNC_801A2FF8_SCREEN_HEIGHT) {
                clip |= EFFECT_CLIP_Y0;
            }
            if (p->y1 > FUNC_801A2FF8_SCREEN_HEIGHT) {
                clip |= EFFECT_CLIP_Y1;
            }
            if (p->y2 > FUNC_801A2FF8_SCREEN_HEIGHT) {
                clip |= EFFECT_CLIP_Y2;
            }
            gte_stsxy(&p->x3);
            gte_avsz4();
            if (p->x3 > FUNC_801A2FF8_SCREEN_WIDTH) {
                clip |= EFFECT_CLIP_X3;
            }
            if (p->y3 > FUNC_801A2FF8_SCREEN_HEIGHT) {
                clip |= EFFECT_CLIP_Y3;
            }
            if ((clip & EFFECT_CLIP_QUAD_X) != EFFECT_CLIP_QUAD_X &&
                (clip & EFFECT_CLIP_QUAD_Y) != EFFECT_CLIP_QUAD_Y) {
                gte_stotz(&arg0->unk30);
                if (arg0->unk8 != 0) {
                    gte_ldfcb(arg0->unk4.r, arg0->unk4.g, arg0->unk4.b);
                    gte_ldrgb3(&rec->colour1, &rec->colour2, &rec->colour3);
                    gte_lddp(arg0->unk8);
                    gte_dpct();
                    gte_strgb3(&p->rgb1, &p->rgb2, &p->rgb3);
                    gte_ldrgb(&p->rgb0);
                    gte_dpcs();
                    gte_strgb(&p->rgb0);
                } else {
                    p->rgb1 = rec->colour1;
                    p->rgb2 = rec->colour2;
                    p->rgb3 = rec->colour3;
                }
                u0 = p->uv0.byte[1] + arg0->unkE;
                u1 = p->uv1.byte[1] + arg0->unkE;
                u2 = p->uv2.byte[1] + arg0->unkE;
                u3 = p->uv3.byte[1] + arg0->unkE;
                if ((u0 | u1 | u2 | u3) >= 256) {
                    p->uv0.byte[1] = u0 - arg0->unk18.w;
                    p->uv1.byte[1] = u1 - arg0->unk18.w;
                    p->uv2.byte[1] = u2 - arg0->unk18.w;
                    p->uv3.byte[1] = u3 - arg0->unk18.w;
                } else {
                    p->uv0.byte[1] = u0;
                    p->uv1.byte[1] = u1;
                    p->uv2.byte[1] = u2;
                    p->uv3.byte[1] = u3;
                }
                poly = p;
                p++;
                window = (DR_TWIN *)p;
                p = (EffectGouraudTexQuad *)(window + 1);
                ot = &arg1[arg0->unk30 >> arg2];
                setTexWindow(window, &arg0->unk10);
                addPrim(ot, window);
                addPrim(ot, poly);
                window = (DR_TWIN *)p;
                p = (EffectGouraudTexQuad *)(window + 1);
                setTexWindow(window, &arg0->unk18);
                addPrim(ot, window);
            }
        }
    }
    arg0->unk24 = (s32 *)rec;
    return p;
}

void *func_801A3600(func_801A3600_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *file = arg0->unk0;

    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 7;
    return func_801A2FF8(arg0, arg1, arg2, arg3);
}

s32 func_801A3638(func_801A3638_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    head = &D_801DE56C;
    prim->anim = &D_801A6F78;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC > 8 ? 2 : 0;
}

s32 func_801A36EC(func_801A36EC_arg0 *arg0) {
    func_801A2274_arg2 req;
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unkF];
    func_801A3638_arg0 *task;

    effectMatrixSetRotY(arg0->unk10.pad, &req.unk0);
    req.unk0.t[0] = arg0->unk10.vx;
    req.unk0.t[1] = arg0->unk10.vy;
    req.unk0.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = 0;
    req.unk24 = D_801DE5B8->unk35F0;
    effectPoseWalk(arg0->unk18, func_801A2274, (EffectDrawRequest *)&req);
    if (arg0->unkC < 9 && !(arg0->unkC & 1)) {
        task = func_800B2A84(&D_801ACB18, func_801A3638);
        if (task != NULL) {
            func_800B3960(slot, (rand() * slot->unk060.mesh->skeleton->count) >> 15, 0, &task->unk10);
            task->unkC = 0;
            task->unk10.pad = (rand() & 0x1FF) + 0x400;
        }
    }
    if (arg0->unkC == 16) {
        func_800BFE1C(&D_801DE54C->anims->parts[arg0->unkE]);
    }
    if (arg0->unkC >= 12 && !(arg0->unkC & 3)) {
        func_801A5328(slot->unk060.mesh, D_801ACB78[(arg0->unkC - 12) >> 2], &arg0->unk128, 12, 5, 0x800);
    }
    arg0->unkC++;
    return arg0->unkC > 0x17 ? 2 : 0;
}

func_801A38CC_ret *func_801A38CC(s16 arg0, s32 arg1, s16 arg2, s32 arg3) {
    func_801A38CC_ret *entry = D_801DE5B8->unk19C0;
    func_801A38CC_ret *ret;
    s32 i = D_801DE5B8_STRUCT_UNK19C0_COUNT;

    // The match needs a goto here; a loop statement makes gcc keep a second pointer into the entry.
next:
    if (entry->unk0 == -1) {
        ret = entry;
        ret->unk0 = arg0;
        ret->unk2 = arg1;
        ret->unk14 = arg2;
        ret->unk16 = arg3;
        ret->unk18 = NULL;
    } else {
        entry++;
        i--;
        if (i != 0) {
            goto next;
        }
        ret = NULL;
    }
    return ret;
}

void func_801A391C(func_801A38CC_ret *arg0, func_801A38CC_ret *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk8 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk8 < 0) {
            return;
        }
        dy = arg1->unk4.vx - arg0->unk4.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk4.vy - arg1->unk4.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801AD7A8[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk8 = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = (arg1->unk2 << 5) / (arg0->unk8 + 0x400);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unkC.vx = arg0->unk4.vx + dx;
    arg0->unk4.vx -= dx;
    arg0->unkC.vy = arg0->unk4.vy + dy;
    arg0->unk4.vy -= dy;
}

#ifdef NON_MATCHING
void func_801A3B30(func_801A38CC_ret *arg0, s16 arg1, s32 arg2) {
    DVECTOR step;
    SVECTOR pos;
    s32 flags;
    func_801A38CC_ret *entry = arg0;
    func_801A38CC_ret *next;
    SVECTOR *source;
    DVECTOR *turn;
    POLY_GT4 *poly;
    u32 *ot;
    s32 radius;
    s32 shade;
    s32 count;

    do {
        gte_SetRotMatrix(&D_801DE598);
        gte_ldtr(0, 0, 0);
        source = &D_801AC5C4[entry->unk0];
        gte_ldv0(source);
        gte_rt();
        gte_stsv(&pos);
        radius = D_801B1928[(source->pad & 0xFFE) >> 1].vx >> 4;
        turn = &D_801B1928[(source->pad + arg1) & 0xFFF];
        pos.vy -= (turn->vx * radius) >> 12;
        pos.vx += (turn->vy * radius) >> 12;
        gte_SetRotMatrix(&D_801DE578);
        gte_SetTransMatrix(&D_801DE578);
        gte_ldv0(&pos);
        gte_rtps();
        gte_stsxy(&entry->unk4);
        gte_stszotz(&entry->unk8);
        gte_stflg(&flags);
        if (flags & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            entry->unk8 = 0;
        }
        entry = entry->unk18;
    } while (entry != NULL);
    entry = arg0;
    func_801A391C(entry, entry->unk18, NULL, &step);
    // The match needs both loops to count down.
    count = arg2 - 2;
    entry = entry->unk18;
    while (--count != -1) {
        func_801A391C(entry, entry->unk18, &step, &step);
        entry = entry->unk18;
    }
    func_801A391C(entry, NULL, &step, NULL);
    count = arg2 - 1;
    entry = arg0;
    while (--count != -1) {
        next = entry->unk18;
        if (entry->unk8 > 0 && next->unk8 > 0) {
            poly = D_801DE56C;
            D_801DE56C = poly + 1;
            *(s32 *)&poly->x0 = *(s32 *)&entry->unk4;
            *(s32 *)&poly->x1 = *(s32 *)&entry->unkC;
            *(s32 *)&poly->u0 = 0x3CD4E048;
            *(s32 *)&poly->u1 = 0xB8E078;
            *(s16 *)&poly->u2 = -0x1FB8;
            *(s16 *)&poly->u3 = -0x1F88;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk4;
            *(s32 *)&poly->x3 = *(s32 *)&next->unkC;
            shade = entry->unk14 >> 4;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (shade << 16) | (shade << 8) | shade;
            shade = next->unk14 >> 4;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (shade << 16) | (shade << 8) | shade;
            ot = &D_800FA5E8->ot[(entry->unk8 + next->unk8) >> 5];
            addPrim(ot, poly);
        }
        entry = next;
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A3B30);
#endif

s32 func_801A3EF0(func_801A3EF0_arg0 *arg0) {
    func_801A38CC_ret *entry;
    s16 next;
    s32 value;
    s16 step;
    s32 i;

    // The match needs the count to go down.
    for (i = 4; i != 0; i--) {
        if (arg0->unk14 == NULL) {
            continue;
        }
        while (1) {
            next = *arg0->unk14++;
            value = next;
            if (value >= 0) {
                break;
            }
            func_801A4140(arg0->unk14, arg0->unkE);
            arg0->unk14 -= value + 1;
        }
        step = *arg0->unk14;
        if (step < 0) {
            step = arg0->unk14[-step];
        }
        if (step == 0x7FFF) {
            if (arg0->unkC < 4) {
                goto stop; // the match needs this jump into the test below
            }
            arg0->unk14 = NULL;
        }
        entry = func_801A38CC(value, arg0->unkE + ((rand() * arg0->unkE) >> 15), arg0->unk10, arg0->unk12);
        if (entry == NULL) {
        stop:
            entry = arg0->unk18;
            do {
                entry->unk0 = -1;
                entry = entry->unk18;
            } while (entry != NULL);
            return 2;
        }
        arg0->unk1C->unk18 = entry;
        arg0->unk1C = entry;
        arg0->unkC++;
    }
    entry = arg0->unk18;
    do {
        if (entry->unk14 > 0) {
            entry->unk14 += entry->unk16;
            if (entry->unk14 <= 0) {
                entry->unk14 = 0;
            }
        }
        entry = entry->unk18;
    } while (entry != NULL);
    if (arg0->unkC >= 2) {
        func_801A3B30(arg0->unk18, D_801DE5B8->unk1690[0].unk2A, arg0->unkC);
    }
    // The match needs a goto here; a loop statement swaps two registers.
next_entry:
    entry = arg0->unk18;
    if (entry->unk14 >= 17) {
        return 0;
    }
    if (entry->unk18->unk14 >= 17) {
        return 0;
    }
    entry->unk0 = -1;
    arg0->unk18 = entry->unk18;
    if (--arg0->unkC >= 2) {
        goto next_entry;
    }
    return 2;
}

void func_801A4140(s16 *arg0, s32 arg1) {
    s16 first;
    s16 depth;
    s16 step;
    func_801A38CC_ret *entry;
    func_801A3EF0_arg0 *task;

    depth = (rand() & 0x3FF) + (rand() & 0x1FF) + 0x100;
    step = -(depth >> 3);
    first = *arg0++;
    entry = func_801A38CC(first, arg1, depth, step);
    if (entry != NULL) {
        task = func_800B2A84(&D_801ACB48, func_801A3EF0);
        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            task->unk1C = entry;
            task->unk18 = entry;
            task->unk10 = depth;
            task->unk12 = step;
            task->unk14 = arg0;
            task->unkE = arg1;
            task->unkC = 1;
        }
    }
}

void func_801A422C(s16 *arg0, s32 arg1) {
    func_801A4140(&arg0[arg0[arg1 + 1]], 320);
}

void func_801A4260(func_801A4260_arg0 *arg0, func_801A4260_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk0.vz < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk0.vz < 0) {
            return;
        }
        dy = arg1->unk0.vx - arg0->unk0.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk0.vy - arg1->unk0.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801AD7A8[absX][absY];
        if (arg2 != NULL) {
            if (length == 0) {
                dx = arg3->vx = arg2->vx;
                dy = arg3->vy = arg2->vy;
            } else {
                stepX = (dx << 12) / length;
                stepY = (dy << 12) / length;
                dx = stepX + arg2->vx;
                dy = stepY + arg2->vy;
                arg3->vx = stepX;
                arg3->vy = stepY;
                if (dx == 0 && dy == 0) {
                    dx = stepX * 2;
                    dy = stepY * 2;
                }
                length = (dx * dx + dy * dy) >> 13;
                length = 0x4000 - length;
                dx = (dx * length) >> 13;
                dy = (dy * length) >> 13;
            }
        } else {
            if (length == 0) {
                arg0->unk0.vz = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = (arg1->unk0.pad << 5) / (arg0->unk0.vz + 0x400);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk8.vx = arg0->unk0.vx + dx;
    arg0->unk0.vx -= dx;
    arg0->unk8.vy = arg0->unk0.vy + dy;
    arg0->unk0.vy -= dy;
}

#ifdef NON_MATCHING
void func_801A4474(func_801A4260_arg0 *arg0) {
    DVECTOR step;
    func_801A4260_arg0 *point = arg0;
    func_801A4260_arg0 *next;
    POLY_GT4 *poly;
    u32 *ot;
    s32 depth;
    s32 shade;
    s32 i;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    for (i = 0; i < 16; i++, point++) {
        gte_ldv0(&point->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0);
        gte_stszotz(&depth);
        point->unk0.vz = depth;
    }
    point = &arg0[1];
    func_801A4260(arg0, point, NULL, &step);
    for (i = 0; i < 14; i++, point++) {
        func_801A4260(point, point + 1, &step, &step);
    }
    func_801A4260(point, NULL, &step, NULL);
    point = arg0;
    for (i = 0; i < 15; i++, point = next) {
        next = point + 1;
        if (point->unk0.vz > 0 && next->unk0.vz > 0) {
            poly = D_801DE56C;
            D_801DE56C = poly + 1;
            *(s32 *)&poly->x0 = *(s32 *)&point->unk0;
            *(s32 *)&poly->x1 = *(s32 *)&point->unk8;
            *(s32 *)&poly->u0 = 0x3CD4E048;
            *(s32 *)&poly->u1 = 0xB8E078;
            *(s16 *)&poly->u2 = -0x1FB8;
            *(s16 *)&poly->u3 = -0x1F88;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk0;
            *(s32 *)&poly->x3 = *(s32 *)&next->unk8;
            shade = point->unkE;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (shade << 16) | (shade << 8) | shade;
            shade = next->unkE;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (shade << 16) | (shade << 8) | shade;
            ot = &D_800FA5E8->ot[(point->unk0.vz + next->unk0.vz) >> 4];
            addPrim(ot, poly);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A4474);
#endif

#ifdef NON_MATCHING
void func_801A46BC(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR corners[3];
    VECTOR edge0;
    VECTOR edge1;
    VECTOR normal;
    VECTOR squares;
    s32 zeros;
    MATRIX *mtx;
    s32 largest;
    s32 length;
    s32 shift;
    s32 half;
    s32 i;

    for (i = 0; i < 3; i++) {
        mtx = &arg0[arg1[i].pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg1[i]);
        gte_rt();
        gte_stsv(&corners[i]);
    }
    edge0.vx = corners[0].vx - corners[1].vx;
    edge0.vy = corners[0].vy - corners[1].vy;
    edge0.vz = corners[0].vz - corners[1].vz;
    edge1.vx = corners[2].vx - corners[0].vx;
    edge1.vy = corners[2].vy - corners[0].vy;
    edge1.vz = corners[2].vz - corners[0].vz;
    gte_ldopv1(&edge0);
    gte_ldopv2(&edge1);
    gte_op0();
    gte_stlvnl(&normal);
    largest = ABS(normal.vx);
    if (largest < ABS(normal.vy)) {
        largest = ABS(normal.vy);
    }
    if (largest < ABS(normal.vz)) {
        largest = ABS(normal.vz);
    }
    gte_ldlzc(largest);
    // The middle of the three corners: 21845 is a third of 65536.
    arg2->vx = ((corners[0].vx + corners[1].vx + corners[2].vx) * 21845) >> 16;
    arg2->vy = ((corners[0].vy + corners[1].vy + corners[2].vy) * 21845) >> 16;
    arg2->vz = ((corners[0].vz + corners[1].vz + corners[2].vz) * 21845) >> 16;
    gte_stlzc(&zeros);
    if (zeros < 18) {
        zeros = 18 - zeros;
        normal.vx >>= zeros;
        normal.vy >>= zeros;
        normal.vz >>= zeros;
    }
    gte_ldlvl(&normal);
    gte_SQR(0);
    gte_stlvnl(&squares);
    length = squares.vx + squares.vy + squares.vz;
    gte_ldlzc(length);
    gte_nop();
    gte_nop();
    gte_stlzc(&zeros);
    zeros &= ~1;
    shift = zeros - 24;
    half = (31 - zeros) >> 1;
    if (shift <= 0) {
        shift = length >> (24 - zeros);
    } else {
        shift = length << shift;
    }
    length = (D_801B1728[shift] << half) >> 12;
    arg3->vx = (normal.vx << 12) / length;
    arg3->vy = (normal.vy << 12) / length;
    arg3->vz = (normal.vz << 12) / length;
}
#else
INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A46BC);
#endif

#ifdef NON_MATCHING
void func_801A4A64(EffectJoint *arg0, SVECTOR *arg1, s32 arg2, s32 arg3, SVECTOR *arg4, SVECTOR *arg5) {
    SVECTOR pos0;
    SVECTOR normal0;
    SVECTOR pos1;
    SVECTOR normal1;
    SVECTOR normal;
    VECTOR squares;
    s32 zeros;
    s32 frame;
    s32 weight;
    s32 length;
    s32 shift;
    s32 half;

    frame = (arg2 - 1) * arg3;
    weight = frame & (ONE - 1);
    arg1 += (frame >> 12) * 3;
    if (weight == 0) {
        func_801A46BC(arg0, arg1, arg4, arg5);
        return;
    }
    func_801A46BC(arg0, arg1, &pos0, &normal0);
    func_801A46BC(arg0, arg1 + 3, &pos1, &normal1);
    gte_lddp(ONE - weight);
    gte_ldsv(&pos0);
    gte_gpf1();
    gte_lddp(weight);
    gte_ldsv(&pos1);
    gte_gpl1();
    gte_stsv(arg4);
    gte_lddp(ONE - weight);
    gte_ldsv(&normal0);
    gte_gpf1();
    gte_lddp(weight);
    gte_ldsv(&normal1);
    gte_gpl1();
    gte_stsv(&normal);
    gte_ldsv(&normal);
    gte_SQR(0);
    gte_stlvnl(&squares);
    length = squares.vx + squares.vy + squares.vz;
    gte_ldlzc(length);
    gte_nop();
    gte_nop();
    gte_stlzc(&zeros);
    zeros &= ~1;
    shift = zeros - 24;
    half = (31 - zeros) >> 1;
    if (shift <= 0) {
        shift = length >> (24 - zeros);
    } else {
        shift = length << shift;
    }
    length = (D_801B1728[shift] << half) >> 12;
    arg5->vx = (normal.vx << 12) / length;
    arg5->vy = (normal.vy << 12) / length;
    arg5->vz = (normal.vz << 12) / length;
}
#else
INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A4A64);
#endif

s32 func_801A4D10(func_801A4D10_arg0 *arg0) {
    VECTOR unused; // the original stack frame has room for it
    SVECTOR from;
    SVECTOR to;
    SVECTOR fromSide;
    SVECTOR toSide;
    VECTOR diff;
    s32 zeros;
    EffectJoint *joints = arg0->unk1C->skeleton->joints;
    s16 *ends = arg0->unk14;
    func_801A4260_arg0 *points;
    func_801A4260_arg0 *point;
    func_801A4D10_arg0_unk20 *level;
    s32 length;
    s32 dist;
    s32 half;
    s32 value;
    s32 weight;
    s32 rest;
    s32 bend;
    s32 i;

    func_801A4A64(joints, &arg0->unk18[ends[0] * 3], ends[1], arg0->unkE, &from, &fromSide);
    func_801A4A64(joints, &arg0->unk18[ends[2] * 3], ends[3], arg0->unkE, &to, &toSide);
    diff.vx = to.vx - from.vx;
    diff.vy = to.vy - from.vy;
    diff.vz = to.vz - from.vz;
    gte_ldlvl(&diff);
    gte_SQR(0);
    gte_stlvnl(&diff);
    dist = diff.vx + diff.vy + diff.vz;
    gte_ldlzc(dist);
    gte_nop();
    gte_nop();
    gte_stlzc(&zeros);
    zeros &= ~1;
    value = zeros - 24;
    half = (31 - zeros) >> 1;
    if (value <= 0) {
        value = dist >> (24 - zeros);
    } else {
        value = dist << value;
    }
    dist = D_801B1728[value] << half;
    length = dist >> 12;
    dist >>= arg0->unk12;
    gte_lddp(dist);
    gte_ldsv(&fromSide);
    gte_gpf1();
    gte_stsv(&fromSide);
    gte_ldsv(&toSide);
    gte_gpf1();
    gte_stsv(&toSide);
    fromSide.vx += from.vx;
    fromSide.vy += from.vy;
    fromSide.vz += from.vz;
    toSide.vx += to.vx;
    toSide.vy += to.vy;
    toSide.vz += to.vz;
    points = func_800B3698(16 * sizeof(func_801A4260_arg0));
    points[0].unk0 = from;
    points[0].unk0.pad = arg0->unk20[0].unk0;
    points[0].unkE = arg0->unk20[0].unk2;
    points[15].unk0 = to;
    points[15].unk0.pad = arg0->unk20[15].unk0;
    points[15].unkE = arg0->unk20[15].unk2;
    point = &points[1];
    level = &arg0->unk20[1];
    for (i = 1; i < 15; point++, i++, level++) {
        SVECTOR fromBlend;
        SVECTOR toBlend;

        weight = (i << 12) / 15;
        rest = 0x1000 - weight;
        gte_lddp(rest);
        gte_ldsv(&from);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&fromSide);
        gte_gpl1();
        gte_stsv(&fromBlend);
        gte_lddp(weight);
        gte_ldsv(&to);
        gte_gpf1();
        gte_lddp(rest);
        gte_ldsv(&toSide);
        gte_gpl1();
        gte_stsv(&toBlend);
        gte_lddp(rest);
        gte_ldsv(&fromBlend);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&toBlend);
        gte_gpl1();
        gte_stsv(&point->unk0);
        point->unk0.pad = level->unk0;
        point->unkE = level->unk2;
    }
    point = &points[1];
    for (i = 1; i < 15; i++, point++) {
        bend = (D_801DE5B8->unk35C0[i] * length) >> 12;
        point->unk0.vx += ((rand() - 0x4000) * bend) >> 20;
        point->unk0.vy += ((rand() - 0x4000) * bend) >> 20;
        point->unk0.vz += ((rand() - 0x4000) * bend) >> 20;
    }
    func_801A4474(points);
    func_800B36B8(16 * sizeof(func_801A4260_arg0));
    arg0->unkE += arg0->unk10;
    if (arg0->unkE > 0x1000) {
        arg0->unkE = 0x1000;
        level = arg0->unk20;
        for (i = 0; i < 16; i++, level++) {
            level->unk2 -= (0x1400 - D_801DE5B8->unk35C0[i]) >> arg0->unk13;
            if (level->unk2 < 0) {
                level->unk2 = 0;
            }
        }
        arg0->unkC++;
        if (arg0->unkC >= 10) {
            return 2;
        }
    }
    return 0;
}

void func_801A5328(EffectMesh *arg0, s16 *arg1, SVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A4D10_arg0 *task = func_800B2A84(&D_801ACB38, func_801A4D10);
    func_801A4D10_arg0_unk20 *entry = task->unk20;
    s32 i;

    if (task != NULL) {
        task->unkC = 0;
        task->unkE = 0;
        task->unk12 = arg3;
        task->unk13 = arg4;
        task->unk10 = arg5;
        task->unk14 = arg1;
        task->unk18 = arg2;
        task->unk1C = arg0;
        for (i = 0; i < 16; i++) {
            entry->unk0 = (u32)(rsin(i * 2048 / 15) * 65) >> 10;
            entry->unk2 = 128;
            entry->unk4 = 0;
            entry++;
        }
    }
}

void func_801A5440(func_801A5658_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SVECTOR sum;
    SVECTOR *vertex;

    vertex = &arg0->unk0->unk0[arg1].unk8;
    sum = *vertex;
    vertex = &arg0->unk0->unk0[arg2].unk8;
    sum.vx += vertex->vx;
    sum.vy += vertex->vy;
    sum.vz += vertex->vz;
    vertex = &arg0->unk0->unk0[arg3].unk8;
    sum.vx += vertex->vx;
    sum.vy += vertex->vy;
    sum.vz += vertex->vz;
    if (arg4 < 0) {
        sum.vx /= 3;
        sum.vy /= 3;
        sum.vz /= 3;
    } else {
        vertex = &arg0->unk0->unk0[arg4].unk8;
        sum.vx += vertex->vx;
        sum.vy += vertex->vy;
        sum.vz += vertex->vz;
        sum.vx /= 4;
        sum.vy /= 4;
        sum.vz /= 4;
    }
    *arg0->unk14++ = sum.vx;
    *arg0->unk14++ = sum.vy;
    *arg0->unk14++ = sum.vz;
    *arg0->unk14++ = arg1;
    *arg0->unk14++ = arg2;
    *arg0->unk14++ = arg3;
}

void func_801A5658(func_801A5658_arg0 *arg0) {
    u32 *part;
    s16 *stream;
    u16 *prim;
    s32 parts;
    s32 groups;
    s32 group;
    s32 count;
    s32 index;
    u16 first;
    u16 second;
    u16 third;
    u16 fourth;

    arg0->unk14 = &arg0->unk0->unk8000[arg0->unk2C + 1];
    part = arg0->unk4->parts;
    parts = *part++;
    index = 0;
    for (arg0->unk18 = 0, arg0->unk1C = 0; arg0->unk18 < parts; arg0->unk18++) {
        arg0->unk1A = arg0->unk1C;
        stream = (s16 *)((u8 *)arg0->unk4->parts + *part++);
        groups = *stream++;
        for (group = 0; group < groups; group++) {
            stream++;
            count = *stream++;
            stream += count * 3;
            arg0->unk1C += count;
        }
        stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
        arg0->unk10 = *stream++;
        arg0->unk12 = *stream;
        stream += 5;
        prim = (u16 *)stream;
        while (--arg0->unk10 != 0xFFFF) {
            first = arg0->unk1A + (prim[0] & 0xFFF);
            second = arg0->unk1A + (prim[1] & 0xFFF);
            third = arg0->unk1A + (prim[2] & 0xFFF);
            arg0->unk0->unk8000[index] = arg0->unk14 - arg0->unk0->unk8000;
            func_801A5440(arg0, first, second, third, -1);
            index++;
            prim += 8;
        }
        while (--arg0->unk12 != 0xFFFF) {
            first = arg0->unk1A + (prim[0] & 0xFFF);
            second = arg0->unk1A + (prim[1] & 0xFFF);
            third = arg0->unk1A + (prim[2] & 0xFFF);
            fourth = arg0->unk1A + (prim[3] & 0xFFF);
            arg0->unk0->unk8000[index] = arg0->unk14 - arg0->unk0->unk8000;
            func_801A5440(arg0, first, second, third, fourth);
            index++;
            prim += 10;
        }
    }
    arg0->unk0->unk8000[index] = arg0->unk14 - arg0->unk0->unk8000;
}

void func_801A5930(func_801A5658_arg0 *arg0) {
    EffectMesh *mesh = arg0->unk4;
    func_801A5658_arg0_unk0_unk0 *point = arg0->unk0->unk0;
    u32 *part = mesh->parts;
    EffectJoint *joints = mesh->skeleton->joints;
    s32 parts = *part++;
    s16 *stream;
    s32 groups;
    s32 group;
    s32 count;
    s32 joint;

    arg0->unk1E.unk0 = arg0->unk1E.unk2 = arg0->unk1E.unk4 = 0x7FFF;
    arg0->unk24.unk0 = arg0->unk24.unk2 = arg0->unk24.unk4 = -0x8000;
    for (arg0->unk18 = 0, arg0->unk2C = 0; arg0->unk18 < parts; arg0->unk18++) {
        stream = (s16 *)((u8 *)arg0->unk4->parts + *part++);
        groups = *stream++;
        for (group = 0; group < groups; group++) {
            joint = *stream++;
            gte_SetRotMatrix(&joints[joint].mtx);
            gte_SetTransMatrix(&joints[joint].mtx);
            count = *stream++;
            // The match needs the count to go down.
            while (--count != -1) {
                point->unk0.vx = *stream++;
                point->unk0.vy = *stream++;
                point->unk0.vz = *stream++;
                point->unk0.pad = joint;
                gte_ldv0(&point->unk0);
                gte_rt();
                gte_stsv(&point->unk8);
                if (arg0->unk1E.unk0 > point->unk8.vx) {
                    arg0->unk1E.unk0 = point->unk8.vx;
                } else if (point->unk8.vx > arg0->unk24.unk0) {
                    arg0->unk24.unk0 = point->unk8.vx;
                }
                if (arg0->unk1E.unk2 > point->unk8.vy) {
                    arg0->unk1E.unk2 = point->unk8.vy;
                } else if (point->unk8.vy > arg0->unk24.unk2) {
                    arg0->unk24.unk2 = point->unk8.vy;
                }
                if (arg0->unk1E.unk4 > point->unk8.vz) {
                    arg0->unk1E.unk4 = point->unk8.vz;
                } else if (point->unk8.vz > arg0->unk24.unk4) {
                    arg0->unk24.unk4 = point->unk8.vz;
                }
                point++;
            }
        }
        stream = (s16 *)(((intrptr_t)stream + 3) & ~3);
        arg0->unk2C += *stream++;
        arg0->unk2C += *stream++;
    }
    arg0->unk24.unk0 -= arg0->unk1E.unk0;
    arg0->unk24.unk2 -= arg0->unk1E.unk2;
    arg0->unk24.unk4 -= arg0->unk1E.unk4;
    arg0->unk2A = arg0->unk24.unk0;
    if (arg0->unk2A < arg0->unk24.unk2) {
        arg0->unk2A = arg0->unk24.unk2;
    }
    if (arg0->unk24.unk4 > arg0->unk2A) {
        arg0->unk2A = arg0->unk24.unk4;
    }
    func_801A5658(arg0);
}

#ifdef NON_MATCHING
s16 func_801A5C30(func_801A5658_arg0 *arg0, s16 arg1, s16 arg2) {
    s16 *lists = arg0->unk0->unk8000;
    s16 *from = &lists[lists[arg1]];
    s16 *to;
    SVECTOR *delta = &arg0->unk8;
    VECTOR squares;
    s32 zeros;
    s32 shift;
    s32 half;
    s32 length;
    s16 best;
    s32 i;

    best = 0x7FFF;
    for (i = 0; i < arg0->unk2C; i++) {
        to = &lists[lists[i]];
        delta->vx = from[0] - to[0];
        delta->vy = from[1] - to[1];
        delta->vz = from[2] - to[2];
        gte_ldsv(delta);
        gte_SQR(0);
        gte_stlvnl(&squares);
        length = squares.vx + squares.vy + squares.vz;
        gte_ldlzc(length);
        gte_nop();
        gte_nop();
        gte_stlzc(&zeros);
        zeros &= ~1;
        shift = zeros - 24;
        half = (31 - zeros) >> 1;
        if (shift <= 0) {
            shift = length >> (24 - zeros);
        } else {
            shift = length << shift;
        }
        length = ((D_801B1728[shift] << half) >> 12) - arg2;
        if (length < 0) {
            length = -length;
        }
        if (length < best) {
            best = length;
            arg1 = i;
        }
    }
    return arg1;
}
#else
INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A5C30);
#endif

void func_801A5DC8(func_801A5658_arg0 *arg0, s16 arg1) {
    func_801A5658_arg0_unk0 *data = arg0->unk0;
    s16 *entry = &data->unk8000[data->unk8000[arg1]];

    arg0->unk30[0] = data->unk0[entry[3]].unk0;
    arg0->unk30[1] = data->unk0[entry[4]].unk0;
    arg0->unk30[2] = data->unk0[entry[5]].unk0;
    arg0->unk30 += 3;
}

void func_801A5E98(struct EffectAttachment *arg0, SVECTOR *arg1, s32 arg2) {
    func_801A5658_arg0 *work = func_800B3698(sizeof(func_801A5658_arg0));
    s16 first;
    s16 second;

    work->unk0 = D_801DE56C;
    work->unk4 = arg0->mesh;
    func_800BC420(arg0);
    func_801A5930(work);
    work->unk30 = arg1;
    // The match needs the count to go down.
    while (--arg2 != -1) {
        do {
            first = (rand() * work->unk2C) >> 15;
            second = func_801A5C30(work, first, ((rand() * work->unk2A) >> 16) + (work->unk2A >> 1) + (work->unk2A >> 2));
        } while (first == second);
        func_801A5DC8(work, first);
        func_801A5DC8(work, second);
    }
    func_800B36B8(sizeof(func_801A5658_arg0));
}

void func_801A5FC0(s32 *arg0, s32 arg1) {
    SVECTOR *vertex;
    SVECTOR *out;
    DVECTOR *angle;
    s32 scale;
    s32 count;

    arg0++;
    vertex = (SVECTOR *)(arg0 + 1);
    count = *arg0;
    out = D_801DE5B8->unk35F0;
    do {
        gte_ldv0(vertex);
        gte_rt();
        gte_stsv(out);
        scale = D_801B1928[(vertex->pad & 0xFFE) >> 1].vx >> 4;
        angle = &D_801B1928[(vertex->pad + arg1) & 0xFFF];
        out->vy -= (angle->vx * scale) >> 12;
        out->vx += (angle->vy * scale) >> 12;
        vertex++;
        out++;
        count--; // the match needs the count to go down
    } while (count != 0);
}

#ifdef NON_MATCHING
s32 func_801A60A4(func_801A60A4_arg0 *arg0) {
    func_801A2274_arg2 unused; // the original stack frame has room for it
    func_801A2274_arg2 req;
    BattleEffectSlot *slot;
    func_801A3600_arg0 *prim;
    func_801A36EC_arg0 *task;
    s32 fade;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 trails;
    u32 time;

    if (arg0->unkC < 4) {
        fade = arg0->unkC << 9;
        if (D_801DE548 < fade) {
            D_801DE548 = fade;
        }
    } else if (arg0->unkC >= 70) {
        fade = (73 - arg0->unkC) << 9;
        if (D_801DE548 < fade) {
            D_801DE548 = fade;
        }
    } else if (D_801DE548 < 0x800) {
        D_801DE548 = 0x800;
    }
    if (arg0->unkC < 20 && !(arg0->unkC & 1)) {
        func_801A5328(D_801DE550->unk060.mesh, D_801ACB98[(arg0->unkC >> 1) & 3], D_801ACBB8, 12, 7, 0x100);
    }
    func_800B3960(D_801DE550, 9, 0x2000, &arg0->unk30);
    time = arg0->unkC - 28;
    if (time < 45) {
        req.unk0.m[0][0] = req.unk0.m[1][1] = req.unk0.m[2][2] = ONE;
        req.unk0.m[0][1] = req.unk0.m[0][2] = req.unk0.m[1][0] = req.unk0.m[1][2] = req.unk0.m[2][0] =
            req.unk0.m[2][1] = 0;
        req.unk0.t[0] = arg0->unk30.vx;
        req.unk0.t[1] = arg0->unk30.vy;
        req.unk0.t[2] = arg0->unk30.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -128;
        req.unk24 = D_801DE5B8->unk35F0;
        effectPoseWalk(arg0->unk38, func_801A2274, (EffectDrawRequest *)&req);
        if (effectPoseWalk(arg0->unk140, func_801A2274, (EffectDrawRequest *)&req) == 0) {
            effectPoseInit(&D_801A9750, arg0->unk140, sizeof(arg0->unk140));
        }
        if (time < 33) {
            func_801A2274_arg2 turned;

            turned.unk0.t[0] = arg0->unk30.vx;
            turned.unk0.t[1] = arg0->unk30.vy;
            turned.unk0.t[2] = arg0->unk30.vz;
            effectMatrixSetRotY(D_801DE550->facing, &turned.unk0);
            CompMatrix(&D_800F02C8, &turned.unk0, &turned.unk0);
            turned.unk20 = 0;
            turned.unk24 = D_801DE5B8->unk35F0;
            effectPoseWalk(arg0->unk1A8, func_801A2274, (EffectDrawRequest *)&turned);
        }
    }
    time = arg0->unkC - 30;
    if (time < 43) {
        MATRIX m;
        SVECTOR from;
        MATRIX scale;
        SVECTOR to;
        SVECTOR pos;
        VECTOR dir;

        prim = func_800B3698(sizeof(func_801A3600_arg0));
        effectMatrixSetRotZ(arg0->unk28, &m);
        SetRotMatrix(&m);
        gte_ldtr(0, 0, 0);
        func_801A5FC0(&D_801AA994.unk0, arg0->unk2A);
        func_800B3960(arg0->unk10[arg0->unk20], 0xF1, 0, &from);
        func_800B3960(arg0->unk10[arg0->unk22], 0xF1, 0, &to);
        pos.vx = from.vx + (((to.vx - from.vx) * arg0->unk24) >> 12);
        pos.vy = from.vy + (((to.vy - from.vy) * arg0->unk24) >> 12);
        pos.vz = from.vz + (((to.vz - from.vz) * arg0->unk24) >> 12);
        if (time >= 5) {
            arg0->unk24 += arg0->unk26;
            if (arg0->unk24 >= 0x1000) {
                task = func_800B2A84(&D_801ACB28, func_801A36EC);
                if (task != NULL) {
                    task->unkC = 0;
                    task->unkE = arg0->unk1C[arg0->unk20];
                    slot = arg0->unk10[arg0->unk20];
                    task->unkF = slot - D_800EF2D0;
                    func_800B3960(slot, 0xF1, 0, &task->unk10);
                    task->unk10.vy = slot->unk024;
                    task->unk10.pad = ratan2(from.vx - arg0->unk30.vx, from.vz - arg0->unk30.vz);
                    func_801A5E98(&slot->unk060, &task->unk128, 4);
                    D_801DE5B8->unk35E4[D_801DE5B8->unk35E0++] = slot;
                    effectPoseInit(&D_801A8B20, task->unk18, sizeof(task->unk18));
                }
                arg0->unk24 -= 0x1000;
                arg0->unk20 = arg0->unk22;
                if (++arg0->unk22 >= arg0->unkE) {
                    arg0->unk22 = arg0->unkE - 1;
                }
            }
        }
        if (time < 8) {
            prim->unk8 = ONE - rsin((time << 10) / 8);
            *(s32 *)&prim->unk4 = 0;
        } else if (time >= 36) {
            prim->unk8 = rsin(((time - 35) << 10) / 8);
            *(s32 *)&prim->unk4 = 0;
        } else {
            prim->unk8 = 0;
        }
        dx = pos.vx - arg0->unk30.vx;
        dy = pos.vy - arg0->unk30.vy;
        dz = pos.vz - arg0->unk30.vz;
        scale.m[2][2] = arg0->unk2C = SquareRoot0(dx * dx + dy * dy + dz * dz) + 0x200;
        scale.m[0][0] = scale.m[1][1] = ONE;
        scale.m[0][1] = scale.m[0][2] = scale.m[1][0] = scale.m[1][2] = scale.m[2][0] = scale.m[2][1] = 0;
        dir.vx = dx;
        dir.vy = -dy;
        dir.vz = -dz;
        func_800B51F8(&dir, &m);
        MulMatrix(&m, &scale);
        m.t[0] = arg0->unk30.vx;
        m.t[1] = arg0->unk30.vy;
        m.t[2] = arg0->unk30.vz;
        CompMatrix(&D_800F02C8, &m, &D_801DE578);
        SetRotMatrix(&D_801DE578);
        SetTransMatrix(&D_801DE578);
        prim->unk18.w = prim->unk10.w = prim->unk10.h = 0x100;
        prim->unk18.h = 0x80;
        prim->unkE = (time * 16) & 0x7F;
        prim->unk0 = &D_801AA994.unk0;
        prim->unk18.x = prim->unk18.y = prim->unk10.x = prim->unk10.y = 0;
        prim->unk20 = (s32 *)D_801DE5B8->unk35F0;
        D_801DE56C = func_801A3600(prim, D_800FA5E8->ot, 2, D_801DE56C);
        func_800B36B8(sizeof(func_801A3600_arg0));
        if (!(time & 1)) {
            func_801A422C(D_801AD2A8, (rand() * D_801AD2A8[0]) >> 15);
        }
    }
    effectMatrixSetRotZ(-arg0->unk28, &D_801DE598);
    trails = func_800B2B68(&D_801ACB48);
    if (arg0->unkC == 0) {
        func_800C4764(D_801AC9AC, 0, 0x80);
    }
    arg0->unk28 -= 100;
    arg0->unk2A += 200;
    if (arg0->unkC >= 73 && trails == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_129/nonmatchings/effect_129_2FF8", func_801A60A4);
#endif

void func_801A682C(s16 arg0, s16 arg1, MATRIX *arg2) {
    s32 *words = (s32 *)arg2;
    s32 i;
    s32 sine;
    s32 cosine;

    // The match needs the count to go down.
    for (i = 5; i != 0; i--) {
        *words++ = 0;
    }
    sine = rsin(arg0);
    cosine = rcos(arg0);
    arg2->m[2][0] = sine;
    arg2->m[0][0] = cosine;
    arg2->m[1][1] = arg1;
    arg2->m[0][2] = -sine;
    arg2->m[2][2] = cosine;
}

void func_801A68B0(func_801A68B0_arg0 *arg0) {
    SVECTOR *v = &arg0->unk8[2];
    s32 max = v->vz;
    s32 min = max;
    s32 i = arg0->unk4 - 1;

    do {
        if (v->vz < min) {
            min = v->vz;
        } else if (v->vz > max) {
            max = v->vz;
        }
        i--;
        v++;
    } while (i != 0);
    max -= min;
    i = arg0->unk4;
    v = arg0->unk8;
    do {
        v->pad = (v->vz << 12) / max;
        i--;
        v++;
    } while (i != 0);
}

s32 func_801A6930(func_801A6930_arg0 *arg0) {
    func_801A60A4_arg0 *task;
    func_801A38CC_ret *entry;
    BattleEffectSlot *slot;
    u8 order;
    s32 breaths;
    s32 trails;
    s32 parts;
    s32 sprites;
    s32 i;
    s32 j;
    s32 k;

    if (arg0->unk10) {
        arg0->unk10 = 0;
        D_801DE56C = D_801DE5B8->unk3B70[0];
    } else {
        arg0->unk10 = 1;
        D_801DE56C = D_801DE5B8->unk3B70[1];
    }
    D_801DE548 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801ACB58, D_801DE5B8->unk1690, sizeof(D_801DE5B8->unk1690[0]), 1);
            func_800B2A00(&D_801ACB48, D_801DE5B8->unkE90, sizeof(D_801DE5B8->unkE90[0]), 64);
            func_800B2A00(&D_801ACB38, D_801DE5B8->unk690, sizeof(D_801DE5B8->unk690[0]), 16);
            func_800B2A00(&D_801ACB28, D_801DE5B8->unkD8, sizeof(D_801DE5B8->unkD8[0]), 3);
            func_800B2A00(&D_801ACB18, D_801DE5B8->unk0, sizeof(D_801DE5B8->unk0[0]), 9);
            effectFillWords((s32 *)D_801DE5B8->unk19C0, 0, sizeof(D_801DE5B8->unk19C0) / 4);
            // The match needs the count to go down.
            for (i = D_801DE5B8_STRUCT_UNK19C0_COUNT, entry = D_801DE5B8->unk19C0; i != 0; i--, entry++) {
                entry->unk0 = -1;
            }
            for (i = 0; i < 16; i++) {
                D_801DE5B8->unk35C0[i] = rsin(i * 2048 / 15);
            }
            task = func_800B2A84(&D_801ACB58, func_801A60A4);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            effectPoseInit(&D_801A7070, task->unk38, sizeof(task->unk38));
            effectPoseInit(&D_801A9750, task->unk140, sizeof(task->unk140));
            effectPoseInit(&D_801A9F44, task->unk1A8, sizeof(task->unk1A8));
            task->unkE = D_801DE54C->anims->unk010;
            for (j = 0; j < task->unkE; j++) {
                task->unk1C[j] = j;
                task->unk10[j] = &D_800EF2D0[D_801DE54C->anims->parts[j].half[0].unk0];
            }
            for (j = 0; j < task->unkE - 1; j++) {
                for (k = j + 1; k < task->unkE; k++) {
                    if (task->unk10[j]->pos.vx > task->unk10[k]->pos.vx) {
                        slot = task->unk10[j];
                        task->unk10[j] = task->unk10[k];
                        task->unk10[k] = slot;
                        order = task->unk1C[j];
                        task->unk1C[j] = task->unk1C[k];
                        task->unk1C[k] = order;
                    }
                }
            }
            if (task->unkE >= 2) {
                task->unk22 = 1;
            } else {
                task->unk22 = 0;
            }
            task->unk26 = task->unkE * 4096 / 33;
            func_801A68B0(&D_801AA994);
            func_801A68B0(&D_801AC5BC);
            D_801DE5B8->unk35E0 = 0;
            D_801DE5B8->unk35E4[0] = D_801DE5B8->unk35E4[1] = D_801DE5B8->unk35E4[2] = NULL;
        }
    }
    if (arg0->unkF) {
        breaths = func_800B2B68(&D_801ACB58);
        if (D_801DE5B8->unk35E4[0] != NULL) {
            func_800BD1B4(&D_801DE5B8->unk35E4[0]->unk060, &D_801DE5B8->unk35E4[0]->mtx);
        }
        if (D_801DE5B8->unk35E4[1] != NULL) {
            func_800BD1B4(&D_801DE5B8->unk35E4[1]->unk060, &D_801DE5B8->unk35E4[1]->mtx);
        }
        if (D_801DE5B8->unk35E4[2] != NULL) {
            func_800BD1B4(&D_801DE5B8->unk35E4[2]->unk060, &D_801DE5B8->unk35E4[2]->mtx);
        }
        func_800BD1B4(&D_801DE550->unk060, &D_801DE550->mtx);
        trails = func_800B2B68(&D_801ACB38);
        if (D_801DE5B8->unk35E4[0] != NULL) {
            func_800BC420(&D_801DE5B8->unk35E4[0]->unk060);
        }
        if (D_801DE5B8->unk35E4[1] != NULL) {
            func_800BC420(&D_801DE5B8->unk35E4[1]->unk060);
        }
        if (D_801DE5B8->unk35E4[2] != NULL) {
            func_800BC420(&D_801DE5B8->unk35E4[2]->unk060);
        }
        func_800BC420(&D_801DE550->unk060);
        parts = func_800B2B68(&D_801ACB28);
        sprites = func_800B2B68(&D_801ACB18);
    }
    func_800C6DB4(D_801DE548, 0);
    if (arg0->unkF && breaths == 0 && trails == 0 && parts == 0 && sprites == 0) {
        return 2;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A6EA8(EffectAnimSet *arg0) {
    func_801A6930_arg0 *task;

    func_800BB084(&D_801B5928);
    D_801DE5B8 = &D_801B5928;
    D_801DE54C = arg0;
    D_801DE550 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801ACB68, &D_801DE558, sizeof(D_801DE558), 1);
    task = func_800B2A84(&D_801ACB68, func_801A6930);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC884);
    return &D_801ACB68;
}
