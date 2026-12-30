/**
 * @file effect_112_0D38.c
 * @brief Meteor Barret (Zell's Finisher)
 */
#include "common.h"
#include "effect/effect_112_0D38.h"
#include "battle/bc_object10.h"
#include "battle/bc_object12.h"
#include "battle/bc_object12b.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "battle/bc_object16.h"
#include "effect/lib/fill.h"
#include "effect/lib/interpolate.h"
#include "effect/lib/pose.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"

extern s32 D_801A6F9C[];
extern s16 D_801ECD7C;
extern s16 D_801ECD7E;
extern func_800B2A84_List D_801BB858;
extern D_801ECDAC_Struct D_801BB868;
extern EffectAnimSet *D_801ECD80;
extern BattleEffectSlot *D_801ECD84;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1]; // unk4 of them
} func_801A15AC_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
} func_801A2EEC_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8[1]; // byte offsets from the start of the model, one per mesh
} func_801A0D38_model;

typedef struct {
    /** 0x00 */ func_801A0D38_model *unk0;
} func_801A0D38_arg0;

#define FUNC_801A0D38_ARG2_UNKC_FLAG_10000000 0x10000000
#define FUNC_801A0D38_ARG2_UNKC_FLAG_20000000 0x20000000
#define FUNC_801A0D38_ARG2_UNKC_FLAG_40000000 0x40000000

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ MATRIX *unk8;
    /** 0x0C */ s32 *unkC;
    /** 0x10 */ SVECTOR *unk10;
} func_801A0D38_arg2;

extern func_801A15AC_arg0 D_801A5694;
extern func_801A2EEC_arg0 D_801ECD8C;

extern func_800B3B54_arg2 D_801A3384;
extern BattleSpriteAnim D_801A53BC;
extern BattleSpriteAnim D_801A5500;
extern EffectPoseModel D_801A718C;
extern EffectPoseModel D_801A7D8C;
extern EffectPoseModel D_801AA520;
extern EffectPoseModel D_801AB178;
extern EffectPoseModel D_801B1760;
extern EffectPoseModel D_801B43F0;
extern EffectPoseModel D_801B8A94;
extern EffectPoseModel D_801B9B2C;
extern u8 D_801BAD14[];
extern u8 D_801BB3C0[];
extern u8 D_801BB614[];
extern CVECTOR D_801BB814;
extern func_800B2A84_List D_801BB818;
extern func_800B2A84_List D_801BB828;
extern func_800B2A84_List D_801BB838;
extern func_800B2A84_List D_801BB848;
extern s32 D_801ECC88[];
extern s32 D_801ECC90[];
extern s32 D_801ECCA8[];
extern s32 D_801ECCD8[];
extern s32 D_801ECD04[];
extern s32 D_801ECD0C[];
extern s32 D_801ECD4C[];
extern SVECTOR D_801ECD5C[4];

void func_801A0D38(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);
void *func_801A1130(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, POLY_F4 *arg5);
s32 func_801A1790(func_801A1790_arg0 *arg0);
s32 func_801A2EEC(func_801A2EEC_arg0 *arg0);

