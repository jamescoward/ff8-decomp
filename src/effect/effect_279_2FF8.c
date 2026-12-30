/**
 * @file effect_279_2FF8.c
 * @brief Mega Spark
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "effect/lib/fill.h"
#include "psxsdk/libc.h"
#include "effect/effect_279_2FF8.h"
#include "psxsdk/inline_c.h"
#include "effect/effect_279_20E0.h"
#include "effect/lib/rot.h"
#include "effect/lib/pose.h"
#include "battle/bc_object10.h"
#include "battle/bc_object14.h"

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ struct func_801A3108_entry *unk10;
    /** 0x14 */ struct func_801A3108_entry *unk14;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ SVECTOR unk28;
    /** 0x30 */ SVECTOR unk30;
} func_801A3610_arg0;

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0x2];
    /** 0x0E */ s16 unkE;
} func_801A3EC4_arg0;

extern BattleSpriteAnim D_801A58F8;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
} func_801A2FF8_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801A54C0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ MATRIX unkC;
    /** 0x2C */ s32 unk2C[68];
} func_801A309C_arg0;

typedef struct func_801A3108_entry {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ DVECTOR unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x2];
    /** 0x18 */ DVECTOR unk18;
    /** 0x1C */ u8 pad1C[0x4];
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
    /** 0x24 */ struct func_801A3108_entry *unk24;
} func_801A3108_entry;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ u8 unkC;
    /** 0x0D */ u8 unkD;
    /** 0x0E */ u8 unkE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR *unk18;
    /** 0x1C */ EffectMesh *unk1C;
    /** 0x20 */ DVECTOR unk20[8];
} func_801A46F0_arg0;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ u8 pad12[0x2];
    /** 0x14 */ BattleEffectSlot *unk14[3];
    /** 0x20 */ SVECTOR unk20;
    /** 0x028 */ s32 unk28[461];
    /** 0x75C */ s32 unk75C[3][82];
} func_801A4EE8_arg0;

typedef struct {
    /** 0x0000 */ func_801A2FF8_arg0 unk0[16];
    /** 0x0140 */ func_801A309C_arg0 unk140[3];
    /** 0x04F4 */ func_801A309C_arg0 unk4F4[16];
    /** 0x18B4 */ func_801A3610_arg0 unk18B4[48];
    /** 0x2334 */ func_801A46F0_arg0 unk2334[64];
    /** 0x3334 */ func_801A4EE8_arg0 unk3334[1];
    /** 0x3E68 */ func_801A3108_entry unk3E68[384];
    /** 0x7A68 */ func_801A3108_entry *unk7A68;
    /** 0x7A6C */ SVECTOR unk7A6C[64];
    /** 0x7C6C */ s16 unk7C6C[8];
    /** 0x7C7C */ u8 unk7C7C[2][0x10000];
} D_801B198C_Struct;

extern func_800B2A84_List D_801AC558;
extern u8 D_801AC1EC[];
extern EffectAnimSet *D_801AC510;
extern BattleEffectSlot *D_801AC514;
extern func_800B2A84_List D_801AC578;
extern func_801A54C0_arg0 D_801AC588;
extern s32 D_801AC5A0;
extern D_801B198C_Struct *D_801AC5A4;
extern D_801B198C_Struct D_801B198C;
extern u8 D_801AC5A8[][128];
extern func_800B2A84_List D_801AC548;
extern func_800B2A84_List D_801AC518;
extern func_800B2A84_List D_801AC528;
extern func_800B2A84_List D_801AC538;
extern func_800B2A84_List D_801AC568;
extern EffectPoseModel D_801A59FC;
extern EffectPoseModel D_801A9424;
extern u8 D_801AC35C[];
extern SVECTOR D_801B172C[3];
extern SVECTOR D_801B1744[8][3];
extern SVECTOR D_801B1804[8][3];
extern SVECTOR D_801B18C4[8][3];
extern SVECTOR D_801B1984;
extern EffectPoseModel D_801AA6A0;
extern EffectPoseModel D_801AB3C8;
extern u16 D_801B0528[];
extern u16 D_801B0728[];

