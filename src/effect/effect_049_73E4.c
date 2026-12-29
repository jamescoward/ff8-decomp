/**
 * @file effect_049_73E4.c
 * @brief Resonance
 */
#include "common.h"
#include "effect/effect_049_73E4.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "effect/effect_049.h"
#include "effect/lib/pose.h"
#include "effect/lib/common.h"
#include "effect/effect_049_65DC.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgpu.h"
#include "psxsdk/inline_c.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/lib/rotz.h"

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ s16 unk8;
    /** 0x0A */ s16 unkA;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[2];
} D_801D2A28_Struct;

typedef struct {
    /** 0x00 */ union {
        u32 xy;
        s16 h[2];
    } unk0;
    /** 0x04 */ union {
        u8 b[8];
        u16 h[4];
    } uv;
} D_801D423C_Struct;

// One tile of the grid that func_801A81C8 draws.
typedef struct {
    /** 0x00 */ POLY_FT4 poly;
    /** 0x28 */ DR_MODE mode;
} func_801A81C8_prim;

// The 0x80-byte task that func_801A89C4 runs on keeps four rows of angles from 0x58, where EffectEntity has other fields.
typedef struct {
    /** 0x00 */ u8 pad00[0x58];
    /** 0x58 */ s16 unk58[4];
    /** 0x60 */ s16 unk60[4];
    /** 0x68 */ s16 unk68[4];
    /** 0x70 */ s16 unk70[4];
    /** 0x78 */ u8 pad78[0x7C - 0x78];
    /** 0x7C */ u8 unk7C;
    /** 0x7D */ u8 unk7D;
    /** 0x7E */ u8 unk7E;
    /** 0x7F */ u8 pad7F;
} func_801A8404_arg0;

extern D_801D2A28_Struct *D_801D2A28;

extern DR_ENV D_801D2A2C[2];

extern DR_ENV D_801D2AAC[2];

extern DRAWENV D_801D2B2C[2];

extern DRAWENV D_801D2BEC[2];

extern s16 D_801D41EC[8][2];

extern s16 D_801D420C[11][2];

extern D_801D423C_Struct D_801D423C[11][8];

extern EffectPoseModel D_801D465C[];

extern EffectPoseModel D_801D792C[];

#define EFFECT_FRAME_ODD 0x1

void func_801A94DC(EffectEntity *entity);

static void func_801A94C0(EffectEntity *entity);

static void func_801A9498(EffectEntity *entity);

static void func_801A9454(EffectEntity *entity);

static void func_801A942C(EffectEntity *entity);

static void func_801A9418(EffectEntity *entity);

static void func_801A93B8(EffectEntity *entity);

static void func_801A9360(EffectEntity *entity);

static void func_801A9338(EffectEntity *entity);

static void func_801A9324(EffectEntity *entity);

static void func_801A9310(EffectEntity *entity);

void func_801A89BC(EffectEntity *entity);

static void func_801A89A0(EffectEntity *entity);

void func_801A8940(EffectEntity *entity);

void func_801A88F4(EffectEntity *entity);

void func_801A888C(EffectEntity *arg0);

void func_801A8808(EffectEntity *arg0);

void func_801A87B8(EffectEntity *entity);

s32 func_801A8F2C(EffectEntity *entity);

void func_801A7A74(EffectEntity *entity);

void func_801A8628(func_801A8404_arg0 *arg0, s32 arg1);

void func_801A80F4(s32 arg0);

void func_801A81C8(func_801A8404_arg0 *arg0, s32 arg1, s16 arg2);