#ifdef NON_MATCHING
void func_801A0D38(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2) {
    // EffectPartFn fixes the parameter types, but the pose state starts with a pointer to the
    // model, and the request starts with a position instead of a pointer to a matrix.
    func_801A0D38_arg0 *pose = (func_801A0D38_arg0 *)arg0;
    func_801A0D38_arg2 *req = (func_801A0D38_arg2 *)arg2;
    BattleEffectPrim *prim;
    func_801A0D38_model *model;
    EffectVertexAnim *anim;
    SVECTOR *verts;
    MATRIX m;
    VECTOR scale;

    if (req->unkC[arg1->index] < 0) {
        return;
    }
    // The first two scale halves and the four colour bytes are read a word at a time.
    if ((*(s32 *)arg1->scale | arg1->scale[2]) == 0) {
        return;
    }
    if (arg1->depth >= ONE && *(u32 *)&arg1->colour == 0) {
        return;
    }
    prim = func_800B3698(sizeof(BattleEffectPrim));
    model = pose->unk0;
    anim = (EffectVertexAnim *)((u8 *)model + model->unk8[arg1->mesh]);
    prim->dispatch = (s32 *)anim;
    if (arg1->frameA == arg1->frameB) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == 0) {
        if (arg1->frameA == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameA * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else if (arg1->weight == ONE) {
        if (arg1->frameB == 0) {
            verts = anim->frames;
        } else {
            verts = &anim->frames[arg1->frameB * anim->count];
        }
        prim->unk04 = (s32 *)verts;
    } else {
        // The match needs anim read back from the primitive here.
        effectInterpolateFrames((EffectVertexAnim *)prim->dispatch, arg1->frameA, arg1->frameB, arg1->weight, req->unk10);
        prim->unk04 = (s32 *)req->unk10;
    }
    RotMatrixYXZ((SVECTOR *)arg1->rot, &m);
    if (req->unkC[arg1->index] & FUNC_801A0D38_ARG2_UNKC_FLAG_20000000) {
        m.t[0] = arg1->pos[0];
        m.t[1] = arg1->pos[1];
        m.t[2] = arg1->pos[2];
        CompMatrix(req->unk8, &m, &m);
    } else {
        m.t[0] = req->unk0.vx + arg1->pos[0];
        m.t[1] = req->unk0.vy + arg1->pos[1];
        m.t[2] = req->unk0.vz + arg1->pos[2];
        if (req->unkC[arg1->index] & FUNC_801A0D38_ARG2_UNKC_FLAG_10000000) {
            ApplyMatrixLV(&D_800F02C8, (VECTOR *)m.t, (VECTOR *)m.t);
            m.t[0] += D_800F02C8.t[0];
            m.t[1] += D_800F02C8.t[1];
            m.t[2] += D_800F02C8.t[2];
        } else {
            CompMatrix(&D_800F02C8, &m, &m);
        }
    }
    if (req->unkC[arg1->index] & FUNC_801A0D38_ARG2_UNKC_FLAG_40000000) {
        VectorNormal((VECTOR *)m.t, &scale);
        m.t[0] -= scale.vx * req->unk0.pad >> 13;
        m.t[1] -= scale.vy * req->unk0.pad >> 13;
        m.t[2] -= scale.vz * req->unk0.pad >> 13;
    }
    if (*(s32 *)arg1->scale != ((ONE << 16) | ONE) || arg1->scale[2] != ONE) {
        scale.vx = arg1->scale[0];
        scale.vy = arg1->scale[1];
        scale.vz = arg1->scale[2];
        ScaleMatrix(&m, &scale);
    }
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->flags = (u16)req->unkC[arg1->index] | BATTLE_EFFECT_PRIM_FLAG_UNK2000;
    prim->depth = arg1->depth;
    if (prim->depth != 0) {
        prim->flags |= BATTLE_EFFECT_PRIM_FLAG_UNK40 | BATTLE_EFFECT_PRIM_FLAG_UNK80;
        prim->unk08.word = *(u32 *)&arg1->colour;
    }
    D_801ECDA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801ECDA8);
    func_800B36B8(sizeof(BattleEffectPrim));
}
#else
INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A0D38);
#endif

#ifdef NON_MATCHING
void *func_801A1130(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, POLY_F4 *arg5) {
    s32 left = arg4 - arg3;
    s32 r;
    s32 g;
    s32 b;

    if (left <= 0) {
        return arg5;
    }
    r = arg0 * left / arg4;
    g = arg1 * left / arg4;
    b = arg2 * left / arg4;
    arg5->y0 = arg5->y1 = arg5->x2 = arg5->x0 = 0;
    arg5->x1 = arg5->x3 = 320;
    arg5->y2 = arg5->y3 = 216;
    setPolyF4(arg5);
    setSemiTrans(arg5, 1);
    setRGB0(arg5, r, g, b);
    addPrim(&D_800FA5E8->frontOT[3], arg5);
    return arg5 + 1;
}
#else
INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1130);
#endif

