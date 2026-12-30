/**
 * @file effect_285_3B08.c
 * @brief Thunder Summon
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object11.h"
#include "battle/bc_object12.h"
#include "battle/bc_object13.h"
#include "battle/bc_object14.h"
#include "effect/effect_285_2990.h"
#include "effect/effect_285_3B08.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "effect/lib/rot.h"
#include "psxsdk/inline_c.h"
#include "psxsdk/libc.h"

extern s32 D_801AFFA0[];

extern BattleSpriteAnim D_801A4D24;

extern void *D_801AFF60;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A4264_arg0;

typedef struct {
    /** 0x000 */ func_800B2A84_Node node;
    /** 0x00C */ s16 unkC;
    /** 0x00E */ u8 padE[2];
    /** 0x010 */ s32 unk10[(0x954 - 0x10) / 4];
    /** 0x954 */ s32 unk954[(0x15B8 - 0x954) / 4];
} func_801A4308_arg0; /* 0x15B8 */

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801AFF9C_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801AFF9C_Entry unk8[0];
} D_801AFF9C_Struct;

#define D_801AFFBC_UNK0_COUNT 64

#define D_801AFFBC_UNK500_COUNT 1

typedef struct {
    /** 0x0000 */ func_801A4264_arg0 unk0[D_801AFFBC_UNK0_COUNT];
    /** 0x0500 */ func_801A4308_arg0 unk500[D_801AFFBC_UNK500_COUNT];
    /** 0x1AB8 */ SVECTOR unk1AB8[112];
    /** 0x1E38 */ D_801AFF9C_Struct unk1E38;
    /** 0x1E40 */ D_801AFF9C_Entry unk1E40[8]; // the entries of unk1E38
    /** 0x1E80 */ u8 unk1E80[2][0x10000];
    /** 0x21E80 */ u8 unk21E80[1]; // the end of the struct is not known
} D_801AFFBC_Struct;

extern D_801AFFBC_Struct D_801AFFBC;

extern D_801AFFBC_Struct *D_801AFF78;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A49E8_arg0;

extern func_801A49E8_arg0 D_801AFF48;

extern func_800B2A84_List D_801AFF38;

extern BattleEffectSlot *D_801AFF14;

extern EffectAnimSet *D_801AFF10;

extern func_800B2A84_List D_801AFF18;

extern func_800B2A84_List D_801AFF28;

extern s16 D_801AFF5C;

extern s32 D_801AFF64;

extern SVECTOR D_801AFF68[2];

extern EffectPoseModel D_801A4DE8;

extern EffectPoseModel D_801A9D2C;

extern u8 D_801AFCD4[];

extern u8 D_801AFDAC[];

s32 func_801A4308(func_801A4308_arg0 *arg0);

s32 func_801A49E8(func_801A49E8_arg0 *arg0);

s32 func_801A4264(func_801A4264_arg0 *arg0);

void func_801A3B40(s32 arg0);

extern D_801AFF9C_Struct *D_801AFF9C;

void func_801A3C48(void);

void func_801A3B08(D_801AFF9C_Struct *arg0) {
    D_801AFF9C = arg0;
    arg0->unk0 = 0;
    D_801AFF9C->unk1 = 0;
    D_801AFF9C->unk3 = D_801AFF9C->unk4 = 0;
    D_801AFF9C->unk2 = 1;
}

void func_801A3B40(s32 arg0) {
    D_801AFF9C_Entry *entry = &D_801AFF9C->unk8[D_801AFF9C->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801AFF9C->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801AFF9C->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801AFF9C->unk2);
        D_801AFF9C->unk1 = entry->unk0 - 3;
    } else {
        D_801AFF9C->unk1 = 0;
    }
    D_801AFF9C->unk4++;
    D_801AFF9C->unk0 = 0;
}