void func_801A40D4(func_801A3EC4_arg0 *arg0);
void func_801A431C(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3);
s32 func_801A46F0(func_801A46F0_arg0 *arg0);
s32 func_801A4EE8(func_801A4EE8_arg0 *arg0);
s32 func_801A54C0(func_801A54C0_arg0 *arg0);
func_801A3108_entry *func_801A3548(SVECTOR *arg0);
void func_801A313C(func_801A3108_entry *arg0, func_801A3108_entry *arg1, DVECTOR *arg2, DVECTOR *arg3);
s32 func_801A3610(func_801A3610_arg0 *arg0);
func_801A3108_entry *func_801A3D24(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
void func_801A334C(func_801A3108_entry *arg0, s32 arg1);
void func_801A3EC4(func_801A3EC4_arg0 *arg0, func_801A3EC4_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3);

s32 func_801A2FF8(func_801A2FF8_arg0 *arg0) {
    BattleSpritePrim *prim;
    void **head;

    func_800C96E4(&arg0->unkC, 2048, -512);
    prim = func_800B3698(sizeof(BattleSpritePrim));
    head = &D_801AC59C;
    prim->anim = &D_801A58F8;
    prim->frame = arg0->unkC.pad;
    prim->flags = 0;
    *head = func_800C9E10(prim, D_800FA5E8->ot, 2, *head);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unkC.pad++;
    return arg0->unkC.pad >= 8 ? 2 : 0;
}

s32 func_801A309C(func_801A309C_arg0 *arg0) {
    func_801A2274_arg2 req;

    CompMatrix(&D_800F02C8, &arg0->unkC, &req.unk0);
    req.unk20 = -0x80;
    req.unk24 = D_801AC5A4->unk7A6C;
    return effectPoseWalk(arg0->unk2C, func_801A2274, (EffectDrawRequest *)&req) == 0 ? 2 : 0;
}

void func_801A3108(void) {
    func_801A3108_entry *entry;
    s32 i;

    // The match needs the count to go down.
    for (i = 384, entry = D_801AC5A4->unk3E68; i != 0; i--, entry++) {
        entry->unk0.pad = -1;
    }
    D_801AC5A4->unk7A68 = NULL;
}

void func_801A313C(func_801A3108_entry *arg0, func_801A3108_entry *arg1, DVECTOR *arg2, DVECTOR *arg3) {
    s32 dx;
    s32 dy;
    s32 absY;
    s32 absX;
    s32 stepX;
    s32 stepY;
    s32 length;
    s32 push;

    if (arg0->unk14 < 0) {
        return;
    }
    if (arg1 != NULL) {
        if (arg1->unk14 < 0) {
            return;
        }
        dy = arg1->unk10.vx - arg0->unk10.vx;
        absY = dy < 0 ? -dy : dy;
        if (absY >= 128) {
            absY = 127;
        }
        dx = arg0->unk10.vy - arg1->unk10.vy;
        absX = dx < 0 ? -dx : dx;
        if (absX >= 128) {
            absX = 127;
        }
        length = D_801AC5A8[absX][absY];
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
                arg0->unk14 = -1;
                return;
            }
            dx = (dx << 12) / length;
            dy = (dy << 12) / length;
            arg3->vx = dx;
            arg3->vy = dy;
        }
        push = 8000 / (arg0->unk14 + 0x200);
        dx = (dx * push) >> 12;
        dy = (dy * push) >> 12;
    } else {
        dx = dy = 0;
    }
    arg0->unk18.vx = arg0->unk10.vx + dx;
    arg0->unk10.vx -= dx;
    arg0->unk18.vy = arg0->unk10.vy + dy;
    arg0->unk10.vy -= dy;
}