/**
 * The 0x368-byte task that func_801A73E4 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u8 pad26[0x29 - 0x26];
    /** 0x29 */ u8 unk29;
    /** 0x2A */ u8 pad2A[0x2C - 0x2A];
    /** 0x2C */ u8 unk2C;
    /** 0x2D */ u8 pad2D[0x30 - 0x2D];
    /** 0x30 */ MATRIX unk30;
    /** 0x50 */ VECTOR unk50;
    /** 0x60 */ SVECTOR unk60;
    /** 0x68 */ u8 pad68[0x70 - 0x68];
    /** 0x70 */ CVECTOR unk70;
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x86 - 0x84];
    /** 0x86 */ s16 unk86;
    /** 0x88 */ s16 unk88;
    /** 0x8A */ u8 pad8A[0x8C - 0x8A];
    /** 0x8C */ s16 unk8C;
    /** 0x8E */ s16 unk8E;
    /** 0x90 */ s16 unk90;
    /** 0x92 */ s16 unk92;
    /** 0x94 */ s32 unk94[181];
} func_801A76B8_arg0;

s32 func_801A745C(func_801A76B8_arg0 *arg0);

static s32 func_801A9250(EffectEntity *entity);

static s32 func_801A7828(EffectEntity *entity);

static s32 func_801A79D4(EffectEntity *entity);

static s32 func_801A89C4(EffectEntity *entity);

static s32 func_801A8D58(EffectEntity *arg0);

void func_801A8D50(EffectEntity *arg0);

void func_801A8C9C(EffectEntity *arg0);

void func_801A8C64(EffectEntity *entity);

void func_801A8C2C(EffectEntity *entity);

void func_801A8BB0(EffectEntity *entity);

void func_801A8A88(EffectEntity *entity);

void func_801A8B5C(EffectEntity *entity);

void func_801A9248(EffectEntity *entity);

static void func_801A9220(EffectEntity *entity);

static void func_801A91E0(EffectEntity *entity);

void func_801A91AC(EffectEntity *entity);

void func_801A9158(EffectEntity *entity);

void func_801A79CC(EffectEntity *entity);

void func_801A7984(EffectEntity *entity);

void func_801A78C8(EffectEntity *entity);

void func_801A7820(EffectEntity *entity);

void func_801A77D8(EffectEntity *entity);

void func_801A771C(EffectEntity *entity);

void *func_801A73E4(EffectEntity *arg0, s32 (*arg1)(EffectEntity *), EffectPoseModel *arg2,
                   s16 arg3, s16 arg4, s16 arg5) {
    func_801A76B8_arg0 *task;

    task = effectSpawnTask(&D_801D41AC, arg1, sizeof(func_801A76B8_arg0), arg0);
    task->unk74 = arg2;
    task->unk78 = arg3;
    task->unk80 = arg4;
    task->unk82 = arg5;
    return task;
}

s32 func_801A745C(func_801A76B8_arg0 *arg0) {
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    if (arg0->unk60.vy != 0) {
        effectMatrixRotY(&req.unk0, arg0->unk60.vy);
    }
    if (arg0->unk60.vx != 0) {
        effectMatrixRotX(&req.unk0, arg0->unk60.vx);
    }
    if (arg0->unk60.vz != 0) {
        effectMatrixRotZ(&req.unk0, arg0->unk60.vz);
    }
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D330C;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return effectPoseWalk(arg0->unk94, func_801A66E0, (EffectDrawRequest *)&req);
}

void func_801A758C(func_801A76B8_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801D330C;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    effectPoseWalk(arg0->unk94, func_801A66E0, (EffectDrawRequest *)&req);
}

void func_801A76B8(EffectEntity *entity) {
    func_801A76B8_arg0 *task = (func_801A76B8_arg0 *)entity;
    func_801A66E0_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801D330C;
    effectPoseWalk(task->unk94, func_801A66E0, (EffectDrawRequest *)&req);
}

void func_801A771C(EffectEntity *entity) {
    func_801A76B8_arg0 *task = (func_801A76B8_arg0 *)entity;
    BattleEffectSlot *slot;

    if (task->unk24 >= 20) {
        slot = &D_800EF2D0[task->unk2C];
        effectPoseInit(task->unk74, task->unk94, task->unk78);
        func_800B3960(slot, 0xF0, 0x1000, &task->unk1C);
        task->unk50.vz = 0x1000;
        task->unk50.vy = 0x1000;
        task->unk50.vx = 0x1000;
        task->unk88 = -0x80;
        task->unk60.vy = slot->facing;
        func_801A745C(task);
        task->unk29++;
    }
}

