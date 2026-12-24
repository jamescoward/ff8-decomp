#include "common.h"
#include "battle.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object14.h"
#include "battle/bc_object15.h"
#include "battle/bc_object16.h"
#include "effect/lib/pose.h"
#include "effect/effect_319_20E0.h"
#include "psxsdk/libc.h"
#include "psxsdk/libgte.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "effect/effect_319_2F58.h"
#include "battle/bc_object1.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 padF;
    /** 0x10 */ s32 unk10;
} func_801A3AC4_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE[0x2];
    /** 0x10 */ SVECTOR unk10;
} func_801A3410_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ EffectJoint *unkC;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x2];
} func_801A34B8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[0x4A];
    /** 0x058 */ BattleEffectSlot *unk58;
    /** 0x05C */ SVECTOR unk5C;
    /** 0x064 */ SVECTOR unk64;
    /** 0x06C */ SVECTOR unk6C;
    /** 0x074 */ SVECTOR unk74;
    /** 0x07C */ SVECTOR unk7C;
    /** 0x084 */ MATRIX unk84;
    /** 0x0A4 */ MATRIX unkA4;
    /** 0x0C4 */ s32 unkC4[218];
    /** 0x42C */ s32 unk42C[283];
} func_801A363C_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ u8 *unk4;
} D_801AA3DC_Struct_Unk8;

typedef struct {
    /** 0x0 */ u8 unk0;
    /** 0x1 */ u8 unk1;
    /** 0x2 */ u8 unk2;
    /** 0x3 */ u8 unk3;
    /** 0x4 */ u8 unk4;
    /** 0x5 */ u8 pad5[0x3];
    /** 0x8 */ D_801AA3DC_Struct_Unk8 unk8[8];
} D_801AA3DC_Struct;

typedef struct {
    /** 0x00000 */ func_801A363C_arg0 unk0;
    /** 0x00898 */ func_801A34B8_arg0 unk898[5];
    /** 0x00924 */ func_801A3410_arg0 unk924[16];
    /** 0x00AA4 */ D_801AA3DC_Struct unkAA4;
    /** 0x00AEC */ SVECTOR unkAEC[70];
    /** 0x00D1C */ u8 unkD1C[2][0x10000];
    /** 0x20D1C */ u8 unk20D1C[1];
} D_801AA460_Struct;

extern BattleSpriteAnim D_801A3DD4;
extern s32 D_801A3EE4[];
extern EffectPoseModel D_801A4FEC;
extern EffectPoseModel D_801A6E44;
extern u8 D_801AA0C0[];
extern u8 D_801AA22C[];
extern D_801AA3DC_Struct *D_801AA3DC;
extern EffectAnimSet *D_801AA3E0;
extern BattleEffectSlot *D_801AA3E4;
extern func_800B2A84_List D_801AA3E8;
extern func_800B2A84_List D_801AA3F8;
extern func_800B2A84_List D_801AA408;
extern func_800B2A84_List D_801AA418;
extern func_801A3AC4_arg0 D_801AA428;
extern SVECTOR D_801AA43C;
extern SVECTOR D_801AA444;
extern SVECTOR D_801AA44C;
extern D_801AA460_Struct *D_801AA45C;
extern D_801AA460_Struct D_801AA460;

void func_801A2F90(s32 arg0);
void func_801A3098(void);
static s32 func_801A31CC(s32 arg0);
void func_801A32F4(SVECTOR *arg0, SVECTOR *arg1);
void func_801A3384(SVECTOR *arg0, SVECTOR *arg1);
s32 func_801A3410(func_801A3410_arg0 *arg0);
s32 func_801A34B8(func_801A34B8_arg0 *arg0);
void func_801A359C(s32 arg0, s16 arg1, s16 arg2, s16 arg3);
s32 func_801A363C(func_801A363C_arg0 *arg0);
s32 func_801A3AC4(func_801A3AC4_arg0 *arg0);