void func_801A334C(func_801A3108_entry *arg0, s32 arg1) {
    DVECTOR step;
    func_801A3108_entry *entry = arg0;
    func_801A3108_entry *next;
    POLY_GT4 *poly;
    u32 *ot;
    s32 shade;
    s32 count;

    func_801A313C(entry, entry->unk24, NULL, &step);
    // The match needs both loops to count down.
    count = arg1 - 2;
    entry = entry->unk24;
    while (--count != -1) {
        func_801A313C(entry, entry->unk24, &step, &step);
        entry = entry->unk24;
    }
    func_801A313C(entry, NULL, &step, NULL);
    count = arg1 - 1;
    entry = arg0;
    while (--count != -1) {
        next = entry->unk24;
        if (entry->unk14 > 0 && next->unk14 > 0) {
            poly = D_801AC59C;
            D_801AC59C = poly + 1;
            *(s32 *)&poly->x0 = *(s32 *)&entry->unk10;
            *(s32 *)&poly->x1 = *(s32 *)&entry->unk18;
            *(s32 *)&poly->u0 = 0x3D948048;
            *(s32 *)&poly->u1 = 0xB68078;
            *(s16 *)&poly->u2 = -0x7FB8;
            *(s16 *)&poly->u3 = -0x7F88;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk10;
            *(s32 *)&poly->x3 = *(s32 *)&next->unk18;
            shade = entry->unk20 >> 4;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (shade << 16) | (shade << 8) | shade;
            shade = next->unk20 >> 4;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (shade << 16) | (shade << 8) | shade;
            ot = &D_800FA5E8->ot[(entry->unk14 + next->unk14) >> 3];
            addPrim(ot, poly);
        }
        entry = next;
    }
}

func_801A3108_entry *func_801A3548(SVECTOR *arg0) {
    func_801A3108_entry *entry;
    s32 i;

    if (D_801AC5A4->unk7A68 != NULL) {
        entry = D_801AC5A4->unk7A68;
        D_801AC5A4->unk7A68 = NULL;
        goto found; // the match needs both searches to share the code below
    }
    entry = D_801AC5A4->unk3E68;
    // The match needs the count to go down.
    for (i = 384; i != 0; i--, entry++) {
        if (entry->unk0.pad == -1) {
            goto found;
        }
    }
    return NULL;

found:
    entry->unk0 = *arg0;
    entry->unk8.pad = 2;
    entry->unk20 = 0x200;
    entry->unk22 = 0x300;
    entry->unk24 = NULL;
    return entry;
}

s32 func_801A35E4(void) {

    return D_801AC5A0 = (D_801AC5A0 * 128 - D_801AC5A0 - D_801AC5A0 - D_801AC5A0 + 14) & 0x7FFF;
}

