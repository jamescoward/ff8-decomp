/**
 * @file effect_065_2990.c
 * @brief Great Attractor
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/effect_065_2990.h"
#include "effect/lib/func_801A0370.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

extern u8 D_801B1C7C[128][128];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ DVECTOR unk8;
    /** 0x0C */ u8 padC[0x4];
    /** 0x10 */ CVECTOR unk10;
} func_801A61E0_arg0;

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801B5C7C_Entry;

extern D_801B5C7C_Entry D_801B5C7C[];

extern s32 D_801B9C7C[];

#define FUNC_801A5404_GTE_FLAGS 0x60000

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ s32 unk14[232];
} func_801A3038_arg0;

typedef struct {
    /** 0x000 */ func_801A3038_arg0 unk0;
    /** 0x3B4 */ SVECTOR unk3B4[101];
    /** 0x6DC */ u8 unk6DC[2][0x10000];
} D_801B9C98_Struct;

extern D_801B9C98_Struct D_801B9C98;

extern D_801B9C98_Struct *D_801B1C74;

typedef struct {
    /** 0x00 */ func_800B2A84_Node node;
    /** 0x0C */ s16 unkC;
    /** 0x0E */ u8 padE;
    /** 0x0F */ u8 unkF;
    /** 0x10 */ s32 unk10;
} func_801AA928_arg0;

extern func_801AA928_arg0 D_801B1A94;

extern func_800B2A84_List D_801B1A84;

extern EffectAnimSet *D_801B1A5C;

s32 func_801AA928(func_801AA928_arg0 *arg0);

extern BattleEffectSlot *D_801B1A60;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801A34BC_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801A34BC_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A34BC_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801A34BC_colour *colour;
    func_801A34BC_depth *depth;
    func_801A34BC_anim *anim;
} func_801A34BC_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A34BC_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801A34BC_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801A34BC_depthKey *depth;
    func_801A34BC_animKey *anim;
} func_801A34BC_table;

static s32 *func_801A32B0(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801A3248_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A3248_arg1;

static void func_801A3248(s32 arg0, func_801A3248_arg1 *arg1, s32 *arg2);

#define FUNC_801A31E0_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A31E0_arg1;

static void func_801A31E0(s32 arg0, func_801A31E0_arg1 *arg1, s16 *arg2);

void func_801A3AFC(void);

static void func_801A3ADC(void);

extern s32 D_801B1B10;

void func_801A3B5C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B1C78_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B1C78_Entry unk8[0];
} D_801B1C78_Struct;

extern D_801B1C78_Struct *D_801B1C78;

void func_801A3C64(void);

void func_801A2990(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX rx;
    MATRIX rz;
    MATRIX ry;
    MATRIX xz;

    effectMatrixSetRotX(arg0->vx, &rx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&rx, &rz, &xz);
    effectMatrixSetRotY(arg0->vy, &ry);
    MulMatrix0(&xz, &ry, arg1);
}

void func_801A2A20(SVECTOR *arg0, MATRIX *arg1) {
    MATRIX ry;
    MATRIX rx;
    MATRIX rz;
    MATRIX yx;

    effectMatrixSetRotY(arg0->vy, &ry);
    effectMatrixSetRotX(arg0->vx, &rx);
    MulMatrix0(&ry, &rx, &yx);
    effectMatrixSetRotZ(arg0->vz, &rz);
    MulMatrix0(&yx, &rz, arg1);
}

void func_801A2AB0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A2BB4);

static void func_801A3060(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
    EffectPoseParts *parts;
    EffectPosePart *part;
    s32 *offset;
    s32 *slot;
    s32 count;
    s32 flags;
    s32 i;

    effectFillWords(arg1, 0, arg2 >> 2);
    arg1[0] = (s32)arg0;
    slot = arg1 + 2;
    parts = (EffectPoseParts *)((u8 *)arg0 + arg0->partsOffset);
    count = parts->count;
    offset = parts->offsets;
    for (i = 0; i < count; i++) {
        part = (EffectPosePart *)((u8 *)parts + *offset++);
        flags = part->flags;
        if (flags & EFFECT_POSE_ACC0) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL0) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY0) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC1) {
            slot += 9;
        } else if (flags & EFFECT_POSE_VEL1) {
            slot += 6;
        } else if (flags & EFFECT_POSE_KEY1) {
            slot += 3;
        }
        if (flags & (EFFECT_POSE_SCALE_KEY | EFFECT_POSE_SCALE_VEL |
                     EFFECT_POSE_SCALE_ACC)) {
            slot[2] = ONE << 16;
            slot[1] = ONE << 16;
            slot[0] = ONE << 16;
        }
        if (flags & EFFECT_POSE_SCALE_ACC) {
            slot += 9;
        } else if (flags & EFFECT_POSE_SCALE_VEL) {
            slot += 6;
        } else if (flags & EFFECT_POSE_SCALE_KEY) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ACC3) {
            slot += 6;
        } else if (flags & EFFECT_POSE_VEL3) {
            slot += 4;
        } else if (flags & EFFECT_POSE_KEY3) {
            slot += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            slot += 3;
        }
        if (flags & EFFECT_POSE_ANIM) {
            slot += 4;
        }
    }
}