void func_801A2F58(D_801AA3DC_Struct *arg0) {
    D_801AA3DC = arg0;
    arg0->unk0 = 0;
    D_801AA3DC->unk1 = 0;
    D_801AA3DC->unk3 = D_801AA3DC->unk4 = 0;
    D_801AA3DC->unk2 = 1;
}

void func_801A2F90(s32 arg0) {
    D_801AA3DC_Struct_Unk8 *entry = &D_801AA3DC->unk8[D_801AA3DC->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801AA3DC->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801AA3DC->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801AA3DC->unk2);
        D_801AA3DC->unk1 = entry->unk0 - 3;
    } else {
        D_801AA3DC->unk1 = 0;
    }
    D_801AA3DC->unk4++;
    D_801AA3DC->unk0 = 0;
}

void func_801A3060(s16 arg0, u8 *arg1, s16 arg2) {
    D_801AA3DC_Struct *list = D_801AA3DC;
    D_801AA3DC_Struct_Unk8 *entry = &list->unk8[list->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3098(void) {
    D_801AA3DC_Struct_Unk8 *entry;

    if (PSX_NULLABLE(D_801AA3DC)->unk0 != 0) {
        return;
    }
    if (PSX_NULLABLE(D_801AA3DC)->unk4 < PSX_NULLABLE(D_801AA3DC)->unk3) {
        entry = &D_801AA3DC->unk8[D_801AA3DC->unk4];
        if (D_801AA3DC->unk1 != 0) {
            D_801AA3DC->unk1--;
        } else {
            func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A2F90);
            D_801AA3DC->unk0 = 1;
        }
    } else if (PSX_NULLABLE(D_801AA3DC)->unk1 != 0) {
        D_801AA3DC->unk1--;
    }
}

s32 func_801A3144(void) {
    if (D_801AA3DC->unk3 != D_801AA3DC->unk4 || D_801AA3DC->unk0 != 0 || D_801AA3DC->unk2 == 0 || D_801AA3DC->unk1 != 0) {
        func_801A3098();
        return 1;
    }
    D_801AA3DC->unk3 = D_801AA3DC->unk4 = 0;
    D_801AA3DC->unk2 = 1;
    return 0;
}

static s32 func_801A31CC(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801AA3DC->unk4 && D_801AA3DC->unk2 != 0 && D_801AA3DC->unk1 == 0) || arg0 + 1 < D_801AA3DC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A3098();
    }
    return ready;
}

static s32 func_801A3260(s32 arg0) {
    s32 ready = 0;

    if ((arg0 < D_801AA3DC->unk4 && D_801AA3DC->unk2 != 0 && D_801AA3DC->unk1 == 0) || arg0 + 1 < D_801AA3DC->unk4) {
        ready = 1;
    }
    if (ready == 0) {
        func_801A3098();
    }
    return ready;
}

void func_801A32F4(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale = rcos(arg0->vx);

    arg1->vy = -rsin(arg0->vx);
    arg1->vx = (rsin(arg0->vy) * scale) >> 12;
    arg1->vz = (-rcos(arg0->vy) * scale) >> 12;
}

void func_801A3384(SVECTOR *arg0, SVECTOR *arg1) {
    s32 scale;

    arg1->vz = rcos(arg0->vx);
    scale = -rsin(arg0->vx);
    arg1->vx = (rsin(arg0->vz) * scale) >> 12;
    arg1->vy = (-rcos(arg0->vz) * scale) >> 12;
}

s32 func_801A3410(func_801A3410_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;
    s32 unused[6]; // the original reserves this stack space

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, 4096, -1024);
    head = &D_801AA3D8;
    prim->anim = &D_801A3DD4;
    prim->frame = arg0->unkC;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC++;
    return arg0->unkC >= 10 ? 2 : 0;
}