s32 func_801A3610(func_801A3610_arg0 *arg0) {
    SVECTOR pos;
    SVECTOR unused; // the original stack frame has room for it
    VECTOR scale;
    SVECTOR target;
    SVECTOR speed;
    func_801A3108_entry *entry;
    func_801A3108_entry *branch;
    func_801A309C_arg0 *task;
    func_801A2FF8_arg0 *sprite;
    s16 size;
    s32 i;

    // The match needs the count to go down.
    for (i = 8; i != 0; i--) {
        if (arg0->unk18.pad < 0x1000) {
            arg0->unk18.pad += arg0->unk20.pad;
            arg0->unk18.vx += arg0->unk28.vx;
            arg0->unk18.vy += arg0->unk28.vy;
            arg0->unk18.vz += arg0->unk28.vz;
            arg0->unk28.vx += (func_801A35E4() & 0x7F) - 0x40;
            arg0->unk28.vy += (func_801A35E4() & 0x7F) - 0x40;
            arg0->unk28.vz += (func_801A35E4() & 0x7F) - 0x40;
            if (func_801A35E4() < 0x1000) {
                arg0->unk18.vx += (func_801A35E4() & 0x1FF) - 0x100;
                arg0->unk18.vy += (func_801A35E4() & 0x1FF) - 0x100;
                arg0->unk18.vz += (func_801A35E4() & 0x1FF) - 0x100;
            }
            if (arg0->unk18.pad >= 0x1000) {
                if (arg0->unk28.pad < 0) {
                    if (arg0->unk20.vy >= 0) {
                        task = func_800B2A84(&D_801AC538, func_801A309C);
                        if (task != NULL) {
                            effectPoseInit(&D_801AB3C8, task->unk2C, 0x88);
                            size = (rand() & 0xFFF) + 0x800;
                        place:
                            scale.vx = arg0->unk20.vx - D_801AC514->pos.vx;
                            scale.vz = arg0->unk20.vz - D_801AC514->pos.vz;
                            scale.vy = 0;
                            func_800B51F8(&scale, &task->unkC);
                            task->unkC.t[0] = arg0->unk20.vx;
                            task->unkC.t[1] = arg0->unk20.vy;
                            task->unkC.t[2] = arg0->unk20.vz;
                            if (size != 0x1000) {
                                scale.vx = scale.vy = scale.vz = size;
                                ScaleMatrix(&task->unkC, &scale);
                            }
                        }
                    } else {
                        sprite = func_800B2A84(&D_801AC518, func_801A2FF8);
                        if (sprite != NULL) {
                            sprite->unkC = arg0->unk20;
                            sprite->unkC.pad = 0;
                        }
                    }
                } else if (arg0->unkE != 0) {
                    task = func_800B2A84(&D_801AC528, func_801A309C);
                    if (task != NULL) {
                        effectPoseInit(&D_801AA6A0, task->unk2C, sizeof(task->unk2C));
                        size = 0x1000;
                        goto place; // the match needs both models to be placed by the same code
                    }
                }
                arg0->unk18.pad = 0x1000;
                pos = arg0->unk20;
            } else {
                gte_lddp(0x1000 - arg0->unk18.pad);
                gte_ldsv(&arg0->unk18);
                gte_gpf1();
                gte_lddp(arg0->unk18.pad);
                gte_ldsv(&arg0->unk20);
                gte_gpl1();
                gte_stsv(&pos);
            }
            entry = func_801A3548(&pos);
            if (entry == NULL) {
                arg0->unk18.pad = 0x1000;
            } else {
                arg0->unk14->unk24 = entry;
                arg0->unk14 = entry;
                gte_lddp(D_801B0728[(arg0->unk18.pad >> 1) & 0xFFF]);
                gte_ldsv(&arg0->unk30);
                gte_gpf1();
                arg0->unkC++;
                gte_stsv(&entry->unk8);
                if (arg0->unk18.pad < 0xC00 && func_801A35E4() < arg0->unk28.pad << 13) {
                    target.vx = arg0->unk20.vx + (func_801A35E4() & 0xFFF) - 0x800;
                    target.vy = arg0->unk20.vy + (func_801A35E4() & 0x7FF) - 0x400;
                    target.vz = arg0->unk20.vz + (func_801A35E4() & 0x1FF) + 0x100;
                    speed.vx = arg0->unk28.vx + (func_801A35E4() & 0x1FF) - 0x100;
                    speed.vy = arg0->unk28.vy + (func_801A35E4() & 0x1FF) - 0x100;
                    speed.vz = arg0->unk28.vz + (func_801A35E4() & 0x1FF) - 0x100;
                    branch = func_801A3D24(&speed, &pos, &target, &arg0->unk30, -1, arg0->unk18.pad, 0x200, 0, -1);
                    if (branch != NULL) {
                        branch->unk8 = entry->unk8;
                    }
                    arg0->unk28.pad--;
                }
            }
        }
    }
    entry = arg0->unk10;
    do {
        if (entry->unk20 > 0) {
            entry->unk20 += entry->unk22;
            if (entry->unk20 <= 0) {
                entry->unk20 = 0;
            } else if (entry->unk8.pad == 0 || entry->unk22 > 0) {
                if (entry->unk22 >= -0x17F) {
                    entry->unk22 -= 0x140;
                }
            } else {
                entry->unk8.pad--;
            }
        }
        entry = entry->unk24;
    } while (entry != NULL);
    entry = arg0->unk10;
    do {
        gte_ldv0(&entry->unk0);
        gte_rtps();
        gte_stsxy(&entry->unk10);
        gte_stszotz(&entry->unk14);
        entry = entry->unk24;
    } while (entry != NULL);
    if (arg0->unkC >= 2) {
        func_801A334C(arg0->unk10, arg0->unkC);
    }
    entry = arg0->unk10;
    do {
        entry->unk0.vx += entry->unk8.vx;
        entry->unk0.vy += entry->unk8.vy;
        entry->unk0.vz += entry->unk8.vz;
        entry = entry->unk24;
    } while (entry != NULL);
    // The match needs the jump back here.
next:
    entry = arg0->unk10;
    if (entry->unk20 == 0 && PSX_NULLABLE(entry->unk24)->unk20 == 0) {
        D_801AC5A4->unk7A68 = entry;
        entry->unk0.pad = -1;
        arg0->unk10 = entry->unk24;
        arg0->unkC--;
        if (arg0->unkC >= 2) {
            goto next;
        }
        return 2;
    }
    return 0;
}