void func_801A3C10(s16 arg0, u8 *arg1, s16 arg2) {
    D_801AFF9C_Struct *queue = D_801AFF9C;
    D_801AFF9C_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3C48(void) {
    D_801AFF9C_Entry *entry;

    if (D_801AFF9C->unk0 == 0) {
        if (D_801AFF9C->unk4 < D_801AFF9C->unk3) {
            entry = &D_801AFF9C->unk8[D_801AFF9C->unk4];
            if (D_801AFF9C->unk1 != 0) {
                D_801AFF9C->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A3B40);
                D_801AFF9C->unk0 = 1;
            }
        } else if (D_801AFF9C->unk1 != 0) {
            D_801AFF9C->unk1--;
        }
    }
}

s32 func_801A3CF4(void) {
    if (D_801AFF9C->unk3 != D_801AFF9C->unk4 || D_801AFF9C->unk0 != 0 || D_801AFF9C->unk2 == 0 || D_801AFF9C->unk1 != 0) {
        func_801A3C48();
        return 1;
    }
    D_801AFF9C->unk3 = D_801AFF9C->unk4 = 0;
    D_801AFF9C->unk2 = 1;
    return 0;
}

s32 func_801A3D7C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFF9C->unk4 && D_801AFF9C->unk2 != 0 && D_801AFF9C->unk1 == 0) || arg0 + 1 < D_801AFF9C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C48();
    }
    return passed;
}

s32 func_801A3E10(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801AFF9C->unk4 && D_801AFF9C->unk2 != 0 && D_801AFF9C->unk1 == 0) || arg0 + 1 < D_801AFF9C->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C48();
    }
    return passed;
}

