/**
 * @file effect_291_2990.c
 * @brief Pandemona Summon (Tornado Zone)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_291_2990.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
} D_801B3C68_Entry;

extern D_801B3C68_Entry D_801B3C68[];

typedef struct {
    /** 0x00 */ SVECTOR unk0;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ s32 unk10;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s32 unk18;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 unk20;
    /** 0x21 */ u8 unk21;
    /** 0x22 */ u8 unk22;
    /** 0x23 */ u8 pad23;
} func_80194B88_node;

typedef struct {
    /** 0x00 */ s32 words[4];
    /** 0x10 */ s16 unk10;
} func_80194424_rot;

extern EffectAnimSet *D_801B3BC4;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_80193408_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_80193408_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_80193408_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_80193408_colour *colour;
    func_80193408_depth *depth;
    func_80193408_anim *anim;
} func_80193408_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193408_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_80193408_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_80193408_depthKey *depth;
    func_80193408_animKey *anim;
} func_80193408_table;

static s32 *func_801931FC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_80193194_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193194_arg1;

static void func_80193194(s32 arg0, func_80193194_arg1 *arg1, s32 *arg2);

#define FUNC_8019312C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019312C_arg1;

static void func_8019312C(s32 arg0, func_8019312C_arg1 *arg1, s16 *arg2);

void func_80193A48(void);

static void func_80193A28(void);

void func_80193AA8(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B3C64_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B3C64_Entry unk8[0];
} D_801B3C64_Struct;

extern D_801B3C64_Struct *D_801B3C64;

void func_80193BB0(void);