static void func_801A1238(s16 arg0, MATRIX *arg1) {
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

static s32 func_801A12AC(func_801A12AC_arg0 *arg0) {
    BattleSpritePrim *prim;
    s32 result;

    func_800C96E4(&arg0->unk10, arg0->unk10.pad, -(arg0->unk10.pad >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = arg0->unk18;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801ECDA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801ECDA8);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    result = arg0->unkC >= arg0->unkE ? 2 : 0;
    return result;
}

static s32 func_801A1360(func_801A1360_arg0 *arg0) {
    MATRIX m;
    BattleEffectPrim *prim = func_800B3698(sizeof(BattleEffectPrim));

    RotMatrix(&arg0->unk20, &m);
    m.t[0] = arg0->unk10.vx;
    m.t[1] = arg0->unk10.vy;
    m.t[2] = arg0->unk10.vz;
    CompMatrix(&D_800F02C8, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    prim->dispatch = D_801A6F9C;
    prim->flags = 0;
    D_801ECDA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801ECDA8);
    func_800B36B8(sizeof(BattleEffectPrim));
    arg0->unk20.vx += arg0->unk28.vx;
    arg0->unk20.vy += arg0->unk28.vy;
    arg0->unk20.vz += arg0->unk28.vz;
    arg0->unk18.vy += 10;
    arg0->unk10.vx += arg0->unk18.vx;
    arg0->unk10.vy += arg0->unk18.vy;
    arg0->unk10.vz += arg0->unk18.vz;
    if (arg0->unk10.vy > 0) {
        arg0->unk10.vy = 0;
        arg0->unk18.vy = (arg0->unk18.vy >> 2) - arg0->unk18.vy;
    }
    return ++arg0->unkC > 29 ? 2 : 0;
}

static s32 func_801A14C4(func_801A14C4_arg0 *arg0) {
    BattleSpritePrim *prim = func_800B3698(sizeof(BattleSpritePrim));

    func_800C96E4(&arg0->unk14, arg0->unk14.pad, -(arg0->unk1C.pad >> 2));
    prim->anim = arg0->unk10;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    D_801ECDA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801ECDA8);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    return ++arg0->unkC >= arg0->unkE ? 2 : 0;
}

static void func_801A15AC(func_801A15AC_arg0 *arg0, SVECTOR *arg1, s16 arg2) {
    SVECTOR *out = arg1;
    SVECTOR *from = arg0->unk8;
    s32 count = arg0->unk4;

    // the match needs the countdown loop and the decrement before out++
    do {
        gte_ldv0(from);
        gte_rt();
        gte_stsv(out);
        out->vz -= (rsin(rsin((((D_801ECD7C - out->vy) << 10) / D_801ECD7E) - 0x400) >> 2) + 0x1000) * arg2 >> 12;
        from++;
        count--;
        out++;
    } while (count != 0);
}

static s32 func_801A1698(func_801A1360_arg0 *arg0) {
    u8 *ptr = D_801ECDAC->unk1E88[0]; // the match needs the pointer computed before the branch
    if (arg0->unkC == 0) {
        func_800B2FF8(ptr, (u8 *)&arg0->unkE); // func_800B2FF8 sets only the low byte of unkE
    }
    arg0->unkC++;
    return arg0->unkE != 0 ? 2 : 0;
}

static void func_801A16F4(BattleEffectSlot *arg0, SVECTOR *arg1) {
    SVECTOR sp10;

    func_800B3960(arg0, 0x15, 0, &sp10);
    func_800B3960(arg0, 0x16, 0, arg1);
    arg1->vx = (arg1->vx + sp10.vx) >> 1;
    arg1->vy = (arg1->vy + sp10.vy) >> 1;
    arg1->vz = (arg1->vz + sp10.vz) >> 1;
}

#ifdef NON_MATCHING
s32 func_801A1790(func_801A1790_arg0 *arg0) {
    s32 level; // never set before it is compared, as in the original. The match needs the loops to count down.
    s32 next;
    u32 time;

    if (arg0->unkC == 2) {
        func_800C4764(D_801BB3C0, 0, 128);
    }
    if (arg0->unkC == 73) {
        func_800C4764(D_801BB614, 0, 128);
    }
    if (arg0->unkC < 4) {
        next = arg0->unkC << 8;
        if (level < next) {
            level = next;
        }
    } else if (arg0->unkC >= 149) {
        next = (152 - arg0->unkC) << 8;
        if (level < next) {
            level = next;
        }
    } else if (level < 0x400) {
        level = 0x400;
    }
    func_800C6DB4(level, 0);
    if (arg0->unkC == 7) {
        D_801ECD84->pos.vx -= rsin(D_801ECD84->facing) * 950 >> 12;
        D_801ECD84->pos.vz -= rcos(D_801ECD84->facing) * 950 >> 12;
    }
    time = arg0->unkC - 10;
    if (time < 16) {
        func_801A0D38_arg2 req;
        MATRIX m;
        SVECTOR spot;
        SVECTOR delta;
        BattleEffectPrim *prim;
        s32 length;

        if (time == 0) {
            effectPoseInit(&D_801A718C, arg0->unkB4, sizeof(arg0->unkB4));
            func_800B3960(D_801ECD84, 0xF1, 0, &arg0->unk4C);
        } else {
            req.unk0.vx = arg0->unk4C.vx;
            req.unk0.vy = D_801ECD84->unk024;
            req.unk0.vz = arg0->unk4C.vz;
            req.unkC = D_801ECC88;
            req.unk10 = D_801ECDAC->unk1808;
            effectPoseWalk(arg0->unkB4, func_801A0D38, (EffectDrawRequest *)&req);
        }
        if (time - 1 < 7) {
            D_801ECD84->pos.vx += rsin(D_801ECD84->facing) * (arg0->unkAC / 400) / 160;
            D_801ECD84->pos.vz += rcos(D_801ECD84->facing) * (arg0->unkAC / 400) / 160;
        }
        func_800B3960(D_801ECD84, 0xF1, 0, &spot);
        if (time < 2) {
            s32 i;
            s32 angle;

            angle = rand();
            for (i = 8; i != 0; i--, angle += 0x200) {
                func_801A14C4_arg0 *task = func_800B2A84(&D_801BB828, func_801A14C4);

                if (task != NULL) {
                    s32 speed;

                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                    task->unkE = 12;
                    task->unk10 = &D_801A53BC;
                    task->unk14.pad = task->unk1C.pad = ONE;
                    task->unk14.vx = D_801ECD84->pos.vx;
                    task->unk14.vy = D_801ECD84->unk024;
                    task->unk14.vz = D_801ECD84->pos.vz;
                    task->unk1C.vx = rcos(angle) >> 3;
                    task->unk1C.vz = rsin(angle) >> 3;
                    speed = rand() & 0xFFF;
                    speed = speed - (speed >> 2) + 0x400;
                    task->unk1C.vx = task->unk1C.vx * speed >> 14;
                    task->unk1C.vz = task->unk1C.vz * speed >> 14;
                }
            }
        }
        if (time == 0) {
            s32 i;

            for (i = 12; i != 0; i--) {
                func_801A12AC_arg0 *task = func_800B2A84(&D_801BB838, func_801A12AC);

                if (task != NULL) {
                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                    task->unk10 = spot;
                    task->unk10.vx += (rand() & 0x1FF) - 0x100;
                    task->unk10.vz += (rand() & 0x1FF) - 0x100;
                    task->unk10.pad = (rand() & 0x7FF) + 0x1000;
                    task->unk18 = &D_801A53BC;
                    task->unkE = 12;
                }
            }
        }
        if (time != 0) {
            delta.vx = spot.vx - arg0->unk4C.vx;
            delta.vy = spot.vy - arg0->unk4C.vy;
            delta.vz = spot.vz - arg0->unk4C.vz;
            func_801A1238(time << 6, &m);
            SetRotMatrix(&m);
            m.t[0] = m.t[1] = m.t[2] = 0;
            SetTransMatrix(&m);
            length = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
            if (delta.vz > 0) {
                length = -length;
            }
            func_801A15AC(&D_801A5694, D_801ECDAC->unk1808, length);
            prim = func_800B3698(sizeof(BattleEffectPrim));
            func_801A1238(D_801ECD84->facing, &m);
            m.m[1][1] = -delta.vy << 2;
            m.t[0] = arg0->unk4C.vx;
            m.t[1] = D_801ECD84->unk024;
            m.t[2] = arg0->unk4C.vz;
            CompMatrix(&D_800F02C8, &m, &m);
            SetRotMatrix(&m);
            SetTransMatrix(&m);
            prim->dispatch = (s32 *)&D_801A5694;
            prim->unk04 = (s32 *)D_801ECDAC->unk1808;
            if (time >= 7) {
                prim->depth = ((time - 7) << 12) / 8;
                prim->unk08.bytes.bgR = prim->unk08.bytes.bgG = prim->unk08.bytes.bgB = 0;
                prim->flags = 0x20F3;
            } else {
                prim->flags = 0x2033;
            }
            D_801ECDA8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801ECDA8);
            func_800B36B8(sizeof(BattleEffectPrim));
        }
        if (time - 2 < 6) {
            s32 i;

            for (i = 2; i != 0; i--) {
                func_801A1360_arg0 *task = func_800B2A84(&D_801BB818, func_801A1360);

                if (task != NULL) {
                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                    task->unk10 = delta;
                    task->unk18.vx = (rand() & 0x1F) + 0x20;
                    if (rand() & 1) {
                        task->unk18.vx = -task->unk18.vx;
                    }
                    task->unk18.vz = (rand() & 0x1F) + 0x20;
                    if (rand() & 1) {
                        task->unk18.vz = -task->unk18.vz;
                    }
                    task->unk20.vx = rand();
                    task->unk20.vy = rand();
                    task->unk20.vz = rand();
                    task->unk28.vx = (rand() & 0x7F) - 0x40;
                    task->unk28.vy = (rand() & 0x7F) - 0x40;
                    task->unk28.vz = (rand() & 0x7F) - 0x40;
                }
            }
        }
    }
    time = arg0->unkC - 17;
    if (time < 36) {
        func_801A0D38_arg2 req;

        if (time == 0) {
            effectPoseInit(&D_801A7D8C, arg0->unk174, sizeof(arg0->unk174));
            effectPoseInit(&D_801AA520, arg0->unk284, sizeof(arg0->unk284));
        }
        func_801A16F4(D_801ECD84, &req.unk0);
        if (time >= 22) {
            req.unk0.pad = -0x400;
        } else {
            req.unk0.pad = 0;
        }
        req.unkC = D_801ECC90;
        req.unk10 = D_801ECDAC->unk1808;
        effectPoseWalk(arg0->unk174, func_801A0D38, (EffectDrawRequest *)&req);
        if (time >= 5) {
            req.unkC = D_801ECCA8;
            req.unk10 = D_801ECDAC->unk1808;
            effectPoseWalk(arg0->unk284, func_801A0D38, (EffectDrawRequest *)&req);
            if (time >= 8) {
                D_801ECDA8 = func_801A1130(50, 80, 80, time - 8, 3, D_801ECDA8);
            }
            if (time == 21) {
                func_800C6D3C(0, 1, 1, 0x60);
            }
            if (time >= 25) {
                D_801ECDA8 = func_801A1130(40, 60, 60, time - 25, 5, D_801ECDA8);
            }
        }
    }
    if (arg0->unkC == 34) {
        func_800C6D3C(0, 1, 1, 0x60);
    }
    time = arg0->unkC - 48;
    if (time < 50) {
        SVECTOR rot;
        func_801A0D38_arg2 req;
        MATRIX view;

        if (time == 0) {
            effectPoseInit(&D_801AB178, arg0->unk5BC, sizeof(arg0->unk5BC));
            rot.vx = 300;
            rot.vy = D_801ECD84->facing;
            rot.vz = 0;
            RotMatrixYXZ(&rot, &arg0->unk6C);
        }
        func_800B3960(D_801ECD84, 0x15, 0, &arg0->unk54);
        arg0->unk6C.t[0] = arg0->unk54.vx;
        arg0->unk6C.t[1] = arg0->unk54.vy;
        arg0->unk6C.t[2] = arg0->unk54.vz;
        CompMatrix(&D_800F02C8, &arg0->unk6C, &view);
        req.unk8 = &view;
        req.unkC = D_801ECCD8;
        req.unk10 = D_801ECDAC->unk1808;
        effectPoseWalk(arg0->unk5BC, func_801A0D38, (EffectDrawRequest *)&req);
        if (time >= 4) {
            D_801ECDA8 = func_801A1130(80, 60, 30, time - 4, 4, D_801ECDA8);
        }
        if (time == 4) {
            arg0->unkB0->flags |= BATTLE_SLOT_FLAG_UNK08;
        }
    }
    if (arg0->unkC == 67) {
        func_800C6D3C(0, 1, 6, 0xFF);
    }
    time = arg0->unkC - 69;
    if (time < 65) {
        SVECTOR rot;
        func_801A0D38_arg2 req;
        MATRIX view;
        BattleEffectSlot *target;
        u32 last;

        if (time == 38) {
            POLY_F4 *poly = D_801ECDA8;
            DR_TPAGE *page;

            D_801ECDA8 = poly + 1;
            poly->r0 = poly->g0 = poly->b0 = 128;
            page = D_801ECDA8;
            poly->y0 = poly->y1 = poly->x2 = poly->x0 = 0;
            poly->x1 = poly->x3 = 320;
            poly->y2 = poly->y3 = 216;
            D_801ECDA8 = page + 1;
            setDrawTPage(page, 0, 1, 0x20);
            addPrim(&D_800FA5E8->frontOT[3], page);
            setPolyF4(poly);
            setSemiTrans(poly, 1);
            addPrim(&D_800FA5E8->frontOT[3], poly);
            page = D_801ECDA8;
            D_801ECDA8 = page + 1;
            setDrawTPage(page, 0, 1, 0x40);
            addPrim(&D_800FA5E8->frontOT[3], page);
        } else if (time == 39) {
            func_800C6D3C(0, 1, 1, 0xC0);
        }
        if (time >= 16) {
            D_801ECDA8 = func_801A1130(40, 55, 50, time - 16, 3, D_801ECDA8);
        }
        if (time >= 32) {
            D_801ECDA8 = func_801A1130(40, 55, 50, time - 32, 3, D_801ECDA8);
        }
        if (time == 0) {
            s32 facing;

            effectPoseInit(&D_801B1760, arg0->unk90C, sizeof(arg0->unk90C));
            effectPoseInit(&D_801B43F0, arg0->unkA18, sizeof(arg0->unkA18));
            effectPoseInit(&D_801B8A94, arg0->unkD98, sizeof(arg0->unkD98));
            effectPoseInit(&D_801B9B2C, arg0->unkE78, sizeof(arg0->unkE78));
            facing = D_801ECD84->facing;
            if (facing > 0x800) {
                facing -= 0x1000;
            }
            func_801A1238(D_801ECD84->facing = facing >> 1, &arg0->unk8C);
            func_800C6DEC(arg0->unkB0, &arg0->unk5C);
            D_801ECD84->pos = arg0->unk5C;
            D_801ECD84->pos.vx -= rsin(D_801ECD84->facing) * (arg0->unkB0->unk026 + 5000) >> 14;
            D_801ECD84->pos.vz -= rcos(D_801ECD84->facing) * (arg0->unkB0->unk026 + 5000) >> 14;
            D_801ECD84->pos.vy = 0;
            arg0->unk64.vx = D_801ECD84->pos.vx - (rsin(D_801ECD84->facing) >> 2);
            arg0->unk64.vz = D_801ECD84->pos.vz - (rcos(D_801ECD84->facing) >> 2);
            arg0->unk64.vy = 0;
        }
        arg0->unk8C.t[0] = arg0->unk64.vx;
        arg0->unk8C.t[1] = arg0->unk64.vy;
        arg0->unk8C.t[2] = arg0->unk64.vz;
        CompMatrix(&D_800F02C8, &arg0->unk8C, &view);
        req.unk8 = &view;
        req.unkC = D_801ECD04;
        req.unk10 = D_801ECDAC->unk1808;
        effectPoseWalk(arg0->unkD98, func_801A0D38, (EffectDrawRequest *)&req);
        if (time >= 41) {
            effectPoseWalk(arg0->unkE78, func_801A0D38, (EffectDrawRequest *)&req);
        }
        view.m[0][0] = view.m[1][1] = ONE;
        view.m[0][1] = view.m[0][2] = view.m[1][0] = view.m[1][2] = view.m[2][0] = view.m[2][1] = 0;
        gte_SetRotMatrix(&D_800F02C8);
        gte_ldv0(&arg0->unk5C);
        gte_mvmva(1, 0, 0, 3, 0);
        gte_stlvnl(view.t);
        view.t[0] += D_800F02C8.t[0];
        view.t[1] += D_800F02C8.t[1];
        view.t[2] += D_800F02C8.t[2];
        req.unk8 = &view;
        req.unk0.pad = arg0->unkAC + 200;
        req.unkC = D_801ECD0C;
        req.unk10 = D_801ECDAC->unk1808;
        effectPoseWalk(arg0->unkA18, func_801A0D38, (EffectDrawRequest *)&req);
        if (time == 2) {
            s32 i;

            for (i = 16; i != 0; i--) {
                func_801A1360_arg0 *task = func_800B2A84(&D_801BB818, func_801A1360);

                if (task != NULL) {
                    s32 speed;
                    s32 angle;
                    s32 a;
                    s32 b;
                    s32 c;

                    a = rand();
                    b = rand();
                    c = rand();
                    speed = (a - b + c - rand()) >> 1;
                    angle = speed;
                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                    if (speed < 0) {
                        speed = -speed;
                    }
                    speed = 40000 - speed;
                    angle += D_801ECD84->facing;
                    task->unk10.vx = task->unk18.vx = -rsin(angle);
                    task->unk10.vz = task->unk18.vz = -rcos(angle);
                    task->unk10.vx = arg0->unk64.vx + (task->unk10.vx >> 4);
                    task->unk10.vz = arg0->unk64.vz + (task->unk10.vz >> 4);
                    task->unk10.vy = 0;
                    task->unk18.vx = task->unk18.vx * speed >> 20;
                    task->unk18.vz = task->unk18.vz * speed >> 20;
                    task->unk18.vy = -(rand() * (speed >> 2)) >> 20;
                    task->unk20.vx = rand();
                    task->unk20.vy = rand();
                    task->unk20.vz = rand();
                    task->unk28.vx = (rand() & 0x7F) - 0x40;
                    task->unk28.vy = (rand() & 0x7F) - 0x40;
                    task->unk28.vz = (rand() & 0x7F) - 0x40;
                }
            }
        }
        if (time >= 38) {
            arg0->unk8C.t[0] = arg0->unk5C.vx;
            arg0->unk8C.t[1] = arg0->unk5C.vy;
            arg0->unk8C.t[2] = arg0->unk5C.vz;
            CompMatrix(&D_800F02C8, &arg0->unk8C, &view);
            req.unk8 = &view;
            req.unk0.pad = arg0->unkAC + 200;
            req.unkC = D_801ECD4C;
            req.unk10 = D_801ECDAC->unk1808;
            effectPoseWalk(arg0->unk90C, func_801A0D38, (EffectDrawRequest *)&req);
        }
        if (time - 41 < 4) {
            s32 i;

            rot.vx = rand();
            rot.vy = rand();
            rot.vz = rand();
            RotMatrix(&rot, &view);
            view.t[0] = view.t[1] = view.t[2] = 0;
            SetRotMatrix(&view);
            SetTransMatrix(&view);
            for (i = 3; i != -1; i--) {
                func_801A14C4_arg0 *task = func_800B2A84(&D_801BB828, func_801A14C4);

                if (task != NULL) {
                    effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                    task->unkE = 15;
                    task->unk10 = &D_801A5500;
                    gte_ldv0(&D_801ECD5C[i]);
                    gte_rt();
                    gte_stsv(&task->unk14);
                    task->unk1C = task->unk14;
                    task->unk14.vx = arg0->unk5C.vx + (task->unk14.vx >> 3);
                    task->unk14.vy = arg0->unk5C.vy + (task->unk14.vy >> 3);
                    task->unk14.vz = arg0->unk5C.vz + (task->unk14.vz >> 3);
                    task->unk1C.vx >>= 7;
                    task->unk1C.vy >>= 7;
                    task->unk1C.vz >>= 7;
                    task->unk14.pad = ONE;
                    task->unk1C.pad = arg0->unkAC + ONE;
                }
            }
        }
        target = arg0->unkB0;
        last = 50;
        if (target->unk026 >= 0xC00) {
            last = 45;
        }
        if (time == last) {
            target->flags &= ~BATTLE_SLOT_FLAG_UNK08;
            func_800BFE1C(D_801ECD80->anims[arg0->unkE].parts);
        }
    }
    time = arg0->unkC - 45;
    if (time < 5) {
        s32 height;

        if (time == 0) {
            func_800C6DEC(arg0->unkB0, &arg0->unk44);
            arg0->unk44.vx += rsin(D_801ECD84->facing) * (arg0->unkB0->unk026 + 5000) / 12288;
            arg0->unk44.vz += rcos(D_801ECD84->facing) * (arg0->unkB0->unk026 + 5000) / 12288;
            arg0->unk44.vy -= (arg0->unkB0->unk026 + 10000) >> 5;
        }
        height = (4 - time) << 11;
        D_801ECD84->pos.vx = arg0->unk44.vx + (rsin(D_801ECD84->facing) * height >> 12);
        D_801ECD84->pos.vz = arg0->unk44.vz + (rcos(D_801ECD84->facing) * height >> 12);
        D_801ECD84->pos.vy = arg0->unk44.vy - height;
    }
    time = arg0->unkC - 137;
    if (time < 7) {
        s32 weight;

        if (time < 4) {
            weight = (time << 12) / 4;
        } else {
            weight = ONE;
        }
        LoadAverageCol(&arg0->unk30.r, &D_801BB814.r, ONE - weight, weight, &D_801ECD84->unk028.cv.r);
        LoadAverageCol(&arg0->unk34.r, &D_801BB814.r, ONE - weight, weight, &D_801ECD84->unk02C.cv.r);
        D_801ECD84->flags |= BATTLE_SLOT_FLAG_UNK800;
        D_801ECD84->unk028.cv.cd = 2;
        D_801ECD84->unk02C.cv.cd = 50;
        D_801ECD84->unk7 = 0;
    }
    time = arg0->unkC - 145;
    if (time < 7) {
        s32 weight = (time << 12) / 6;

        LoadAverageCol(&D_801BB814.r, &arg0->unk30.r, ONE - weight, weight, &D_801ECD84->unk028.cv.r);
        LoadAverageCol(&D_801BB814.r, &arg0->unk34.r, ONE - weight, weight, &D_801ECD84->unk02C.cv.r);
        D_801ECD84->flags |= BATTLE_SLOT_FLAG_UNK800;
        D_801ECD84->unk028.cv.cd = 2;
        D_801ECD84->unk02C.cv.cd = 50;
        D_801ECD84->unk7 = 0;
    }
    if (arg0->unkC == 143) {
        D_801ECD84->flags |= BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08;
    } else if (arg0->unkC == 145) {
        D_801ECD84->pos = arg0->unk3C;
        D_801ECD84->flags &= ~(BATTLE_SLOT_FLAG_UNK04 | BATTLE_SLOT_FLAG_UNK08);
    } else if (arg0->unkC == 152) {
        D_801ECD84->unk028.cv = arg0->unk30;
        D_801ECD84->unk028.cv.cd = 0;
        D_801ECD84->unk02C.cv = arg0->unk34;
        D_801ECD84->unk02C.cv.cd = 50;
        D_801ECD84->unk7 = arg0->unk34.cd;
        D_801ECD84->flags &= ~BATTLE_SLOT_FLAG_UNK800;
    }
    if (arg0->unkC == 137) {
        func_801A1360_arg0 *task = func_800B2A84(&D_801BB818, func_801A1698);

        if (task != NULL) {
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
        }
    }
    if (arg0->unkC >= 152) {
        D_801ECD84->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
        return 2;
    }
    arg0->unkC++;
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_112/nonmatchings/effect_112_0D38", func_801A1790);
#endif

s32 func_801A2EEC(func_801A2EEC_arg0 *arg0) {
    func_801A1790_arg0 *task;
    s32 countA;
    s32 countB;
    s32 countC;
    s32 countD;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801ECDA8 = D_801ECDAC->unk1E88[0];
    } else {
        arg0->unk10 = 1;
        D_801ECDA8 = D_801ECDAC->unk1E88[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801BB848, &D_801ECDAC->unk0, sizeof(D_801ECDAC->unk0), 1);
            func_800B2A00(&D_801BB838, D_801ECDAC->unk1488, sizeof(D_801ECDAC->unk1488[0]), 32);
            func_800B2A00(&D_801BB828, D_801ECDAC->unk1248, sizeof(D_801ECDAC->unk1248[0]), 16);
            func_800B2A00(&D_801BB818, D_801ECDAC->unkF48, sizeof(D_801ECDAC->unkF48[0]), 16);
        }
        if (arg0->unkE <= D_801ECD80->anims->unk011) {
            task = func_800B2A84(&D_801BB848, func_801A1790);
            if (task != NULL) {
                effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
                D_801ECD84->flags |= BATTLE_SLOT_FLAG_UNK1000;
                task->unkE = arg0->unkE;
                task->unkB0 = &D_800EF2D0[D_801ECD80->anims[arg0->unkE].parts->half[0].unk0];
                func_800B3B54(D_801ECD84, &task->unk10, &D_801A3384);
                func_800C2AB0(D_801ECD84, 1);
                D_801ECD84->facing = ratan2(D_801ECD84->pos.vx - task->unkB0->pos.vx, D_801ECD84->pos.vz - task->unkB0->pos.vz);
                task->unkAC = task->unkB0->unk026 - 400;
                if (task->unkAC < 0) {
                    task->unkAC = 0;
                }
                task->unk3C = D_801ECD84->pos;
                D_801ECD84->pos.vx = 0;
                D_801ECD84->pos.vz = 1000;
                task->unk30 = D_801ECD84->unk028.cv;
                task->unk34 = D_801ECD84->unk02C.cv;
                task->unk34.cd = D_801ECD84->unk7;
                arg0->unkE++;
                func_800C3BE0(D_801BAD14);
            }
        }
    }
    countA = func_800B2B68(&D_801BB848);
    countB = func_800B2B68(&D_801BB838);
    countC = func_800B2B68(&D_801BB828);
    countD = func_800B2B68(&D_801BB818);
    if (arg0->unkF != 0 && countA == 0 && countB == 0 && countC == 0 && countD == 0) {
        return 2;
    }
    arg0->unkC++;
    if (arg0->unkC >= 10) {
        arg0->unkC = 0;
    }
    return 0;
}

func_800B2A84_List *func_801A3248(EffectAnimSet *arg0) {
    func_801A2EEC_arg0 *task;
    s16 max;
    s16 min;
    s32 count;
    SVECTOR *sv;

    func_800BB084(&D_801BB868);
    D_801ECDAC = &D_801BB868;
    D_801ECD80 = arg0;
    D_801ECD84 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801BB858, &D_801ECD8C, sizeof(D_801ECD8C), 1);
    task = func_800B2A84(&D_801BB858, func_801A2EEC);
    effectFillWords((s32 *)&task->unkC, 0, 4);
    sv = D_801A5694.unk8;
    max = sv->vy;
    count = D_801A5694.unk4 - 1;
    sv++;
    min = max;
    // the match needs the countdown loop
    do {
        if (sv->vy < min) {
            min = sv->vy;
        } else if (sv->vy > max) {
            max = sv->vy;
        }
        sv++;
        count--;
    } while (count != 0);
    D_801ECD7C = max;
    D_801ECD7E = max - min;
    return &D_801BB858;
}