void func_801A3EA4(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    s32 index = arg0->pad;
    EffectJoint *joints = D_801AFF14->unk060.mesh->skeleton->joints;

    CompMatrix(&D_801AFF14->mtx, &joints[index].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static void func_801A3F78(s32 arg0, s32 arg1, s32 arg2) {
    MATRIX rotY;
    MATRIX rotX;
    SVECTOR offset;

    effectMatrixSetRotY(arg1, &rotY);
    if (arg0 != 0) {
        effectMatrixSetRotX(arg0, &rotX);
        MulMatrix(&rotY, &rotX);
    }
    D_800E3D70.vy = D_800E3D78.vy + ((D_800E3D70.vy - D_800E3D78.vy) * arg2 >> 12);
    offset.vx = (D_800E3D70.vx - D_800E3D78.vx) * arg2 >> 12;
    offset.vy = (D_800E3D70.vy - D_800E3D78.vy) * arg2 >> 12;
    offset.vz = (D_800E3D70.vz - D_800E3D78.vz) * arg2 >> 12;
    ApplyMatrixSV(&rotY, &offset, &offset);
    D_800E3D70.vx = D_800E3D78.vx + offset.vx;
    D_800E3D70.vy = D_800E3D78.vy + offset.vy;
    D_800E3D70.vz = D_800E3D78.vz + offset.vz;
}

void func_801A40C8(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801AFFA0[i] = D_800EF2D0[i].flags;
    }
}

void func_801A4100(s32 arg0) {
    s32 i;
    s32 j;

    // The match needs both loops to count down through the arrays.
    for (i = 3; i != -1; i--) {
        D_800EF738[i].unk001_1 = arg0 & 1;
    }
    for (j = D_800EF2D0_COUNT - 1; j != -1; j--) {
        if (arg0 != 0) {
            D_800EF2D0[j].flags = (D_800EF2D0[j].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801AFFA0[j] & BATTLE_SLOT_FLAG_UNK04);
        } else {
            D_800EF2D0[j].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

POLY_F4 *func_801A41A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

s32 func_801A4264(func_801A4264_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AFF60;
    prim->anim = &D_801A4D24;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 7 ? 2 : 0;
}

#ifdef NON_MATCHING
s32 func_801A4308(func_801A4308_arg0 *arg0) {
    func_801A2BB8_arg2 req;
    SVECTOR from;
    SVECTOR to;
    func_801A4264_arg0 *spark;
    func_801A4264_arg0 *extra;
    u32 time;
    u32 step;
    s32 i;
    s32 j;

    if (arg0->unkC < 8) {
        D_801AFF64 = arg0->unkC * 5 * 60;
    } else if (arg0->unkC >= 128) {
        D_801AFF64 = (135 - arg0->unkC) * 5 * 60;
    } else {
        D_801AFF64 = 2400;
    }
    time = arg0->unkC - 48;
    if (time < 39) {
        req.unk0.vx = req.unk0.vz = 0;
        req.unk0.vy = -10000;
        req.unk8 = 0;
        req.unkA = 0;
        req.unkC = D_801AFF78->unk1AB8;
        effectPoseWalk(arg0->unk10, func_801A2BB8, (EffectDrawRequest *)&req);
        if (time == 34) {
            D_801AFF60 = func_801A41A8(0x80, 0x80, 0x80, ONE, D_801AFF60);
        }
    }
    time = arg0->unkC - 86;
    if (time < 48) {
        req.unk8 = -0x100;
        req.unk0.vx = req.unk0.vy = 0;
        req.unkA = (-time * 32) & 0x7F;
        req.unk0.vz = D_801AFF5C;
        req.unkC = D_801AFF78->unk1AB8;
        effectPoseWalk(arg0->unk954, func_801A2BB8, (EffectDrawRequest *)&req);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801AFCD4, 0, 0x80);
    } else if (arg0->unkC == 48) {
        func_800C4764(D_801AFDAC, 0, 0x80);
    }
    time = arg0->unkC;
    if (time < 32) {
        if (time < 24) {
            // The match needs the loop to count down.
            for (i = 1; i != -1; i--) {
                spark = func_800B2A84(&D_801AFF18, func_801A4264);
                if (spark != NULL) {
                    func_801A3EA4(&D_801AFF68[i], &spark->unkC);
                    spark->unkC.pad = 0;
                    if (time - 16 < 3) {
                        for (j = 4; j != 0; j--) {
                            extra = func_800B2A84(&D_801AFF18, func_801A4264);
                            if (extra == NULL) {
                                break;
                            }
                            extra->unkC.vx = spark->unkC.vx + (rand() & 0x1FF) - 256;
                            extra->unkC.vy = spark->unkC.vy + (rand() & 0x1FF) - 256;
                            extra->unkC.vz = spark->unkC.vz + (rand() & 0x1FF) - 256;
                            extra->unkC.pad = 0;
                        }
                    }
                }
            }
        }
        if (time == 0) {
            func_800BD594();
            D_800FA500 = 0x120;
            D_800F02A0 = 0;
            D_800EF2D0[0].flags |= BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[1].flags |= BATTLE_SLOT_FLAG_UNK04;
            D_800EF2D0[2].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
        time <<= 7;
        from.vx = D_801AFF14->pos.vx - 704;
        from.vy = D_801AFF14->pos.vy - 1775;
        from.vz = D_801AFF14->pos.vz + 2285;
        to.vx = D_801AFF14->pos.vx + 110;
        to.vy = D_801AFF14->pos.vy - 2898;
        to.vz = D_801AFF14->pos.vz + 2387;
        LoadAverageShort12(&from, &to, ONE - time, time, &D_800E3D78);
        from.vx = D_801AFF14->pos.vx - 1270;
        from.vy = D_801AFF14->pos.vy - 17;
        from.vz = D_801AFF14->pos.vz + 5028;
        to.vx = D_801AFF14->pos.vx + 636;
        to.vy = D_801AFF14->pos.vy + 2386;
        to.vz = D_801AFF14->pos.vz + 6749;
        LoadAverageShort12(&from, &to, ONE - time, time, &D_800E3D70);
    }
    time = arg0->unkC - 16;
    if (time < 32) {
        s32 weight = (time << 12) / 32;

        func_801A3F78(0, (u32)weight >> 7, ONE);
        D_800E3D78.vy -= weight >> 3;
        D_800E3D70.vy -= weight >> 5;
    }
    if (arg0->unkC == 48) {
        func_801A4100(0);
        D_800E3D78.vx = 0;
        D_800E3D78.vy = -10000;
        D_800E3D78.vz = 0;
        D_800E3D70.vx = 312;
        D_800E3D70.vy = -9481;
        D_800E3D70.vz = -403;
    }
    time = arg0->unkC - 86;
    if (time < 48) {
        step = (time << 12) / 48;
        if (time == 0) {
            func_801A4100(1);
            D_800E3D78.vx = 0;
            D_800E3D78.vy = -877;
            D_800E3D78.vz = D_801AFF5C;
            D_800E3D70.vx = -1500;
            D_800E3D70.vy = -1500;
            D_800E3D70.vz = D_801AFF5C + 5400;
            D_801AFF60 = func_801A41A8(0x80, 0x80, 0x80, ONE, D_801AFF60);
        } else if (time == 1) {
            func_800C6D3C(0, 1, 1, 0x80);
        } else if (time == 8) {
            func_800C6D3C(0, 1, 0, 0x80);
        }
        if (time == 10) {
            func_800C6D3C(0, 1, 0, 0x60);
        }
        func_801A3F78(0, rsin(step >> 1) >> 7, 0xFC8);
    }
    if (arg0->unkC == 110) {
        func_800C00D8(D_801AFF10->anims->parts, D_801AFF10->anims->unk010);
    }
    arg0->unkC++;
    if (arg0->unkC >= 135) {
        D_800E3D78 = D_800E3D88;
        D_800E3D70 = D_800E3D80;
        D_800FA500 = D_800F02EA;
        func_801A3C10(360, D_801AFF78->unk21E80, 0);
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/ovl/effect_285/nonmatchings/effect_285_3B08", func_801A4308);
#endif

s32 func_801A49E8(func_801A49E8_arg0 *arg0) {
    func_801A4308_arg0 *task;
    BattleEffectSlot *slot;
    s32 running;
    s32 count;
    s32 i;

    if (arg0->unk10 != 0) {
        arg0->unk10 = 0;
        D_801AFF60 = D_801AFF78->unk1E80[0];
    } else {
        arg0->unk10 = 1;
        D_801AFF60 = D_801AFF78->unk1E80[1];
    }
    D_801AFF64 = 0;
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_801A40C8();
            func_800B2A00(&D_801AFF28, D_801AFF78->unk500, sizeof(func_801A4308_arg0), D_801AFFBC_UNK500_COUNT);
            func_800B2A00(&D_801AFF18, D_801AFF78->unk0, sizeof(func_801A4264_arg0), D_801AFFBC_UNK0_COUNT);
            task = func_800B2A84(&D_801AFF28, func_801A4308);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(func_801A4308_arg0) - sizeof(func_800B2A84_Node)) / sizeof(s32));
            count = D_801AFF10->anims->unk010;
            D_801AFF5C = 0;
            for (i = 0; i < count; i++) {
                slot = &D_800EF2D0[D_801AFF10->anims->parts[i].half[0].unk0];
                D_801AFF5C += slot->pos.vz;
            }
            D_801AFF5C /= count;
            effectPoseInit(&D_801A4DE8, task->unk10, sizeof(task->unk10));
            effectPoseInit(&D_801A9D2C, task->unk954, sizeof(task->unk954));
            func_801A3B08(&D_801AFF78->unk1E38);
        }
    }
    if (arg0->unkF != 0) {
        func_801A2990(&D_800F02C8, &D_801AFF7C);
        running = func_800B2B68(&D_801AFF28);
        func_800B2B68(&D_801AFF18);
    }
    func_800C6DB4(D_801AFF64, 0);
    if (arg0->unkF != 0 && running == 0) {
        func_801A3C48();
        func_800C6DB4(0, 0);
        return func_801A3D7C(0) != 0 ? 2 : 0;
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A4C60(EffectAnimSet *arg0) {
    func_801A49E8_arg0 *task;

    func_800BB084(&D_801AFFBC);
    D_801AFF78 = &D_801AFFBC;
    D_801AFF10 = arg0;
    D_801AFF14 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AFF38, &D_801AFF48, sizeof(D_801AFF48), 1);
    task = func_800B2A84(&D_801AFF38, func_801A49E8);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    return &D_801AFF38;
}
