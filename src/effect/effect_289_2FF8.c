/**
 * @file effect_289_2FF8.c
 * @brief "Brrawghh!"
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_289_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "psxsdk/libgpu.h"
#include "effect/lib/rot.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_289_2FF8.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A4A58_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ SVECTOR unk8[1];
} func_801A4198_arg0;

typedef struct {
    /** 0x00 */ func_801A4198_arg0 *unk0;
    /** 0x04 */ SVECTOR *unk4;
    /** 0x08 */ union {
        /** 0x00 */ u32 word;
        /** 0x00 */ u8 bytes[4];
    } unk8;
    /** 0x0C */ u8 padC[0x10];
    /** 0x1C */ s32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u8 pad22[0x2];
    /** 0x24 */ RECT unk24;
    /** 0x2C */ RECT unk2C;
    /** 0x34 */ u8 *unk34;
    /** 0x38 */ s32 unk38;
    /** 0x3C */ u8 pad3C[0x4];
    /** 0x40 */ s32 unk40;
    /** 0x44 */ s32 unk44;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ u8 pad50[0x1C];
} func_801A3E2C_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ BattleSpriteAnim *unkC;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
} func_801A3154_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[16];
} func_801A3234_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ BattleEffectSlot *unk10;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ s32 unk1C[97];
} func_801A41C0_arg0;

typedef struct {
    /** 0x0000 */ func_801A3154_arg0 unk0[64];
    /** 0x0900 */ func_801A3234_arg0 unk900[32];
    /** 0x1380 */ func_801A41C0_arg0 unk1380;
    /** 0x1520 */ SVECTOR unk1520[164];
    /** 0x1A40 */ u8 unk1A40[2][0x10000];
} D_801AAC5C_Struct;

extern BattleSpriteAnim D_801A4E28;
extern BattleSpriteAnim D_801A4F6C;
extern BattleSpriteAnim D_801A50B0;
extern func_801A4198_arg0 D_801A525C;
extern func_801A4198_arg0 D_801A5F6C;
extern EffectPoseModel D_801A6C7C;
extern EffectPoseModel D_801A8280;
extern u8 D_801A8958[];
extern u8 D_801A8AB0[];
extern EffectAnimSet *D_801A8BF0;
extern BattleEffectSlot *D_801A8BF4;
extern func_800B2A84_List D_801A8BF8;
extern func_800B2A84_List D_801A8C08;
extern func_800B2A84_List D_801A8C18;
extern func_800B2A84_List D_801A8C28;
extern func_801A4A58_arg0 D_801A8C38;
extern SVECTOR D_801A8C50;
extern s16 D_801A8C58[];
extern D_801AAC5C_Struct *D_801AAC58;
extern D_801AAC5C_Struct D_801AAC5C;

