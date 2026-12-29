#include "common.h"
#include "effect/effect_290_3408.h"
#include "effect/gte_func_801A459C.h"
#include "psxsdk/inline_c.h"

void func_801A52B4(s32 arg0, MATRIX *arg1);

static void func_801A5240(s32 arg0, s16 arg1, MATRIX *arg2);

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ SVECTOR unk8;
} func_801A3CC8_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x20];
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ SVECTOR unk58;
} func_801A3CC8_work;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801AA760_Entry;

extern D_801AA760_Entry D_801AA760[];

#define FUNC_801A3B70_POINT_UNK6_FLAG_10 0x10

#define FUNC_801A3B70_POINT_UNK6_FLAG_8 0x8

#define FUNC_801A3B70_POINT_UNK6_FLAG_4 0x4

#define FUNC_801A3B70_POINT_UNK6_FLAG_2 0x2

#define FUNC_801A3B70_POINT_UNK6_FLAG_1 0x1

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ u8 unk6;
    /** 0x07 */ u8 unk7;
} func_801A3B70_point;

typedef struct {
    /** 0x00 */ u8 pad00[0x0C - 0x00];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ func_801A3B70_point unk1C;
} func_801A3B70_arg2;

extern s32 D_801AA754;

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A3408);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A393C);

void func_801A3B70(s16 **arg0, func_801A3B70_point **arg1, func_801A3B70_arg2 *arg2, u8 arg3) {
    s16 *vertex = *arg0;
    func_801A3B70_point *point = *arg1;
    s32 count = *vertex++;

    // An ascending loop doesn't match.
    while (--count != -1) {
        gte_func_801A459C(vertex);
        gte_rtps();
        vertex += 3;
        gte_stsxy(&arg2->unk1C.unk0);
        gte_stszotz(&arg2->unk1C.unk4);
        if (arg2->unk1C.unk4 <= 0) {
            point->unk6 = FUNC_801A3B70_POINT_UNK6_FLAG_10;
        } else {
            arg2->unk1C.unk6 = 0;
            arg2->unk1C.unk7 = arg3;
            if (arg2->unk1C.unk0 < arg2->unkC) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_1;
            } else if (arg2->unk1C.unk0 >= arg2->unk10) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_2;
            }
            if (arg2->unk1C.unk2 < arg2->unkE) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_4;
            } else if (arg2->unk1C.unk2 >= arg2->unk12) {
                arg2->unk1C.unk6 |= FUNC_801A3B70_POINT_UNK6_FLAG_8;
            }
            *point = arg2->unk1C;
        }
        point++;
    }
    *arg0 = vertex;
    *arg1 = point;
}