void func_80192990(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192A20(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80192B24);

static void func_80192FAC(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019312C(s32 arg0, func_8019312C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019312C_END) {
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

static void func_80193194(s32 arg0, func_80193194_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_80193194_END) {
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

static s32 *func_801931FC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_8019B358 != 0) {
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
        func_80193194(arg4, (func_80193194_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_80193194(arg4, (func_80193194_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_80193194(arg4, (func_80193194_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_80193408(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_80193408_table depthTab;
    func_80193408_table animTab;
    u8 *entry;
    func_80193408_slot slot;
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
        slot.word = func_801931FC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801931FC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801931FC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_8019B358 != 0) {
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
            func_8019312C(arg0[1], (func_8019312C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019312C(arg0[1], (func_8019312C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019312C(arg0[1], (func_8019312C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_8019B358 == 0) {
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
                if (depthKey == FUNC_8019312C_END) {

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
            if (D_8019B358 == 0) {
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
                if (animKey == FUNC_8019312C_END) {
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
    if (D_8019B358 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_80193A28(void) {
    func_800C5338(0x1);
}

void func_80193A48(void) {
    func_800C5338(0);
}

void func_80193A68(D_801B3C64_Struct *arg0) {
    D_801B3C64 = arg0;
    D_801B3C64->unk0 = 0;
    D_801B3C64->unk1 = 0;
    D_801B3C64->unk3 = D_801B3C64->unk4 = 0;
    D_801B3C64->unk2 = 1;
    D_8019B358 = 0;
}

void func_80193AA8(s32 arg0) {
    D_801B3C64_Entry *entry = &D_801B3C64->unk8[D_801B3C64->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801B3C64->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801B3C64->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801B3C64->unk2);
        D_801B3C64->unk1 = entry->unk0 - 3;
    } else {
        D_801B3C64->unk1 = 0;
    }
    D_801B3C64->unk4++;
    D_801B3C64->unk0 = 0;
}

void func_80193B78(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B3C64_Struct *queue = D_801B3C64;
    D_801B3C64_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_80193BB0(void) {
    D_801B3C64_Entry *entry;

    if (D_801B3C64->unk0 == 0) {
        if (D_801B3C64->unk4 < D_801B3C64->unk3) {
            entry = &D_801B3C64->unk8[D_801B3C64->unk4];
            if (D_801B3C64->unk1 != 0) {
                D_801B3C64->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_80193AA8);
                D_801B3C64->unk0 = 1;
            }
        } else if (D_801B3C64->unk1 != 0) {
            D_801B3C64->unk1--;
        }
    }
}

s32 func_80193C5C(void) {
    if (D_801B3C64->unk3 != D_801B3C64->unk4 || D_801B3C64->unk0 != 0 || D_801B3C64->unk2 == 0 || D_801B3C64->unk1 != 0) {
        func_80193BB0();
        func_80193A28();
        D_8019B358 = 1;
        return 1;
    }
    func_80193A48();
    D_8019B358 = 0;
    D_801B3C64->unk3 = D_801B3C64->unk4 = 0;
    D_801B3C64->unk2 = 1;
    return 0;
}

s32 func_80193D14(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B3C64->unk4 && D_801B3C64->unk2 != 0 && D_801B3C64->unk1 == 0) || arg0 + 1 < D_801B3C64->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80193BB0();
    }
    if (passed != 0) {
        func_80193A48();
    } else {
        func_80193A28();
    }
    D_8019B358 = passed == 0;
    return passed;
}

s32 func_80193DD4(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B3C64->unk4 && D_801B3C64->unk2 != 0 && D_801B3C64->unk1 == 0) || arg0 + 1 < D_801B3C64->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80193BB0();
    }
    return passed;
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80193E68);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019406C);

static void func_80194100(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80194130(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194190);

void func_80194424(MATRIX *arg0) {
    ((func_80194424_rot *)arg0)->words[0] = ((func_80194424_rot *)&D_800F02C8)->words[0];
    ((func_80194424_rot *)arg0)->words[1] = ((func_80194424_rot *)&D_800F02C8)->words[1];
    ((func_80194424_rot *)arg0)->words[2] = ((func_80194424_rot *)&D_800F02C8)->words[2];
    ((func_80194424_rot *)arg0)->words[3] = ((func_80194424_rot *)&D_800F02C8)->words[3];
    arg0->m[2][2] = D_800F02C8.m[2][2];
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];
}

void func_801944D0(s32 arg0, s32 arg1) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sine;
    s32 cosine;

    dy = (D_800E3D70.vy - D_800E3D78.vy) * arg1 >> 12;
    dx = (D_800E3D70.vx - D_800E3D78.vx) * arg1 >> 12;
    dz = (D_800E3D70.vz - D_800E3D78.vz) * arg1 >> 12;
    D_800E3D70.vy = D_800E3D78.vy + dy;
    sine = rsin(arg0);
    cosine = rcos(arg0);
    D_800E3D70.vx = D_800E3D78.vx + ((dx * cosine - dz * sine) >> 12);
    D_800E3D70.vz = D_800E3D78.vz + ((dx * sine + dz * cosine) >> 12);
}

static void func_80194604(BattleEffectSlot *arg0, SVECTOR *arg1, SVECTOR *arg2) {
    MATRIX m;
    EffectJoint *joints = arg0->unk060.mesh->skeleton->joints;

    CompMatrix(&arg0->mtx, &joints[arg1->pad].mtx, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    gte_ldv0(arg1);
    gte_rt();
    gte_stsv(arg2);
}

void func_801946D0(BattleEffectSlot *arg0) {
    s32 slot = arg0 - D_800EF2D0;
    s32 i;

    for (i = 0; i < D_801B3BC4->anims->unk010; i++) {
        if (D_801B3BC4->anims->parts[i].half[0].unk0 == slot) {
            func_800BFE1C(&D_801B3BC4->anims->parts[i]);
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801947A0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194864);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194928);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194A6C);

s32 func_80194B88(s32 arg0, s32 arg1, func_80194B88_node *arg2, SVECTOR *arg3, SVECTOR *arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 i;

    if (arg1 < arg0) {
        // The nodes are copied word by word, last word first, because a struct copy doesn't match.
        // The loop has to count down for the match too.
        s32 *dst = (s32 *)&arg2[arg1 + 1];
        s32 *src = (s32 *)&arg2[arg1];

        for (i = arg1 * (sizeof(func_80194B88_node) / sizeof(s32)) - 1; i != -1; i--) {
            dst--;
            src--;
            *dst = *src;
        }
        arg1++;
    }
    arg2->unk0 = *arg3;
    arg2->unk8 = *arg4;
    arg2->unk20 = arg5;
    arg2->unk21 = arg6;
    arg2->unk22 = arg7;
    return arg1;
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194C4C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80194FCC);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195288);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801952B0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019535C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801955A8);

static void func_801955B0(s32 arg0, s16 arg1, MATRIX *arg2) {
    D_801B3C68_Entry *entry;
    s32 *word = (s32 *)arg2;
    s32 x;
    s32 y;
    s32 i;

    for (i = 5; i != 0; i--) {
        *word++ = 0;
    }
    entry = &D_801B3C68[arg0 & 0xFFF];
    x = entry->unk2 * arg1;
    y = (entry->unk0 * arg1) >> 12;
    x >>= 12;
    arg2->m[0][0] = arg1;
    arg2->m[2][2] = arg2->m[1][1] = x;
    arg2->m[2][1] = -y;
    arg2->m[1][2] = y;
}

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195624);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195678);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195A14);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195AD8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195C28);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195D10);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80195DC8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801962C4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801968D8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801969A8);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196A1C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196D18);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80196D8C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801970D4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_80197190);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_801973D4);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AAE0);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AB08);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019AB2C);

INCLUDE_ASM("asm/ovl/effect_291/nonmatchings/effect_291_2990", func_8019B1B8);