void func_801A77D8(EffectEntity *entity) {
    if (func_801A745C((func_801A76B8_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A7820(EffectEntity *entity) {
}

static s32 func_801A7828(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A771C, func_801A77D8, func_801A7820 };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A78C8(EffectEntity *entity) {
    func_801A76B8_arg0 *task = (func_801A76B8_arg0 *)entity;
    BattleEffectSlot *slot;

    if (task->unk24 >= 20) {
        slot = &D_800EF2D0[task->unk2C];
        effectPoseInit(task->unk74, task->unk94, task->unk78);
        func_800B3960(slot, 0xF0, 0x1000, &task->unk1C);
        task->unk50.vz = 0x1000;
        task->unk50.vy = 0x1000;
        task->unk50.vx = 0x1000;
        task->unk88 = -0x80;
        task->unk60.vy = slot->facing;
        func_801A745C(task);
        task->unk29++;
    }
}

void func_801A7984(EffectEntity *entity) {
    if (func_801A745C((func_801A76B8_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A79CC(EffectEntity *entity) {
}

static s32 func_801A79D4(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A78C8, func_801A7984, func_801A79CC };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A7A74(EffectEntity *entity) {
    SVECTOR delta;

    effectZeroWords(D_801A97AC, sizeof(D_801A97AC_Struct));
    D_801A97AC->unk8 = D_800EF2D0[entity->unk02D].pos;
    D_801A97AC->unk0.vx = 0;
    D_801A97AC->unk0.vy = 0;
    D_801A97AC->unk0.vz = 0;
    delta.vx = D_801A97AC->unk8.vx - D_801A97AC->unk0.vx;
    delta.vz = D_801A97AC->unk8.vz - D_801A97AC->unk0.vz;
    D_801A97AC->unk4A = (ratan2(delta.vx, delta.vz) + 0x800) & 0xFFF;
}

void func_801A7B50(void) {
    s32 index = (D_800E3F78 + 1) & 1;
    DR_ENV *prim0 = &D_801D2A2C[index];
    DR_ENV *prim1 = &D_801D2AAC[index];
    DRAWENV *env0 = &D_801D2B2C[index];
    DRAWENV *env1 = &D_801D2BEC[index];

    *env1 = D_800FA508[index];
    *env0 = *env1;
    setRECT(&env0->clip, 576, 256, 320, 240);
    env0->ofs[0] = 576;
    env0->ofs[1] = 256;
    env0->isbg = 1;
    setRGB0(env0, 0, 0, 0);
    env1->isbg = 0;
    SetDrawEnv(prim0, env0);
    AddPrim(&D_800FA5E8->unk4064[0x108], prim0);
    SetDrawEnv(prim1, env1);
    AddPrim(D_800FA5E8->frontOT, prim1);
}

void func_801A7D04(void) {
    D_801D2A28->unk2 = 0xA0;
    D_801D2A28->unk8 = (D_801D2A28->unk8 + 0x80) & 0xFFF;
    D_801D2A28->unk4 = 0x78;
    D_801D2A28->unk2 += rsin(D_801D2A28->unk8) * D_801D2A28->unk6 / 0x1000;
    D_801D2A28->unk4 += rcos(D_801D2A28->unk8) * D_801D2A28->unk6 / 0x1000;
    D_801D2A28->unkC = (D_801D2A28->unkC + 0x26) & 0xFFF;
    D_801D2A28->unkA = rsin(D_801D2A28->unkC);
    D_801D2A28->unkA = D_801D2A28->unkA / 4;
}

void func_801A7DF8(void) {
    s32 i;
    s32 j;

    effectZeroWords(D_801D2A28, 16);
    D_801D2A28->unk6 = (rand() & 0x3F) + 32;
    D_801D2A28->unk8 = rand() & 0xFFF;
    D_801D2A28->unkC = rand() & 0xFFF;
    for (i = 0; i < 11; i++) {
        s16 u = i * 32;

        for (j = 0; j < 8; j++) {
            s16 v = j * 32;

            if (u < 256) {
                D_801D423C[i][j].uv.b[0] = u;
            } else {
                D_801D423C[i][j].uv.b[0] = u - 256;
            }
            D_801D423C[i][j].uv.b[2] = D_801D423C[i][j].uv.b[0] + 32;
            if (D_801D423C[i][j].uv.b[2] == 0) {
                D_801D423C[i][j].uv.b[2] = 255;
            }
            D_801D423C[i][j].uv.b[3] = v;
            D_801D423C[i][j].uv.b[1] = v;
            D_801D423C[i][j].uv.b[4] = D_801D423C[i][j].uv.b[0];
            D_801D423C[i][j].uv.b[6] = D_801D423C[i][j].uv.b[2];
            D_801D423C[i][j].uv.b[7] = v + 32;
            D_801D423C[i][j].uv.b[5] = v + 32;
        }
    }
}

void func_801A7EFC(s16 *arg0, s16 *arg1) {
    MATRIX m;
    SVECTOR pos;
    s16 dx;
    s16 dy;
    s16 weight;
    s32 diffX;
    s32 diffY;
    s32 angle;

    dx = *arg0 - 144;
    diffX = dx;
    if (diffX < 0) {
        dx = -diffX;
    }
    dx = ONE - dx * ONE / 144;
    dy = *arg1 - 96;
    diffY = dy;
    if (diffY < 0) {
        dy = -diffY;
    }
    dy = ONE - dy * ONE / 96;
    weight = dy;
    if (dx < dy) {
        weight = dx;
    }
    weight = weight * D_801D2A28->unk0 / ONE;
    angle = D_801D2A28->unkA * weight / ONE & 0xFFF;
    pos.vx = *arg0 - D_801D2A28->unk2;
    pos.vy = *arg1 - D_801D2A28->unk4;
    pos.vz = 0;
    effectMatrixIdentity(&m);
    effectMatrixRotZ(&m, angle);
    gte_SetRotMatrix(&m);
    gte_ldv0(&pos);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stsv(&pos);
    *arg0 = pos.vx + D_801D2A28->unk2;
    *arg1 = pos.vy + D_801D2A28->unk4;
}

void func_801A80F4(s32 arg0) {
    s32 i;
    s32 j;
    s16 x = 0;

    for (i = 0; i < 11; i++) {
        s16 y = 0;

        for (j = 0; j < 8; j++) {
            D_801D423C_Struct *p = &D_801D423C[i][j];

            if (i == 0) {
                p->unk0.h[0] = 0;
            } else if (i == 10) {
                p->unk0.h[0] = 0x140;
            } else {
                p->unk0.h[0] = D_801D41EC[j][arg0] + x;
            }
            if (j == 0) {
                p->unk0.h[1] = 0;
            } else if (j == 7) {
                p->unk0.h[1] = 0xF0;
            } else {
                p->unk0.h[1] = D_801D420C[i][arg0] + y;
            }
            y += 0x20;
        }
        x += 0x20;
    }
}

#ifdef NON_MATCHING
void func_801A81C8(func_801A8404_arg0 *arg0, s32 arg1, s16 arg2) {
    POLY_FT4 template;
    func_801A81C8_prim *prim = (func_801A81C8_prim *)D_800FA5F0;
    u32 *ot = &D_800FA5E8->unk0000[arg1];
    u16 tpage;
    s32 i;
    s32 j;

    setPolyFT4(&template);
    setShadeTex(&template, 1);
    if (arg2 == 1) {
        setSemiTrans(&template, 1);
    }
    tpage = getTPage(2, 0, 576, 256);
    for (i = 0; i < 10; i++) {
        if (i == 8) {
            tpage = getTPage(2, 0, 832, 256);
        }
        for (j = 0; j < 7; j++) {
            prim->poly.tag = template.tag;
            prim->poly.code = template.code;
            *(u16 *)&prim->poly.u0 = D_801D423C[i][j].uv.h[0];
            *(u16 *)&prim->poly.u1 = D_801D423C[i][j].uv.h[1];
            *(u16 *)&prim->poly.u2 = D_801D423C[i][j].uv.h[2];
            *(u16 *)&prim->poly.u3 = D_801D423C[i][j].uv.h[3];
            *(u32 *)&prim->poly.x0 = D_801D423C[i][j].unk0.xy;
            *(u32 *)&prim->poly.x1 = D_801D423C[i + 1][j].unk0.xy;
            *(u32 *)&prim->poly.x2 = D_801D423C[i][j + 1].unk0.xy;
            *(u32 *)&prim->poly.x3 = D_801D423C[i + 1][j + 1].unk0.xy;
            prim->poly.tpage = tpage;
            SetDrawMode(&prim->mode, 0, 0, GetTPage(0, 1, 0, 0), NULL);
            addPrim(ot, &prim->mode);
            addPrim(ot, &prim->poly);
            prim++;
        }
    }
    D_800FA5F0 = (s32)prim;
}
#else
INCLUDE_ASM("asm/ovl/effect_049/nonmatchings/effect_049_73E4", func_801A81C8);
#endif

void func_801A8404(func_801A8404_arg0 *arg0) {
    s32 i;
    s32 j;

    // Without the casts the compiler adds the 256 to the old angle first.
    arg0->unk58[0] = (arg0->unk58[0] + (s16)((rand() & 0xFF) + 256)) & 0xFFF;
    arg0->unk58[1] = (arg0->unk58[1] + (s16)((rand() & 0xFF) + 256)) & 0xFFF;
    arg0->unk58[2] = (arg0->unk58[2] + (s16)((rand() & 0xFF) + 256)) & 0xFFF;
    arg0->unk68[0] = (arg0->unk68[0] + (s16)((rand() & 0xFF) + 256)) & 0xFFF;
    arg0->unk68[1] = (arg0->unk68[1] + (s16)((rand() & 0xFF) + 256)) & 0xFFF;
    arg0->unk68[2] = (arg0->unk68[2] + (s16)((rand() & 0xFF) + 256)) & 0xFFF;
    for (i = 0; i < 2; i++) {
        s32 unused[2]; // never used, but the stack frame only matches the original with it
        s16 angle = arg0->unk58[i];
        s16 step = arg0->unk60[i];

        for (j = 0; j < 8; j++) {
            D_801D41EC[j][i] = rsin(angle) * D_801D2A28->unk0 / 0x200000;
            angle = (angle + step) & 0xFFF;
        }
    }
    for (i = 0; i < 2; i++) {
        s16 angle = arg0->unk68[i];
        s16 step = arg0->unk70[i];

        for (j = 0; j < 11; j++) {
            D_801D420C[j][i] = rsin(angle) * D_801D2A28->unk0 / 0x200000;
            angle = (angle + step) & 0xFFF;
        }
    }
}

void func_801A8628(func_801A8404_arg0 *arg0, s32 arg1) {
    func_801A8404(arg0);
    func_801A80F4(1);
    func_801A81C8(arg0, arg1, 1);
    func_801A80F4(0);
    func_801A81C8(arg0, arg1, 0);
}

void func_801A868C(void) {
    LINE_F2 *line = (LINE_F2 *)D_800FA5F0;
    u32 *ot = &D_800FA5E8->frontOT[2];
    s32 i;

    for (i = 0; i < 320; i += 16) {
        setLineF2(line);
        setRGB0(line, 255, 0, 0);
        setXY2(line, i, 0, i, 240);
        AddPrim(ot, line);
        line++;
    }
    for (i = 0; i < 240; i += 16) {
        setLineF2(line);
        setRGB0(line, 255, 0, 0);
        setXY2(line, 0, i, 320, i);
        AddPrim(ot, line);
        line++;
    }
    D_800FA5F0 = (s32)line;
}

void func_801A87B8(EffectEntity *entity) {
    if (entity->unk024 >= 32) {
        func_801A7DF8();
        entity->pc++;
    }
}

void func_801A8808(EffectEntity *arg0) {
    func_801A8404_arg0 *task = (func_801A8404_arg0 *)arg0;

    task->unk58[0] = 0;
    task->unk58[1] = 0x400;
    task->unk58[2] = 0x800;
    task->unk60[2] = 0x200;
    task->unk60[1] = 0x200;
    task->unk60[0] = 0x200;
    task->unk70[2] = 0x200;
    task->unk70[1] = 0x200;
    task->unk70[0] = 0x200;
    task->unk7C = 0x80;
    task->unk7D = 0x80;
    task->unk7E = 0x80;
    func_801A8628(task, 5);
    func_801A7B50();
    arg0->pc++;
}

void func_801A888C(EffectEntity *arg0) {
    D_801D2A28->unk0 += 0x100;
    if (D_801D2A28->unk0 >= 0x1000) {
        D_801D2A28->unk0 = 0x1000;
        arg0->pc++;
    }
    func_801A8628((func_801A8404_arg0 *)arg0, 5);
    func_801A7B50();
}

void func_801A88F4(EffectEntity *entity) {
    if (entity->unk024 >= 57) {
        entity->pc++;
    }
    func_801A8628((func_801A8404_arg0 *)entity, 5);
    func_801A7B50();
}

void func_801A8940(EffectEntity *entity) {
    D_801D2A28->unk0 -= 0x80;
    if (D_801D2A28->unk0 <= 0) {
        D_801D2A28->unk0 = 0;
        entity->pc++;
    }
    func_801A8628((func_801A8404_arg0 *)entity, 5);
    func_801A7B50();
}

static void func_801A89A0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A89BC(EffectEntity *entity) {
}

static s32 func_801A89C4(EffectEntity *entity) {
    EffectHandler handlers[7] = { func_801A87B8, func_801A8808, func_801A888C, func_801A88F4, func_801A8940, func_801A89A0, func_801A89BC };

    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A8A88(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    switch (rand() & 1) {
    case 0:
        entity->unk078 = 4;
        break;
    case 1:
        entity->unk078 = 5;
        break;
    }
    func_800C2BD0(slot, entity->unk078);
}

static void func_801A8B10(EffectEntity *entity) {
    entity->unk078 = 6;
    func_800C2BD0(&D_800EF2D0[entity->unk02D], 6);
}

void func_801A8B5C(EffectEntity *entity) {
    if (D_801A97AC->unk46 >= 28) {
        func_801A8A88(entity);
        entity->pc++;
    }
}

void func_801A8BB0(EffectEntity *entity) {
    BattleEffectSlot *slot = &D_800EF2D0[entity->unk02D];

    if (entity->unk078 != slot->unk074->unk0) {
        func_801A8B10(entity);
        entity->pc++;
    }
}

void func_801A8C2C(EffectEntity *entity) {
    if (D_801A97AC->unk46 >= 55) {
        entity->pc++;
    }
}

void func_801A8C64(EffectEntity *entity) {
    if (D_801A97AC->unk46 >= 75) {
        entity->pc++;
    }
}

void func_801A8C9C(EffectEntity *arg0) {
    BattleEffectSlot *slot = &D_800EF2D0[arg0->unk02D];

    if (arg0->unk078 != slot->unk074->unk0) {
        func_800BFE1C(&arg0->animSet->anims[arg0->unk02A].parts[arg0->unk02B]);
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A8D50(EffectEntity *arg0) {
}

static s32 func_801A8D58(EffectEntity *arg0) {
    EffectHandler handlers[6] = {
        func_801A8B5C, func_801A8BB0, func_801A8C2C, func_801A8C64,
        func_801A8C9C, func_801A8D50
    };

    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

void func_801A8E10(EffectEntity *entity) {
    if (func_801A0228(1) != 0) {
        entity->pc++;
    }
}

void func_801A8E54(EffectEntity *entity) {
    if (func_801A02F0(1) != 0) {
        entity->pc++;
    }
}

void func_801A8E98(EffectEntity *entity) {
    if (D_801A97AC->unk46 >= 14) {
        func_800C4764(D_801A97B0, 0, 0x80);
        entity->pc++;
    }
}

void func_801A8EF8(EffectEntity *entity) {
    D_801A97AC->unk48 = 1;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A8F24(EffectEntity *entity) {
}

s32 func_801A8F2C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A8E10, func_801A8E54, func_801A8E98, func_801A8EF8, func_801A8F24 };

    func_801A026C(entity);
    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

void func_801A8FE4(EffectEntity *entity) {
}

void func_801A8FEC(EffectEntity *entity) {
    EffectEntity *child;
    s32 slot;
    s32 i;

    switch (D_801A97AC->unk40) {
    case 1:
        effectSpawnTask(&D_801D3ACC, func_801A89C4, 128, entity);
        child = func_801A73E4(entity, func_801A7828, D_801D465C, 724, 0, 0);
        child->unk02C = 3;
        child = func_801A73E4(entity, func_801A79D4, D_801D792C, 712, 1, 0);
        child->unk02C = 4;
        for (i = 0; i < entity->animSet->anims[entity->unk02A].unk010; i++) {
            child = effectSpawnTask(&D_801D3ACC, func_801A8D58, 128, entity);
            slot = entity->animSet->anims[entity->unk02A].parts[i].half[0].unk0;
            child->unk02B = i;
            child->unk02D = slot;
        }
        break;
    }
}

void func_801A9158(EffectEntity *entity) {
    func_801A7A74(entity);
    effectSpawnTask(&D_801D2DFC, func_801A8F2C, 0x48, entity);
    entity->pc++;
}

void func_801A91AC(EffectEntity *entity) {
    if (D_801A97AC->unk48 == 1) {
        entity->pc++;
    }
}

static void func_801A91E0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801A97AC->unk4C == 1) {
        entity->pc++;
    }
}

static void func_801A9220(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A9248(EffectEntity *entity) {
}

static s32 func_801A9250(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801A9158, func_801A91AC, func_801A91E0,
                                  func_801A9220, func_801A9248 };

    effectCacheSlotAnchors(entity);
    effectUpdateModelBounds(entity);
    handlers[entity->pc](entity);
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}

static void func_801A9310(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9324(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A9338(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801A9360(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801D32FC, func_801A9250, 0x58, entity);
    entity->pc++;
}

static void func_801A93B8(EffectEntity *entity) {
    if (entity->unk063 != 0) {
        return;
    }
    if (entity->unk02A < entity->unk058) {
        entity->unk02A++;
        entity->unk02E++;
        entity->pc--;
    } else {
        entity->pc++;
    }
}

static void func_801A9418(EffectEntity *entity) {
    entity->pc++;
}

static void func_801A942C(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801A9454(EffectEntity *entity) {
    func_800B2FF8(D_801A9A00, &entity->unk060[2]);
    entity->pc++;
}

static void func_801A9498(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801A94C0(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801A94DC(EffectEntity *entity) {
}

s32 func_801A94E4(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801A9310, func_801A9324, func_801A9338, func_801A9360, func_801A93B8,
        func_801A9418, func_801A942C, func_801A9454, func_801A9498, func_801A94C0,
        func_801A94DC
    };
    MATRIX *view = (MATRIX *)getScratchAddr(0xB8);

    *view = D_800F02C8;
    D_801D2CB0 = view;
    D_801D2CAC = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801D30AC;
        D_801D30A8 = D_801D30B4;
    } else {
        g_effectPrimCursor = D_801D30B0;
        D_801D30A8 = D_801D30B8;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801D32FC);
    entity->unk05E += func_800B2B68(&D_801D2DFC);
    entity->unk05E += func_800B2B68(&D_801D3ACC);
    entity->unk05E += func_800B2B68(&D_801D41AC);
    entity->unk05E += func_800B2B68(&D_801D308C);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait != 0) {
            return 0;
        }
        effectReleaseWait(entity);
        return 2;
    }
    return 0;
}