void func_801A30CC(s32 arg0, s32 arg1, SVECTOR *arg2);
s32 func_801A3154(func_801A3154_arg0 *arg0);
s32 func_801A3234(func_801A3234_arg0 *arg0);
void *func_801A32C4(func_801A3E2C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3824(func_801A3E2C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void *func_801A3E2C(func_801A3E2C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);
void func_801A3EC8(func_801A4198_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_801A40A0(MATRIX *arg0, func_801A4198_arg0 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_801A4198(func_801A4198_arg0 *arg0);
s32 func_801A41C0(func_801A41C0_arg0 *arg0);
s32 func_801A4A58(func_801A4A58_arg0 *arg0);

#define FUNC_801A32C4_SCREEN_HEIGHT 216

#define FUNC_801A32C4_SCREEN_WIDTH 320

#define FUNC_801A32C4_GTE_FLAG_40000 0x40000

#define FUNC_801A32C4_GTE_FLAG_20000 0x20000

#define FUNC_801A32C4_FLAG_80 0x80

#define FUNC_801A32C4_FLAG_40 0x40

#define FUNC_801A32C4_FLAG_20 0x20

#define FUNC_801A32C4_FLAG_10 0x10

#define FUNC_801A32C4_FLAG_8 0x8

#define FUNC_801A32C4_FLAG_4 0x4

#define FUNC_801A32C4_FLAG_2 0x2

#define FUNC_801A32C4_FLAG_1 0x1

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
} func_801A32C4_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u16 unk12;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_801A32C4_packet;

typedef struct {
    /** 0x00 */ u32 unk0;
    /** 0x04 */ u16 unk4;
    /** 0x06 */ u16 unk6;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u32 unk14;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u32 unk20;
} func_801A3824_rec;

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
    /** 0x28 */ u32 unk28;
    /** 0x2C */ u16 unk2C;
    /** 0x2E */ u16 unk2E;
    /** 0x30 */ u32 unk30;
} func_801A3824_packet;

void func_801A2FF8(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801A8BF4->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801A8BF4->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

void func_801A30CC(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 scale = rcos(arg0);

    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * scale) >> 12;
    arg2->vz = (-rcos(arg1) * scale) >> 12;
}

s32 func_801A3154(func_801A3154_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unk14, (s16)arg0->unk10, -(arg0->unk10 >> 2));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801A8C4C;
    prim->anim = arg0->unkC;
    prim->frame = arg0->unk14.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk14.vx += arg0->unk1C.vx;
    arg0->unk14.vy += arg0->unk1C.vy;
    arg0->unk14.vz += arg0->unk1C.vz;
    arg0->unk14.pad++;
    return arg0->unk14.pad >= arg0->unk1C.pad ? 2 : 0;
}

s32 func_801A3234(func_801A3234_arg0 *arg0) {
    func_801A2274_arg2 req;

    effectMatrixSetRotY(0, &req.unk0);
    req.unk0.t[0] = arg0->unkC.vx;
    req.unk0.t[1] = arg0->unkC.vy;
    req.unk0.t[2] = arg0->unkC.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801AAC58->unk1520;
    return effectPoseWalk(arg0->unk14, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void *func_801A32C4(func_801A3E2C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A32C4_rec *rec;
    func_801A32C4_packet *p;
    func_801A32C4_packet *poly;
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

    data = (s32 *)arg0->unk34;
    count = *data;
    verts = (s32 *)arg0->unk4;
    arg0->unk34 = (u8 *)(data + 1);
    rec = (func_801A32C4_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk4];
        if (arg0->unk48.pad < ONE) {
            gte_ldv3(&arg0->unk48, &verts[rec->unk6], &verts[rec->unk8]);
            gte_rtpt();
            setlen(p, 9);
            p->unk4 = rec->unk0;
            p->unkC = rec->unkC;
            p->unk14 = rec->unk10;
            uv = rec->unk14;
            p->unk1C = uv;
            p->unk24 = uv >> 16;
            gte_stflg(&arg0->unk44);
            if (!(arg0->unk44 & (FUNC_801A32C4_GTE_FLAG_20000 | FUNC_801A32C4_GTE_FLAG_40000))) {
                gte_nclip();
                clip = 0;
                gte_stopz(&arg0->unk38);
                if (arg0->unk38 >= 0 || (arg0->unk1C & 0x10)) {
                    gte_stsxy3(&p->unk8, &p->unk10, &p->unk18);
                    gte_ldv0(&verts[rec->unkA]);
                    gte_rtps();
                    if (p->unk8 > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip = FUNC_801A32C4_FLAG_1;
                    }
                    if (p->unk10 > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip |= FUNC_801A32C4_FLAG_2;
                    }
                    if (p->unk18 > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip |= FUNC_801A32C4_FLAG_4;
                    }
                    if (p->unkA > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_10;
                    }
                    if (p->unk12 > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_20;
                    }
                    if (p->unk1A > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_40;
                    }
                    gte_stsxy(&p->unk20);
                    gte_avsz4();
                    if (p->unk20 > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip |= FUNC_801A32C4_FLAG_8;
                    }
                    if (p->unk22 > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_80;
                    }
                    if ((clip & (FUNC_801A32C4_FLAG_1 | FUNC_801A32C4_FLAG_2 | FUNC_801A32C4_FLAG_4 | FUNC_801A32C4_FLAG_8)) != (FUNC_801A32C4_FLAG_1 | FUNC_801A32C4_FLAG_2 | FUNC_801A32C4_FLAG_4 | FUNC_801A32C4_FLAG_8) &&
                        (clip & (FUNC_801A32C4_FLAG_10 | FUNC_801A32C4_FLAG_20 | FUNC_801A32C4_FLAG_40 | FUNC_801A32C4_FLAG_80)) != (FUNC_801A32C4_FLAG_10 | FUNC_801A32C4_FLAG_20 | FUNC_801A32C4_FLAG_40 | FUNC_801A32C4_FLAG_80)) {
                        gte_stotz(&arg0->unk40);
                        if (arg0->unk48.pad != 0) {
                            gte_ldrgb(&p->unk4);
                            gte_lddp(arg0->unk48.pad);
                            gte_dpcs();
                            gte_strgb(&p->unk4);
                        }
                        ot = &arg1[arg0->unk40 >> arg2];
                        if (arg0->unk20 != 0) {
                            u0 = *(u8 *)&p->unkC + arg0->unk20;
                            u1 = *(u8 *)&p->unk14 + arg0->unk20;
                            u2 = *(u8 *)&p->unk1C + arg0->unk20;
                            u3 = *(u8 *)&p->unk24 + arg0->unk20;
                            if ((u0 | u1 | u2 | u3) >= 256) {
                                *(u8 *)&p->unkC = u0 - arg0->unk2C.w;
                                *(u8 *)&p->unk14 = u1 - arg0->unk2C.w;
                                *(u8 *)&p->unk1C = u2 - arg0->unk2C.w;
                                *(u8 *)&p->unk24 = u3 - arg0->unk2C.w;
                            } else {
                                *(u8 *)&p->unkC = u0;
                                *(u8 *)&p->unk14 = u1;
                                *(u8 *)&p->unk1C = u2;
                                *(u8 *)&p->unk24 = u3;
                            }
                            poly = p;
                            p++;
                            window = (DR_TWIN *)p;
                            p = (func_801A32C4_packet *)(window + 1);
                            setTexWindow(window, &arg0->unk24);
                            addPrim(ot, window);
                            addPrim(ot, poly);
                            window = (DR_TWIN *)p;
                            p = (func_801A32C4_packet *)(window + 1);
                            setTexWindow(window, &arg0->unk2C);
                            addPrim(ot, window);
                        } else {
                            addPrim(ot, p);
                            p++;
                        }
                    }
                }
            }
        }
    }
    arg0->unk34 = (u8 *)rec;
    return p;
}

void *func_801A3824(func_801A3E2C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A3824_rec *rec;
    func_801A3824_packet *p;
    func_801A3824_packet *poly;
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

    data = (s32 *)arg0->unk34;
    count = *data;
    verts = (s32 *)arg0->unk4;
    arg0->unk34 = (u8 *)(data + 1);
    rec = (func_801A3824_rec *)(data + 1);
    p = arg3;
    for (i = 0; i < count; i++, rec++) {
        arg0->unk48 = *(SVECTOR *)&verts[rec->unk4];
        if (arg0->unk48.pad < ONE) {
            gte_ldv3(&arg0->unk48, &verts[rec->unk6], &verts[rec->unk8]);
            gte_rtpt();
            setlen(p, 12);
            p->unk4 = rec->unk0;
            if (arg0->unk1C & 2) {
                p->unk4 |= 0x02000000;
            }
            if (arg0->unk1C & 8) {
                p->unk4 &= ~0x02000000;
            }
            p->unkC = rec->unkC;
            p->unk18 = rec->unk10;
            uv = rec->unk14;
            p->unk24 = uv;
            p->unk30 = uv >> 16;
            gte_stflg(&arg0->unk44);
            if (!(arg0->unk44 & (FUNC_801A32C4_GTE_FLAG_20000 | FUNC_801A32C4_GTE_FLAG_40000))) {
                gte_nclip();
                clip = 0;
                gte_stopz(&arg0->unk38);
                if (arg0->unk38 >= 0 || (arg0->unk1C & 0x20)) {
                    gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
                    gte_ldv0(&verts[rec->unkA]);
                    gte_rtps();
                    if (p->unk8 > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip = FUNC_801A32C4_FLAG_1;
                    }
                    if (p->unk14 > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip |= FUNC_801A32C4_FLAG_2;
                    }
                    if (p->unk20 > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip |= FUNC_801A32C4_FLAG_4;
                    }
                    if (p->unkA > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_10;
                    }
                    if (p->unk16 > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_20;
                    }
                    if (p->unk22 > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_40;
                    }
                    gte_stsxy(&p->unk2C);
                    gte_avsz4();
                    if (p->unk2C > FUNC_801A32C4_SCREEN_WIDTH) {
                        clip |= FUNC_801A32C4_FLAG_8;
                    }
                    if (p->unk2E > FUNC_801A32C4_SCREEN_HEIGHT) {
                        clip |= FUNC_801A32C4_FLAG_80;
                    }
                    if ((clip & (FUNC_801A32C4_FLAG_1 | FUNC_801A32C4_FLAG_2 | FUNC_801A32C4_FLAG_4 | FUNC_801A32C4_FLAG_8)) != (FUNC_801A32C4_FLAG_1 | FUNC_801A32C4_FLAG_2 | FUNC_801A32C4_FLAG_4 | FUNC_801A32C4_FLAG_8) &&
                        (clip & (FUNC_801A32C4_FLAG_10 | FUNC_801A32C4_FLAG_20 | FUNC_801A32C4_FLAG_40 | FUNC_801A32C4_FLAG_80)) != (FUNC_801A32C4_FLAG_10 | FUNC_801A32C4_FLAG_20 | FUNC_801A32C4_FLAG_40 | FUNC_801A32C4_FLAG_80)) {
                        gte_stotz(&arg0->unk40);
                        if (arg0->unk48.pad != 0) {
                            gte_ldrgb3(&rec->unk18, &rec->unk1C, &rec->unk20);
                            gte_lddp(arg0->unk48.pad);
                            gte_dpct();
                            gte_strgb3(&p->unk10, &p->unk1C, &p->unk28);
                            gte_ldrgb(&p->unk4);
                            gte_dpcs();
                            gte_strgb(&p->unk4);
                        } else {
                            p->unk10 = rec->unk18;
                            p->unk1C = rec->unk1C;
                            p->unk28 = rec->unk20;
                        }
                        ot = &arg1[arg0->unk40 >> arg2];
                        if (arg0->unk20 != 0) {
                            u0 = *(u8 *)&p->unkC + arg0->unk20;
                            u1 = *(u8 *)&p->unk18 + arg0->unk20;
                            u2 = *(u8 *)&p->unk24 + arg0->unk20;
                            u3 = *(u8 *)&p->unk30 + arg0->unk20;
                            if ((u0 | u1 | u2 | u3) >= 256) {
                                *(u8 *)&p->unkC = u0 - arg0->unk2C.w;
                                *(u8 *)&p->unk18 = u1 - arg0->unk2C.w;
                                *(u8 *)&p->unk24 = u2 - arg0->unk2C.w;
                                *(u8 *)&p->unk30 = u3 - arg0->unk2C.w;
                            } else {
                                *(u8 *)&p->unkC = u0;
                                *(u8 *)&p->unk18 = u1;
                                *(u8 *)&p->unk24 = u2;
                                *(u8 *)&p->unk30 = u3;
                            }
                            poly = p;
                            p++;
                            window = (DR_TWIN *)p;
                            p = (func_801A3824_packet *)(window + 1);
                            setTexWindow(window, &arg0->unk24);
                            addPrim(ot, window);
                            addPrim(ot, poly);
                            window = (DR_TWIN *)p;
                            p = (func_801A3824_packet *)(window + 1);
                            setTexWindow(window, &arg0->unk2C);
                            addPrim(ot, window);
                        } else {
                            addPrim(ot, p);
                            p++;
                        }
                    }
                }
            }
        }
    }
    arg0->unk34 = (u8 *)rec;
    return p;
}

void *func_801A3E2C(func_801A3E2C_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unk34 = (u8 *)arg0->unk0 + arg0->unk0->unk0;
    gte_ldfcb(arg0->unk8.bytes[0], arg0->unk8.bytes[1], arg0->unk8.bytes[2]);
    arg0->unk34 += 0xC;
    arg3 = func_801A32C4(arg0, arg1, arg2, arg3);
    arg0->unk34 += 0xC;
    return func_801A3824(arg0, arg1, arg2, arg3);
}

void func_801A3EC8(func_801A4198_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s16 m[3][3]; // the rotation of a matrix; the original reserves no room for more
    SVECTOR *in = arg0->unk8;
    s32 count = arg0->unk4;
    D_801AAC5C_Struct *buffer = D_801AAC58;
    SVECTOR *out;
    s32 fade;
    s16 angle;
    s32 slow;
    s32 fast;

    effectMatrixSetRotZ(arg1, (MATRIX *)m);
    out = buffer->unk1520;
    if (arg5 != ONE) {
        m[0][0] = (m[0][0] * arg5) >> 12;
        m[1][0] = (m[1][0] * arg5) >> 12;
        m[0][1] = (m[0][1] * arg5) >> 12;
        m[1][1] = (m[1][1] * arg5) >> 12;
    }
    SetRotMatrix((MATRIX *)m);
    do {
        gte_ldv0(in);
        gte_mvmva(1, 0, 0, 3, 0);
        fade = in->pad - arg4;
        if (fade < 0) {
            fade = -fade;
        }
        if (fade > ONE) {
            fade = ONE;
        }
        out->pad = fade;
        angle = in->pad;
        in++;
        slow = D_801A8C58[angle >> 1];
        fast = D_801A8C58[angle];
        gte_stsv(out);
        out->vy -= (arg2 * slow + arg3 * fast) >> 12;
        out++;
        count--;
    } while (count != 0);
}

void func_801A40A0(MATRIX *arg0, func_801A4198_arg0 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    func_801A3E2C_arg0 *prim;
    void **head;

    func_801A3EC8(arg1, arg2, arg3, arg4, arg5, arg7);
    prim = func_800B3698(sizeof(func_801A3E2C_arg0));
    prim->unk24.x = prim->unk24.y = 0;
    prim->unk24.w = prim->unk24.h = 0x100;
    prim->unk2C.x = prim->unk2C.y = 0;
    prim->unk2C.w = 0x80;
    prim->unk2C.h = 0x100;
    prim->unk20 = arg6 & 0x7F;
    prim->unk0 = arg1;
    prim->unk8.word = 0;
    prim->unk4 = D_801AAC58->unk1520;
    SetRotMatrix(arg0);
    SetTransMatrix(arg0);
    head = &D_801A8C4C;
    *head = func_801A3E2C(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(func_801A3E2C_arg0));
}

void func_801A4198(func_801A4198_arg0 *arg0) {
    SVECTOR *v = arg0->unk8;
    s32 i = arg0->unk4;

    do {
        i--;
        v->pad = -v->vz;
        v++;
    } while (i != 0);
}

s32 func_801A41C0(func_801A41C0_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR center;
    SVECTOR mouth;
    VECTOR dir;
    MATRIX m;
    MATRIX world;
    func_801A3154_arg0 *spark;
    func_801A3154_arg0 *drop;
    func_801A3154_arg0 *ember;
    func_801A3234_arg0 *flash;
    s32 time;
    s32 weight;
    s32 half;
    s32 offset;
    s32 fade;
    s32 size;
    s32 angle;
    s32 radius;
    s32 i;
    s32 j;

    time = arg0->unkC;
    if (time < 22) {
        weight = (time << 12) / 22;
        offset = (weight - 0x800) >> 1;
        center.vx = arg0->unk14.vx + offset;
        center.vz = arg0->unk14.vz - offset;
        center.vy = arg0->unk10->unk024;
        func_801A2FF8(&D_801A8C50, &mouth);
        dir.vx = center.vx - mouth.vx;
        dir.vy = mouth.vy - center.vy;
        dir.vz = mouth.vz - center.vz;
        dir.vx = dir.vy = dir.vz = func_800B51F8(&dir, &m);
        ScaleMatrix(&m, &dir);
        m.t[0] = mouth.vx;
        m.t[1] = mouth.vy;
        m.t[2] = mouth.vz;
        CompMatrix(&D_800F02C8, &m, &world);
        if (arg0->unkC < 12) {
            fade = 0x800 - (12 - arg0->unkC) * 558;
        } else {
            fade = 0x800;
            if (arg0->unkC >= 15) {
                fade = (arg0->unkC - 14) * 877 + 0x800;
            }
        }
        size = ONE;
        if (arg0->unkC >= 11) {
            size = (22 - arg0->unkC) * 372;
        }
        func_801A40A0(&world, &D_801A525C, arg0->unkC * 16, rsin(weight >> 1) / 4 + 250, -weight / 8, fade, -arg0->unkC * 8, size);
        fade = 0x800 - (12 - arg0->unkC) * 558;
        if (fade > 0) {
            fade *= 2;
        }
        if (arg0->unkC < 3) {
            size = ONE;
        } else {
            size = (22 - arg0->unkC) * 372;
        }
        half = weight >> 1;
        func_801A40A0(&world, &D_801A5F6C, arg0->unkC * 16, rsin(half) / 4 + 350, rsin(half) / 8, fade, -arg0->unkC * 8, size);
        func_801A40A0(&world, &D_801A5F6C, -arg0->unkC * 16, rsin(half) / 4 + 150, -rsin(weight) / 8, fade, -arg0->unkC * 8, size);
    }
    if ((u32)(arg0->unkC - 10) < 20) {
        if ((u32)(arg0->unkC - 14) < 8) {
            i = 1; // the match needs the count to go down
            SetRotMatrix(&m);
            do {
                spark = func_800B2A84(&D_801A8BF8, func_801A3154);
                if (spark != NULL) {
                    spark->unkC = &D_801A50B0;
                    spark->unk14.vx = arg0->unk14.vx + (rand() & 0x1FF) - 0x100;
                    spark->unk14.vz = arg0->unk14.vz + (rand() & 0x1FF) - 0x100;
                    spark->unk14.vy = arg0->unk10->unk024 + ((rand() * arg0->unk10->unk092) >> 15);
                    spark->unk1C.vx = spark->unk1C.vz = spark->unk1C.vy = 0;
                    spark->unk1C.pad = 16;
                    spark->unk14.pad = 0;
                    spark->unk10 = (rand() & 0x1FF) + 1500;
                }
                spark = func_800B2A84(&D_801A8BF8, func_801A3154);
                if (spark != NULL) {
                    spark->unkC = &D_801A4E28;
                    spark->unk14.vx = arg0->unk14.vx + (rand() & 0xFF) - 0x80;
                    spark->unk14.vz = arg0->unk14.vz + (rand() & 0xFF) - 0x80;
                    spark->unk14.vy = arg0->unk10->unk024 + ((rand() * arg0->unk10->unk092) >> 15);
                    spark->unk1C.vx = 0;
                    spark->unk1C.vz = -32 - (rand() & 0xF);
                    spark->unk1C.vy = -32 - (rand() & 0xF);
                    gte_ldv0(&spark->unk1C);
                    gte_mvmva(1, 0, 0, 3, 0);
                    spark->unk1C.pad = 12;
                    spark->unk14.pad = 0;
                    spark->unk10 = (rand() & 0x3FF) + 2000;
                    gte_stsv(&spark->unk1C);
                }
            } while (--i != 0);
        }
        effectMatrixSetRotY(0, &req.unk0);
        req.unk0.t[0] = arg0->unk14.vx;
        req.unk0.t[1] = arg0->unk14.vy;
        req.unk0.t[2] = arg0->unk14.vz;
        CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801AAC58->unk1520;
        effectPoseWalk(arg0->unk1C, func_801A2274, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801A8AB0, 0, 0x80);
    }
    if ((u32)(arg0->unkC - 2) < 10) {
        j = 3; // the match needs the count to go down
        SetRotMatrix(&m);
        do {
            drop = func_800B2A84(&D_801A8BF8, func_801A3154);
            if (drop != NULL) {
                drop->unkC = &D_801A4F6C;
                drop->unk14 = mouth;
                angle = rand();
                radius = (rand() & 0xF) + 0x20;
                drop->unk1C.vx = (rsin(angle) * radius) >> 12;
                drop->unk1C.vy = (rcos(angle) * radius) >> 12;
                drop->unk1C.vz = -32 - (rand() & 0x10);
                gte_ldv0(&drop->unk1C);
                gte_mvmva(1, 0, 0, 3, 0);
                drop->unk1C.pad = 12;
                drop->unk14.pad = 0;
                drop->unk10 = (rand() & 0x1FF) + 1000;
                gte_stsv(&drop->unk1C);
            }
        } while (--j != -1);
    }
    if ((u32)(arg0->unkC - 8) < 14) {
        flash = func_800B2A84(&D_801A8C08, func_801A3234);
        if (flash != NULL) {
            flash->unkC = center;
            effectPoseInit(&D_801A8280, flash->unk14, sizeof(flash->unk14));
        }
        i = 1; // the match needs the count to go down
        SetRotMatrix(&m);
        do {
            ember = func_800B2A84(&D_801A8BF8, func_801A3154);
            if (ember != NULL) {
                ember->unkC = &D_801A4E28;
                ember->unk14 = center;
                ember->unk1C.vx = 0;
                ember->unk1C.vz = -16 - (rand() & 0xF);
                ember->unk1C.vy = -32 - (rand() & 0xF);
                gte_ldv0(&ember->unk1C);
                gte_mvmva(1, 0, 0, 3, 0);
                ember->unk1C.pad = 12;
                ember->unk14.pad = 0;
                ember->unk10 = (rand() & 0x3FF) + 2000;
                gte_stsv(&ember->unk1C);
            }
        } while (--i != 0);
    }
    if (arg0->unkC == 15) {
        func_800BFE1C(D_801A8BF0->anims->parts);
    }
    arg0->unkC++;
    return arg0->unkC >= 30 ? 2 : 0;
}

s32 func_801A4A58(func_801A4A58_arg0 *arg0) {
    func_801A41C0_arg0 *task;
    s32 running;
    s32 flashes;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801A8C4C = D_801AAC58->unk1A40[0];
    } else {
        arg0->unk10 = 1;
        D_801A8C4C = D_801AAC58->unk1A40[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801A8C18, &D_801AAC58->unk1380, sizeof(D_801AAC58->unk1380), 1);
            func_800B2A00(&D_801A8BF8, D_801AAC58->unk0, sizeof(D_801AAC58->unk0[0]), 64);
            func_800B2A00(&D_801A8C08, D_801AAC58->unk900, sizeof(D_801AAC58->unk900[0]), 32);
            task = func_800B2A84(&D_801A8C18, func_801A41C0);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A41C0_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            task->unk10 = &D_800EF2D0[D_801A8BF0->anims->parts[0].half[0].unk0];
            effectPoseInit(&D_801A6C7C, task->unk1C, sizeof(task->unk1C));
            func_800C6DEC(task->unk10, &task->unk14);
            func_801A4198(&D_801A525C);
            func_801A4198(&D_801A5F6C);
        }
    }
    if (arg0->unkF != 0) {
        running = func_800B2B68(&D_801A8C18);
        func_800B2B68(&D_801A8BF8);
        flashes = func_800B2B68(&D_801A8C08);
        if (arg0->unkF != 0 && running == 0 && flashes == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4C48(EffectAnimSet *arg0) {
    func_801A4A58_arg0 *task;

    func_800BB084(&D_801AAC5C);
    D_801AAC58 = &D_801AAC5C;
    D_801A8BF0 = arg0;
    D_801A8BF4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801A8C28, &D_801A8C38, sizeof(D_801A8C38), 1);
    task = func_800B2A84(&D_801A8C28, func_801A4A58);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801A8958);
    return &D_801A8C28;
}