static void func_801A3CC8(struct EffectAttachment *arg0, func_801A3CC8_arg1 *arg1) {
    MATRIX rotations[80];
    VECTOR scales[80];
    func_801A3CC8_work *work = func_800B3698(sizeof(func_801A3CC8_work));
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joints;
    EffectJoint *joint;
    EffectJoint *parent;
    VECTOR *scale;
    s32 index;
    s32 i;

    joints = skeleton->joints;
    if (!(*(u16 *)skeleton & 0x100)) {
        for (i = 0; i < skeleton->count; i++) {
            joint = &joints[i];
            work->unk58.vx = joint->unk004.vx + arg1[i].unk8.vx;
            work->unk58.vy = joint->unk004.vy + arg1[i].unk8.vy;
            work->unk58.vz = joint->unk004.vz + arg1[i].unk8.vz;
            RotMatrixYXZ(&work->unk58, &work->unk0);
            if (joint->unk000 == -1) {
                work->unk40.vx = work->unk40.vy = work->unk40.vz = skeleton->unk002;
                ScaleMatrix(&work->unk0, &work->unk40);
                joint->mtx = work->unk0;
                joint->mtx.t[0] = (skeleton->unk008 * skeleton->unk002) >> 8;
                joint->mtx.t[1] = (skeleton->unk00A * skeleton->unk002) >> 8;
                joint->mtx.t[2] = (skeleton->unk00C * skeleton->unk002) >> 8;
            } else {
                parent = &joints[joint->unk000];
                work->unk0.t[0] = 0;
                work->unk0.t[1] = 0;
                work->unk0.t[2] = parent->unk002;
                CompMatrix(&parent->mtx, &work->unk0, &joint->mtx);
            }
        }
    } else {
        for (i = 0; i < skeleton->count; i++) {
            joint = &joints[i];
            work->unk58.vx = joint->unk004.vx + arg1[i].unk8.vx;
            work->unk58.vy = joint->unk004.vy + arg1[i].unk8.vy;
            work->unk58.vz = joint->unk004.vz + arg1[i].unk8.vz;
            RotMatrixYXZ(&work->unk58, &work->unk0);
            index = joint->unk000;
            if (index == -1) {
                work->unk40.vx = work->unk40.vy = work->unk40.vz = skeleton->unk002;
                func_800BC3B8(&work->unk0, &work->unk40, &rotations[i]);
                scales[i].vx = joint->unk004.pad * 4;
                scales[i].vy = joint->unk00C * 4;
                scales[i].vz = joint->unk00E * 4;
                func_800BC3B8(&rotations[i], &scales[i], &joint->mtx);
                joint->mtx.t[0] = (skeleton->unk008 * skeleton->unk002) >> 8;
                joint->mtx.t[1] = (skeleton->unk00A * skeleton->unk002) >> 8;
                joint->mtx.t[2] = (skeleton->unk00C * skeleton->unk002) >> 8;
            } else {
                parent = &joints[index];
                work->unk50.vx = 0;
                work->unk50.vy = 0;
                work->unk50.vz = parent->unk002;
                ApplyMatrix(&parent->mtx, &work->unk50, &work->unk40);
                joint->mtx.t[0] = work->unk40.vx + parent->mtx.t[0];
                joint->mtx.t[1] = work->unk40.vy + parent->mtx.t[1];
                joint->mtx.t[2] = work->unk40.vz + parent->mtx.t[2];
                MulMatrix0(&rotations[index], &work->unk0, &rotations[i]);
                scale = &scales[index];
                scales[i].vx = (scale->vx * joint->unk004.pad) >> 10;
                scales[i].vy = (scale->vy * joint->unk00C) >> 10;
                scales[i].vz = (scale->vz * joint->unk00E) >> 10;
                func_800BC3B8(&rotations[i], &scales[i], &joint->mtx);
            }
        }
    }
    func_800B36B8(sizeof(func_801A3CC8_work));
}

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A40FC);

static s32 func_801A42C8(void) {

    D_801AA754 = (D_801AA754 * 128 - D_801AA754 - D_801AA754 - D_801AA754 + 14) & 0x7FFF;
    return D_801AA754;
}

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A42F4);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A43DC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4444);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4800);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4BCC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4DF0);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A4E78);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5120);

static void func_801A5240(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801AA760_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801AA760[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A52B4);

static void func_801A5308(s16 arg0, s16 arg1, s16 arg2, MATRIX *arg3) {
    MATRIX a;
    MATRIX b;

    func_801A5240(arg0, arg2, &a);
    func_801A52B4(arg1, &b);
    gte_MulMatrix0(&a, &b, arg3);
}

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5454);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A57EC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5880);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5B10);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A5BF8);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A60D4);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A614C);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6238);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6324);

static void *func_801A63F0(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & (0x20000 | 0x40000))) {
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
            addPrim(&arg1[arg2], p);
            p++;
        }
    }
    return p;
}

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A67DC);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6938);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A69E0);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A6E2C);

INCLUDE_ASM("asm/ovl/effect_290/nonmatchings/effect_290_3408", func_801A7204);