func_801A3108_entry *func_801A3D24(SVECTOR *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    func_801A3108_entry *entry = func_801A3548(arg1);
    func_801A3610_arg0 *task;

    if (entry != NULL) {
        task = func_800B2A84(&D_801AC548, func_801A3610);
        if (task != NULL) {
            task->unk18 = *arg1;
            task->unk20 = *arg2;
            task->unk28 = *arg0;
            task->unk18.pad = arg5;
            task->unk20.pad = arg6;
            task->unk28.pad = arg8;
            task->unk14 = entry;
            task->unk10 = entry;
            task->unkC = 1;
            task->unkE = arg7;
            if (arg3 == NULL) {
                entry->unk8.vx = entry->unk8.vy = entry->unk8.vz = 0;
                task->unk30.vx = (func_801A35E4() & 0xFF) - 0x80;
                task->unk30.vy = (func_801A35E4() & 0xFF) - 0x80;
                task->unk30.vz = (func_801A35E4() & 0xFF) - 0x80;
            } else {
                task->unk30 = *arg3;
            }
            task->unk30.pad = arg4;
            return entry;
        }
        entry->unk0.pad = -1;
    }
    return NULL;
}

void func_801A3EC4(func_801A3EC4_arg0 *arg0, func_801A3EC4_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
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
        length = D_801AC5A8[absX][absY];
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
        push = 0x2080 / (arg0->unk0.vz + 0x400);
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
void func_801A40D4(func_801A3EC4_arg0 *arg0) {
    DVECTOR step;
    func_801A3EC4_arg0 *point = arg0;
    func_801A3EC4_arg0 *next;
    POLY_GT4 *poly;
    u32 *ot;
    s32 depth;
    s32 shade;
    s32 i;

    gte_SetRotMatrix(&D_800F02C8);
    gte_SetTransMatrix(&D_800F02C8);
    for (i = 0; i < 8; i++, point++) {
        gte_ldv0(&point->unk0);
        gte_rtps();
        gte_stsxy(&point->unk0);
        gte_stszotz(&depth);
        point->unk0.vz = depth;
    }
    point = &arg0[1];
    func_801A3EC4(arg0, point, NULL, &step);
    for (i = 0; i < 6; i++, point++) {
        func_801A3EC4(point, point + 1, &step, &step);
    }
    func_801A3EC4(point, NULL, &step, NULL);
    point = arg0;
    for (i = 0; i < 7; i++, point = next) {
        next = point + 1;
        if (point->unk0.vz > 0 && next->unk0.vz > 0) {
            poly = (POLY_GT4 *)D_800FA5F0;
            D_800FA5F0 = (s32)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&point->unk0;
            *(s32 *)&poly->x1 = *(s32 *)&point->unk8;
            *(s32 *)&poly->u0 = 0x3D948048;
            *(s32 *)&poly->u1 = 0xB68078;
            *(s16 *)&poly->u2 = -0x7FB8;
            *(s16 *)&poly->u3 = -0x7F88;
            *(s32 *)&poly->x2 = *(s32 *)&next->unk0;
            *(s32 *)&poly->x3 = *(s32 *)&next->unk8;
            shade = point->unkE;
            *(s32 *)&poly->r0 = *(s32 *)&poly->r1 = (shade << 16) | (shade << 8) | shade;
            shade = next->unkE;
            setPolyGT4(poly);
            setSemiTrans(poly, 1);
            *(s32 *)&poly->r2 = *(s32 *)&poly->r3 = (shade << 16) | (shade << 8) | shade;
            ot = &D_800FA5E8->ot[(point->unk0.vz + next->unk0.vz) >> 3];
            addPrim(ot, poly);
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A40D4);
#endif

#ifdef NON_MATCHING
void func_801A431C(EffectJoint *arg0, SVECTOR *arg1, SVECTOR *arg2, SVECTOR *arg3) {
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
    length = (D_801B0528[shift] << half) >> 12;
    arg3->vx = (normal.vx << 12) / length;
    arg3->vy = (normal.vy << 12) / length;
    arg3->vz = (normal.vz << 12) / length;
}
#else
INCLUDE_ASM("asm/ovl/effect_279/nonmatchings/effect_279_2FF8", func_801A431C);
#endif

s32 func_801A46C4(void) {

    return D_801AC5A0 = (D_801AC5A0 * 128 - D_801AC5A0 - D_801AC5A0 - D_801AC5A0 + 14) & 0x7FFF;
}

s32 func_801A46F0(func_801A46F0_arg0 *arg0) {
    SVECTOR from;
    SVECTOR mid;
    SVECTOR to;
    VECTOR diff;
    s32 zeros;
    EffectJoint *joints = arg0->unk1C->skeleton->joints;
    func_801A3EC4_arg0 *points;
    func_801A3EC4_arg0 *point;
    MATRIX *mtx;
    s32 length;
    s32 dist;
    s32 half;
    s32 value;
    DVECTOR *level;
    s32 weight;
    s32 bend;
    s32 done;
    s32 i;

    if (arg0->unkD == 0) {
        func_801A431C(joints, arg0->unk18, &from, &mid);
        mtx = &joints[arg0->unk10.pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg0->unk10);
        gte_rt();
        gte_stsv(&to);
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
        dist = D_801B0528[value] << half;
        length = dist >> 12;
        dist >>= arg0->unkE;
        gte_lddp(dist);
        gte_ldsv(&mid);
        gte_gpf1();
        gte_stsv(&mid);
        mid.vx += from.vx;
        mid.vy += from.vy;
        mid.vz += from.vz;
    } else {
        mtx = &joints[arg0->unk18->pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(arg0->unk18);
        gte_rt();
        gte_stsv(&from);
        mid = from;
        mtx = &joints[arg0->unk10.pad].mtx;
        gte_SetRotMatrix(mtx);
        gte_SetTransMatrix(mtx);
        gte_ldv0(&arg0->unk10);
        gte_rt();
        gte_stsv(&to);
        length = 0x800;
    }
    points = func_800B3698(8 * sizeof(func_801A3EC4_arg0));
    points[0].unk0 = from;
    points[0].unkE = arg0->unk20[0].vx;
    points[7].unk0 = to;
    points[7].unkE = arg0->unk20[7].vx;
    point = &points[1];
    level = &arg0->unk20[1];
    for (i = 1; i < 7; level++, i++, point++) {
        SVECTOR blend;

        weight = (i << 12) / 7;
        gte_lddp(0x1000 - weight);
        gte_ldsv(&from);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&mid);
        gte_gpl1();
        gte_stsv(&blend);
        gte_lddp(0x1000 - weight);
        gte_ldsv(&blend);
        gte_gpf1();
        gte_lddp(weight);
        gte_ldsv(&to);
        gte_gpl1();
        gte_stsv(&point->unk0);
        point->unkE = level->vx;
    }
    point = &points[1];
    for (i = 1; i < 7; i++, point++) {
        bend = (D_801AC5A4->unk7C6C[i] * length) >> 12;
        point->unk0.vx += ((func_801A46C4() - 0x4000) * bend) >> 18;
        point->unk0.vy += ((func_801A46C4() - 0x4000) * bend) >> 18;
        point->unk0.vz += ((func_801A46C4() - 0x4000) * bend) >> 18;
    }
    func_801A40D4(points);
    func_800B36B8(8 * sizeof(func_801A3EC4_arg0));
    if (arg0->unkC >= 10) {
        level = arg0->unk20;
        for (i = 0, done = 0; i < 8; i++, level++) {
            level->vx -= (0x1400 - D_801AC5A4->unk7C6C[i]) >> arg0->unkF;
            if (level->vx < 0) {
                level->vx = 0;
            } else {
                done++;
            }
        }
        if (done < 2) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

s32 func_801A4D84(EffectMesh *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801A46F0_arg0 *task;
    DVECTOR *point;
    s32 i;

    task = func_800B2A84(&D_801AC558, func_801A46F0);
    if (task != NULL) {
        task->unkC = 0;
        task->unkE = arg4;
        task->unkF = arg5;
        task->unkD = arg3;
        task->unk10 = *arg2;
        task->unk18 = arg1;
        task->unk1C = arg0;
        for (point = task->unk20, i = 0; i < 8; i++, point++) {
            point->vx = 0x80;
            point->vy = 0;
        }
    }
    return 1;
}

void func_801A4E58(SVECTOR *arg0, VECTOR *arg1) {
    s32 index = arg0->pad;
    EffectJoint *joints = D_801AC514->unk060.mesh->skeleton->joints;
    MATRIX *mtx = &joints[index].mtx;

    gte_SetRotMatrix(mtx);
    gte_SetTransMatrix(mtx);
    gte_ldv0(arg0);
    gte_rt();
    gte_stlvnl(arg1);
}

s32 func_801A4EE8(func_801A4EE8_arg0 *arg0) {
    func_801A2274_arg2 req;
    SVECTOR from;
    SVECTOR to;
    SVECTOR offset;
    VECTOR pos;
    BattleEffectSlot *slot;
    u32 time;
    s32 last;
    s32 i;

    D_801AC514->unkC = 0x80;
    D_801AC514->flags |= BATTLE_SLOT_FLAG_UNK1000;
    time = arg0->unkC;
    if (time < 32) {
        D_801AC514->pos.vz = arg0->unk20.vz - (5000 - (arg0->unk10 - arg0->unk20.vz)) * time / 32;
        D_801AC514->unkC = time * 4;
        if (time - 15 < 16) {
            if (time == 15) {
                // The match needs the count to go down.
                for (i = 2; i != -1; i--) {
                    effectPoseInit(&D_801A9424, arg0->unk75C[i], sizeof(arg0->unk75C[i]));
                }
            }
            req.unk20 = -128;
            req.unk24 = D_801AC5A4->unk7A6C;
            // The match needs the count to go down.
            for (i = 2; i != -1; i--) {
                func_801A4E58(&D_801B172C[i], (VECTOR *)req.unk0.t);
                effectMatrixSetRotX(D_801AC514->unkC, &req.unk0);
                CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
                effectPoseWalk(arg0->unk75C[i], func_801A2274, (EffectDrawRequest *)&req);
            }
        }
        if ((time & 3) == 0) {
            time >>= 2;
            func_801A4D84(D_801AC514->unk060.mesh, D_801B1744[time & 7], &D_801B172C[0], 0, 12, 7);
            func_801A4D84(D_801AC514->unk060.mesh, D_801B1804[time & 7], &D_801B172C[1], 0, 12, 7);
            func_801A4D84(D_801AC514->unk060.mesh, D_801B18C4[time & 7], &D_801B172C[2], 0, 12, 7);
        }
    }
    time = arg0->unkC - 20;
    if (time < 40) {
        if (time >= 4) {
            if (time == 4) {
                effectPoseInit(&D_801A59FC, arg0->unk28, sizeof(arg0->unk28));
            }
            func_801A4E58(&D_801B1984, (VECTOR *)req.unk0.t);
            effectMatrixSetRotY(0, &req.unk0);
            CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
            req.unk20 = -128;
            req.unk24 = D_801AC5A4->unk7A6C;
            effectPoseWalk(arg0->unk28, func_801A2274, (EffectDrawRequest *)&req);
        }
        if ((time & 7) == 0) {
            func_801A4D84(D_801AC514->unk060.mesh, &D_801B172C[0], &D_801B1984, 1, 14, 7);
            func_801A4D84(D_801AC514->unk060.mesh, &D_801B172C[1], &D_801B1984, 1, 14, 7);
            func_801A4D84(D_801AC514->unk060.mesh, &D_801B172C[2], &D_801B1984, 1, 14, 7);
        }
    }
    time = arg0->unkC - 40;
    if (time < 15) {
        slot = arg0->unk14[time % arg0->unkE];
        if (time == 0) {
            func_800C6D3C(0, 1, 2, 0x80);
        }
        func_801A4E58(&D_801B1984, &pos);
        from.vx = pos.vx;
        from.vy = pos.vy;
        from.vz = pos.vz;
        last = 0;
        if (time >= 4) {
            last = time <= arg0->unkE + 4;
        }
        if (!last) {
            func_800B3960(slot, (rand() * slot->unk060.mesh->skeleton->count) >> 15, 0, &to);
        } else {
            func_800C6DEC(slot, &to);
        }
        offset.vx = (rand() & 0xFF) - 128;
        offset.vy = -(rand() & 0x7F) - 64;
        offset.vz = (rand() & 0x3F) + 64;
        func_801A3D24(&offset, &from, &to, NULL, 0, 0, 0x200, last, 2);
    }
    if (arg0->unkC == 0) {
        func_800C4764(D_801AC35C, 0, 0x80);
    }
    if (arg0->unkC == 48) {
        func_800C6D3C(0, 1, 0, 0x80);
    } else if (arg0->unkC == 50) {
        func_800C6D3C(0, 1, 0, 0x40);
    } else if (arg0->unkC == 58) {
        func_800C00D8(D_801AC510->anims->parts, D_801AC510->anims->unk010);
    }
    time = 85 - arg0->unkC;
    if (time < 16) {
        D_801AC514->pos.vz = arg0->unk20.vz - (5000 - (arg0->unk10 - arg0->unk20.vz)) * time / 16;
        D_801AC514->unkC = time * 8;
    }
    arg0->unkC++;
    if (arg0->unkC >= 85) {
        D_801AC514->unkC = 0;
        D_801AC514->flags &= ~BATTLE_SLOT_FLAG_UNK1000;
        D_801AC514->pos.vz = arg0->unk20.vz;
        return 2;
    }
    return 0;
}

s32 func_801A54C0(func_801A54C0_arg0 *arg0) {
    func_801A4EE8_arg0 *task;
    s32 count;
    s32 tasks;
    s32 i;
    s32 j;

    if (arg0->unk10) {
        arg0->unk10 = 0;
        D_801AC59C = D_801AC5A4->unk7C7C[0];
    } else {
        arg0->unk10 = 1;
        D_801AC59C = D_801AC5A4->unk7C7C[1];
    }
    if (arg0->unkC == 1) {
        if (arg0->unkF == 0) {
            arg0->unkF = 1;
            func_800B2A00(&D_801AC568, D_801AC5A4->unk3334, sizeof(D_801AC5A4->unk3334[0]), 1);
            func_800B2A00(&D_801AC558, D_801AC5A4->unk2334, sizeof(D_801AC5A4->unk2334[0]), 64);
            func_800B2A00(&D_801AC548, D_801AC5A4->unk18B4, sizeof(D_801AC5A4->unk18B4[0]), 48);
            func_800B2A00(&D_801AC528, D_801AC5A4->unk140, sizeof(D_801AC5A4->unk140[0]), 3);
            func_800B2A00(&D_801AC538, D_801AC5A4->unk4F4, sizeof(D_801AC5A4->unk4F4[0]), 16);
            func_800B2A00(&D_801AC518, D_801AC5A4->unk0, sizeof(D_801AC5A4->unk0[0]), 16);
            task = func_800B2A84(&D_801AC568, func_801A4EE8);
            effectFillWords((s32 *)&task->unkC, 0, (sizeof(*task) - sizeof(task->node)) / sizeof(s32));
            for (i = 0; i < 8; i++) {
                D_801AC5A4->unk7C6C[i] = rsin(i * 2048 / 7);
            }
            func_801A3108();
            task->unkE = D_801AC510->anims->unk010;
            task->unk10 = 0;
            for (j = 0; j < task->unkE; j++) {
                task->unk14[j] = &D_800EF2D0[D_801AC510->anims->parts[j].half[0].unk0];
                task->unk10 += task->unk14[j]->pos.vz;
            }
            task->unk10 /= task->unkE;
            task->unk20 = D_801AC514->pos;
        }
    }
    if (arg0->unkF) {
        func_800B2B68(&D_801AC548);
        func_800BD1B4(&D_801AC514->unk060, &D_801AC514->mtx);
        tasks = func_800B2B68(&D_801AC568);
        count = func_800B2B68(&D_801AC558);
        func_800BC420(&D_801AC514->unk060);
        func_800B2B68(&D_801AC528);
        func_800B2B68(&D_801AC538);
        func_800B2B68(&D_801AC518);
        // The match needs unkF tested again.
        if (arg0->unkF && tasks == 0 && count == 0) {
            return 2;
        }
    }
    arg0->unkC++;
    return 0;
}

func_800B2A84_List *func_801A5824(EffectAnimSet *arg0) {
    func_801A54C0_arg0 *task;

    func_800BB084(&D_801B198C);
    D_801AC5A4 = &D_801B198C;
    D_801AC5A0 = rand();
    D_801AC510 = arg0;
    D_801AC514 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801AC578, &D_801AC588, sizeof(D_801AC588), 1);
    task = func_800B2A84(&D_801AC578, func_801A54C0);
    effectFillWords((s32 *)&task->unkC, 0, 2); // clears unkC to unk10 as two words
    func_800C3BE0(D_801AC1EC);
    return &D_801AC578;
}