s32 func_801A34B8(func_801A34B8_arg0 *arg0) {
    VECTOR scale;

    arg0->unk10--;
    if (arg0->unk10 <= 0) {
        arg0->unk10 = 0;
        arg0->unk12 += arg0->unk14;
        if (arg0->unk12 > ONE) {
            arg0->unk12 = ONE;
        }
        arg0->unk16 += arg0->unk18;
        if (arg0->unk16 > ONE) {
            arg0->unk16 = ONE;
        }
        if (arg0->unk16 >= ONE && arg0->unk12 >= ONE) {
            return 2;
        }
    }
    scale.vx = scale.vy = arg0->unk16;
    scale.vz = arg0->unk12;
    ScaleMatrix(&arg0->unkC->mtx, &scale);
    return 0;
}

void func_801A359C(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    func_801A34B8_arg0 *task = func_800B2A84(&D_801AA3F8, func_801A34B8);
    EffectSkeleton *skeleton = D_801AA3E4->unk060.mesh->skeleton;

    task->unk10 = arg1;
    task->unk18 = arg2;
    task->unk14 = arg3;
    task->unk12 = 0;
    task->unk16 = 0;
    task->unkC = &skeleton->joints[arg0];
}

s32 func_801A363C(func_801A363C_arg0 *arg0) {
    func_801A21E4_arg2 req;
    VECTOR dir;
    SVECTOR pos;
    BattleEffectPrim *prim;
    func_801A3410_arg0 *spark;
    u32 time;
    s32 weight;
    s32 i;

    if (arg0->unkC == 2) {
        func_800B3960(D_801AA3E4, 13, 0x800, &arg0->unk5C);
        dir.vx = arg0->unk64.vx - arg0->unk5C.vx;
        dir.vy = arg0->unk5C.vy - arg0->unk64.vy;
        dir.vz = arg0->unk5C.vz - arg0->unk64.vz;
        func_800B51F8(&dir, &arg0->unk84);
        ApplyMatrixSV(&arg0->unk84, &D_801AA43C, &arg0->unk6C);
        ApplyMatrixSV(&arg0->unk84, &D_801AA444, &arg0->unk74);
        ApplyMatrixSV(&arg0->unk84, &D_801AA44C, &arg0->unk7C);
        dir.vx = -dir.vx;
        dir.vz = -dir.vz;
        func_800B51F8(&dir, &arg0->unkA4);
    }
    time = arg0->unkC - 2;
    if (time < 7) {
        weight = (time << 12) / 6;
        if (time == 0) {
            D_801AA3E4->unk07C &= ~2;
        }
        LoadAverageShort12(&arg0->unk64, &arg0->unk5C, weight, ONE - weight, &pos);
        arg0->unk84.t[0] = pos.vx + arg0->unk6C.vx;
        arg0->unk84.t[1] = pos.vy + arg0->unk6C.vy;
        arg0->unk84.t[2] = pos.vz + arg0->unk6C.vz;
        CompMatrix(&D_800F02C8, &arg0->unk84, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801AA45C->unkAEC;
        effectPoseWalk(arg0->unkC4, func_801A21E4, (EffectDrawRequest *)&req);
        arg0->unk84.t[0] = pos.vx;
        arg0->unk84.t[1] = pos.vy;
        arg0->unk84.t[2] = pos.vz;
        CompMatrix(&D_800F02C8, &arg0->unk84, &req.unk0);
        SetRotMatrix(&req.unk0);
        SetTransMatrix(&req.unk0);
        prim = func_800B3698(sizeof(BattleEffectPrim));
        prim->dispatch = D_801A3EE4;
        prim->flags = 0;
        D_801AA3D8 = (void *)func_800CBC68(prim, D_800FA5E8->ot, 2, (s32)D_801AA3D8);
        func_800B36B8(sizeof(BattleEffectPrim));
    }
    time = arg0->unkC - 7;
    if (time < 32) {
        arg0->unkA4.t[0] = arg0->unk64.vx - arg0->unk6C.vx;
        arg0->unkA4.t[1] = arg0->unk64.vy - arg0->unk6C.vy;
        arg0->unkA4.t[2] = arg0->unk64.vz - arg0->unk6C.vz;
        CompMatrix(&D_800F02C8, &arg0->unkA4, &req.unk0);
        req.unk20 = -0x80;
        req.unk24 = D_801AA45C->unkAEC;
        effectPoseWalk(arg0->unk42C, func_801A21E4, (EffectDrawRequest *)&req);
        if (time - 8 < 7 && !(time & 1)) {
            for (i = 4; i != 0; i--) { // the match needs the count to go down
                spark = func_800B2A84(&D_801AA3E8, func_801A3410);
                if (spark != NULL) {
                    spark->unkC = 0;
                    spark->unk10.vx = arg0->unk64.vx + (rand() & 0x3FF) - 0x200;
                    spark->unk10.vy = arg0->unk64.vy + (rand() & 0x3FF) - 0x200;
                    spark->unk10.vz = arg0->unk64.vz + (rand() & 0x3FF) - 0x200;
                }
            }
        }
    }
    if (arg0->unkC == 1) {
        func_800C4764(D_801AA0C0, 0, 0x80);
    }
    if (arg0->unkC == 12) {
        func_800BFE1C(D_801AA3E0->anims->parts);
    }
    if (arg0->unkC == 27) {
        D_801AA3E4->unk07C |= 2;
        func_801A359C(10, 0, 0x200, 0x400);
        func_801A359C(13, 8, 0x200, 0x400);
        func_801A359C(23, 16, 0x200, 0x400);
        func_801A359C(24, 16, 0x200, 0x400);
        func_801A359C(25, 16, 0x200, 0x400);
    }
    arg0->unkC++;
    if (arg0->unkC >= 39) {
        func_801A3060(0x168, D_801AA45C->unk20D1C, 0);
        return 2;
    }
    return 0;
}

s32 func_801A3AC4(func_801A3AC4_arg0 *arg0) {
    func_801A363C_arg0 *task;
    s32 running;
    s32 scales;
    s32 sparks;
    s32 unused[4]; // the original reserves this stack space

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801AA3D8 = D_801AA45C->unkD1C[0];
    } else {
        arg0->unk10 = 1;
        D_801AA3D8 = D_801AA45C->unkD1C[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkE == 0) {
            arg0->unkE = 1;
            func_800B2A00(&D_801AA408, &D_801AA45C->unk0, sizeof(D_801AA45C->unk0), 1);
            func_800B2A00(&D_801AA3F8, D_801AA45C->unk898, sizeof(D_801AA45C->unk898[0]), 5);
            func_800B2A00(&D_801AA3E8, D_801AA45C->unk924, sizeof(D_801AA45C->unk924[0]), 16);
        }
        task = func_800B2A84(&D_801AA408, func_801A363C);
        effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A363C_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
        task->unk58 = &D_800EF2D0[D_801AA3E0->anims->parts[0].half[0].unk0];
        func_800C6DEC(task->unk58, &task->unk64);
        effectPoseInit(&D_801A4FEC, task->unkC4, sizeof(task->unkC4));
        effectPoseInit(&D_801A6E44, task->unk42C, sizeof(task->unk42C));
        func_801A2F58(&D_801AA45C->unkAA4);
    }
    if (arg0->unkE != 0) {
        running = func_800B2B68(&D_801AA408);
        scales = func_800B2B68(&D_801AA3F8);
        sparks = func_800B2B68(&D_801AA3E8);
    }
    func_801A3098();
    if (arg0->unkE != 0) {
        if (running == 0 && scales == 0 && sparks == 0 && func_801A31CC(0) != 0) {
            return 2;
        }
        arg0->unkC = 0x40;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A3D04(EffectAnimSet *arg0) {
    func_801A3AC4_arg0 *task;

    func_800BB084(&D_801AA460);
    D_801AA45C = &D_801AA460;
    D_801AA3E0 = arg0;
    D_801AA3E4 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AA418, &D_801AA428, sizeof(D_801AA428), 1);
    task = func_800B2A84(&D_801AA418, func_801A3AC4);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AA22C);
    return &D_801AA418;
}