static void func_801A31E0(s32 arg0, func_801A31E0_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A31E0_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    vec = &arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = vec->vx;
        *arg2++ = vec->vy;
        *arg2 = vec->vz;
    }
}

static void func_801A3248(s32 arg0, func_801A3248_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A3248_END) {
            return;
        }
        arg1++;
        recordId = arg1->unk0;
    }
    words = arg1->unk4;
    arg1++;
    if (recordId == arg0) {

        *arg2++ = *words++;
        *arg2++ = *words++;
        *arg2 = *words;
    }
}

static s32 *func_801A32B0(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801AAF4C != 0) {
        if (arg0 & (EFFECT_POSE_KEY0 | EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
            pos = arg3;
            goto emit;
        }
    } else {
        if (arg0 & EFFECT_POSE_ACC0) {
            vel = arg3 + 3;
            acc = arg3 + 6;
            vel[0] += acc[0];
            vel[1] += acc[1];
            vel[2] += acc[2];
            goto move;
        }
        if (arg0 & EFFECT_POSE_VEL0) {
            vel = arg3 + 3;
move:
            arg3[0] += vel[0];
            arg3[1] += vel[1];
            arg3[2] += vel[2];
            pos = arg3;
            goto emit;
        }
        if (arg0 & EFFECT_POSE_KEY0) {
            pos = arg3;
emit:
            arg5[0] = pos[0] >> 16;
            arg5[1] = pos[1] >> 16;
            arg5[2] = pos[2] >> 16;
        }
    }
    if (arg0 & EFFECT_POSE_KEY0) {
        func_801A3248(arg4, (func_801A3248_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A3248(arg4, (func_801A3248_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A3248(arg4, (func_801A3248_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801A34BC(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801A34BC_table depthTab;
    func_801A34BC_table animTab;
    u8 *entry;
    func_801A34BC_slot slot;
    s16 *vel;
    s16 *acc;
    u16 *rgb;
    u16 frame;
    s32 count;
    s32 frames;
    u32 flags;
    s32 depthKey;
    s32 animKey;
    s32 level;
    s32 value;
    s32 limit;
    s32 i;

    parts = (EffectPoseParts *)((u8 *)arg0[0] + ((EffectPoseModel *)arg0[0])->partsOffset);
    frames = parts->unk004;
    if (arg0[1] >= frames) {
        return 0;
    }
    offset = parts->offsets;
    slot.word = arg0 + 2;
    count = parts->count;
    for (i = 0; i < count; i++) {
        effectFillWords((s32 *)&part, 0, sizeof(part) / sizeof(s32));
        entry = (u8 *)parts + *offset++;
        part.index = i;
        part.scale[2] = ONE;
        part.scale[1] = ONE;
        part.scale[0] = ONE;
        cursor = (s32 *)entry;
        part.unk004 = *cursor++;
        part.mesh = (u8)part.unk004;
        flags = *cursor++;
        slot.word = func_801A32B0(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801A32B0(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801A32B0(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801AAF4C != 0) {
            if (flags & (EFFECT_POSE_KEY3 | EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
                rgb = slot.colour->unk0;
                goto emit;
            }
        } else {
            if (flags & EFFECT_POSE_ACC3) {
                vel = slot.colour->unk8;
                acc = slot.colour->unk10;
                vel[0] += acc[0];
                vel[1] += acc[1];
                vel[2] += acc[2];
                goto ramp;
            }
            if (flags & EFFECT_POSE_VEL3) {
                vel = slot.colour->unk8;
ramp:
                rgb = slot.colour->unk0;
                level = rgb[0] + vel[0];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[0] = level;
                level = rgb[1] + vel[1];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[1] = level;
                level = rgb[2] + vel[2];
                if (level < 0) {
                    level = 0;
                } else if (level > 0xFFFF) {
                    level = 0xFFFF;
                }
                rgb[2] = level;
                goto emit;
            }
            if (flags & EFFECT_POSE_KEY3) {
                rgb = slot.colour->unk0;
emit:
                part.colour.r = rgb[0] >> 8;
                part.colour.g = rgb[1] >> 8;
                part.colour.b = rgb[2] >> 8;
                part.colour.cd = 0;
            }
        }
        if (flags & EFFECT_POSE_KEY3) {
            func_801A31E0(arg0[1], (func_801A31E0_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A31E0(arg0[1], (func_801A31E0_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A31E0(arg0[1], (func_801A31E0_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801AAF4C == 0) {
                slot.depth->unk4 += slot.depth->unk8;
                slot.depth->unk0 += slot.depth->unk4;
                if (slot.depth->unk0 < 0) {
                    slot.depth->unk0 = 0;
                } else {

                    limit = ONE << 16;
                    if (slot.depth->unk0 > limit) {
                        slot.depth->unk0 = limit;
                    }
                }
            }
            depthTab.word = (s32 *)(entry + *cursor++);

            depthKey = *depthTab.word;
            while (depthKey < arg0[1]) {
                if (depthKey == FUNC_801A31E0_END) {

                    goto noDepthKey;
                }
                depthTab.depth++;
                depthKey = depthTab.depth->unk0;
            }
            if (depthKey == arg0[1]) {
                depthTab.word = depthTab.depth->unk4;
                value = *depthTab.word++;
                *slot.word++ = value;
                part.depth = value >> 16;
                *slot.word++ = depthTab.word[0];
                *slot.word++ = depthTab.word[1];
            } else {
noDepthKey:
                part.depth = slot.depth->unk0 >> 16;
                slot.depth++;
            }
        }
        if (flags & EFFECT_POSE_ANIM) {
            if (D_801AAF4C == 0) {
                slot.anim->unk8 += slot.anim->unkC;
                slot.anim->unk4 += slot.anim->unk8;
                if (slot.anim->unk4 < 0) {
                    slot.anim->unk4 = 0;
                } else {
                    limit = ONE << 16;
                    if (slot.anim->unk4 > limit) {
                        slot.anim->unk4 = limit;
                    }
                }
            }
            animTab.word = (s32 *)(entry + *cursor++);
            animKey = *animTab.word;
            while (animKey < arg0[1]) {
                if (animKey == FUNC_801A31E0_END) {
                    goto noAnimKey;
                }
                animTab.anim++;
                animKey = animTab.anim->unk0;
            }
            if (animKey == arg0[1]) {
                animTab.half = animTab.anim->unk4;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameA = frame;
                frame = *animTab.half++;
                *slot.half++ = frame;
                part.frameB = frame;
                value = *animTab.word++;
                *slot.word++ = value;
                part.weight = value >> 16;
                *slot.word++ = animTab.word[0];
                *slot.word++ = animTab.word[1];
            } else {
noAnimKey:
                part.frameA = *slot.half++;
                part.frameB = *slot.half++;
                part.weight = *slot.word >> 16;
                slot.word += 3;
            }
        }
        arg1(arg0, &part, arg2);
    }
    if (D_801AAF4C == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_801A3ADC(void) {
    func_800C5338(0x1);
}

void func_801A3AFC(void) {
    func_800C5338(0);
}

void func_801A3B1C(D_801B1C78_Struct *arg0) {
    D_801B1C78 = arg0;
    D_801B1C78->unk0 = 0;
    D_801B1C78->unk1 = 0;
    D_801B1C78->unk3 = D_801B1C78->unk4 = 0;
    D_801B1C78->unk2 = 1;
    D_801AAF4C = 0;
}

void func_801A3B5C(s32 arg0) {
    D_801B1C78_Entry *entry = &D_801B1C78->unk8[D_801B1C78->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B1C78->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B1C78->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B1C78->unk2);
        D_801B1C78->unk1 = entry->unk0 - 3;
    } else {
        D_801B1C78->unk1 = 0;
    }
    D_801B1C78->unk4++;
    D_801B1C78->unk0 = 0;
}

void func_801A3C2C(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B1C78_Struct *queue = D_801B1C78;
    D_801B1C78_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_801A3C64(void) {
    D_801B1C78_Entry *entry;

    if (D_801B1C78->unk0 == 0) {
        if (D_801B1C78->unk4 < D_801B1C78->unk3) {
            entry = &D_801B1C78->unk8[D_801B1C78->unk4];
            if (D_801B1C78->unk1 != 0) {
                D_801B1C78->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_801A3B5C);
                D_801B1C78->unk0 = 1;
            }
        } else if (D_801B1C78->unk1 != 0) {
            D_801B1C78->unk1--;
        }
    }
}

s32 func_801A3D10(void) {
    if (D_801B1C78->unk3 != D_801B1C78->unk4 || D_801B1C78->unk0 != 0 || D_801B1C78->unk2 == 0 || D_801B1C78->unk1 != 0) {
        func_801A3C64();
        func_801A3ADC();
        D_801AAF4C = 1;
        return 1;
    }
    func_801A3AFC();
    D_801AAF4C = 0;
    D_801B1C78->unk3 = D_801B1C78->unk4 = 0;
    D_801B1C78->unk2 = 1;
    return 0;
}

s32 func_801A3DC8(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B1C78->unk4 && D_801B1C78->unk2 != 0 && D_801B1C78->unk1 == 0) || arg0 + 1 < D_801B1C78->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C64();
    }
    if (passed != 0) {
        func_801A3AFC();
    } else {
        func_801A3ADC();
    }
    D_801AAF4C = passed == 0;
    return passed;
}

s32 func_801A3E88(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B1C78->unk4 && D_801B1C78->unk2 != 0 && D_801B1C78->unk1 == 0) || arg0 + 1 < D_801B1C78->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_801A3C64();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A3F1C);

POLY_F4 *func_801A4204(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A42C0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4390);

void func_801A43F8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 0;
    }
}

void func_801A442C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800EF738[i].unk001_1 = 1;
    }
}

void func_801A445C(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_801B9C7C[i] = D_800EF2D0[i].flags;
    }
}

void func_801A4494(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A44D0(void) {
    s32 i;

    for (i = 3; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags |= BATTLE_SLOT_FLAG_UNK04;
        }
    }
}

void func_801A4510(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) {
            D_800EF2D0[i].flags = (D_800EF2D0[i].flags & ~BATTLE_SLOT_FLAG_UNK04) | (D_801B9C7C[i] & BATTLE_SLOT_FLAG_UNK04);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4568);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A46A8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A47CC);

void func_801A4880(SVECTOR *arg0, SVECTOR *arg1) {
    MATRIX m;
    EffectJoint *joints = D_801B1A60->unk060.mesh->skeleton->joints;

    func_800BC420(&D_801B1A60->unk060);
    CompMatrix(&D_801B1A60->mtx, &joints[arg0->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg0);
    gte_rt();
    gte_stsv(arg1);
}

static void func_801A4974(s32 arg0, s32 arg1, SVECTOR *arg2) {
    s32 cosArg0;

    cosArg0 = rcos(arg0);
    arg2->vy = -rsin(arg0);
    arg2->vx = (rsin(arg1) * cosArg0) >> 12;
    arg2->vz = (-rcos(arg1) * cosArg0) >> 12;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A49FC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4AB4);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4B08);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4BD0);

static void func_801A4E14(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801B5C7C_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801B5C7C[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4E88);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A4EDC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A52F4);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A53BC);

void *func_801A5404(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_801A5404_GTE_FLAGS)) {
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

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A587C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5A64);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5AF8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5B38);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5B88);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5C1C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5EA8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A5FF8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6090);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6148);

static void func_801A61E0(func_801A61E0_arg0 *arg0, func_801A61E0_arg0 *arg1, DVECTOR *arg2, DVECTOR *arg3) {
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
        length = D_801B1C7C[absX][absY];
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
        push = arg1->unk0.pad / (arg0->unk0.vz + 0x80);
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

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A63F0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6850);

static s32 func_801A6A80(void) {

    D_801B1B10 = (D_801B1B10 * 128 - D_801B1B10 - D_801B1B10 - D_801B1B10 + 14) & 0x7FFF;
    return D_801B1B10;
}

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6AAC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A6F54);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A70EC);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A7298);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A75D0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A766C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A772C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A77D8);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A789C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A79E0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A7A64);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A7DD0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A8020);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A82A0);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A830C);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801A8400);

INCLUDE_ASM("asm/ovl/effect_065/nonmatchings/effect_065_2990", func_801AA928);

func_800B2A84_List *func_801AAE78(EffectAnimSet *arg0) {
    func_801AA928_arg0 *task;

    func_800BB084(&D_801B9C98);
    D_801B1C74 = &D_801B9C98;
    D_801B1A5C = arg0;
    D_801B1A60 = &D_800EF2D0[arg0->slot];
    func_800B2A00(&D_801B1A84, &D_801B1A94, sizeof(D_801B1A94), 1);
    task = func_800B2A84(&D_801B1A84, func_801AA928);
    effectFillWords((s32 *)&task->unkC, 0, 2);
    return &D_801B1A84;
}
