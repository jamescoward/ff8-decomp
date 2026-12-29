#include "common.h"
#include "effect/effect_314_32D0.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object16.h"

POLY_F4 *func_801A6DA4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4);

typedef struct {
    /** 0x0 */ SVECTOR unk0;
    /** 0x8 */ SVECTOR unk8;
} func_801A4120_arg1;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ u8 pad20[0x20];
    /** 0x40 */ VECTOR unk40;
    /** 0x50 */ SVECTOR unk50;
    /** 0x58 */ SVECTOR unk58;
} func_801A4120_work;

extern BattleEffectSlot *D_801A8C28;

extern s32 D_801A8C74;

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A32D0);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A3CA0);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A3E50);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A3FF0);

static void func_801A4120(struct EffectAttachment *arg0, func_801A4120_arg1 *arg1) {
    MATRIX rotations[80];
    VECTOR scales[80];
    func_801A4120_work *work = func_800B3698(sizeof(func_801A4120_work));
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
    func_800B36B8(sizeof(func_801A4120_work));
}

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4554);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4B48);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4D8C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A4EE4);

void func_801A50D4(s32 arg0, s32 arg1, SVECTOR *arg2) {
    SVECTOR pos;
    EffectJoint *parent;
    EffectJoint *joints = D_801A8C28->unk060.mesh->skeleton->joints;
    EffectJoint *joint = &joints[arg0];

    *(s32 *)&pos = 0; // vx and vy
    if (joint->unk000 >= 0) {
        parent = joints + joint->unk000;
        pos.vz = parent->unk002 * arg1 >> 12;
    } else {
        pos.vz = 0;
    }
    SetRotMatrix(&joint->mtx);
    SetTransMatrix(&joint->mtx);
    gte_ldv0(&pos);
    gte_rt();
    gte_stsv(arg2);
}

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A51AC);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5258);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5344);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5384);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5758);

static s32 func_801A592C(void) {

    D_801A8C74 = (D_801A8C74 * 128 - D_801A8C74 - D_801A8C74 - D_801A8C74 + 14) & 0x7FFF;
    return D_801A8C74;
}

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5958);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A59C0);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5A28);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A5AC8);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6294);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A64B4);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A657C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6718);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A67C8);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A6D18);

POLY_F4 *func_801A6DA4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

static POLY_F4 *func_801A6E60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, POLY_F4 *arg6) {
    s32 last;

    if (arg0 >= arg4) {
        last = arg4 - 1;
        return func_801A6DA4(arg1, arg2, arg3, ONE - ((arg0 - last) << 12) / arg5, arg6);
    }
    return func_801A6DA4(arg1, arg2, arg3, ((arg0 + 1) << 12) / arg4, arg6);
}

static void *func_801A6EE8(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A72D4);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A744C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A74E8);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A7D1C);

INCLUDE_ASM("asm/ovl/effect_314/nonmatchings/effect_314_32D0", func_801A8024);
