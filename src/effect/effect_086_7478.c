/**
 * @file effect_086_7478.c
 * @brief Angelo Cannon
 */
#include "common.h"
#include "effect/effect_086_7478.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_086.h"
#include "effect/effect_086_1F10.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "battle/bc_object10.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"

void func_801ADB28(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

s32 func_801AAB10(EffectEntity *entity);

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801AAEC8_record;

static void func_801AB2A0(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x450-byte task that func_801A83C0 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
 * EffectEntity has two s16s and padding. From 0x94 to its end it is a pose buffer, where EffectEntity has an
 * attachment and other fields.
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x74];
    /** 0x74 */ EffectPoseModel *unk74;
    /** 0x78 */ s32 unk78;
    /** 0x7C */ u8 pad7C[0x80 - 0x7C];
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x94 - 0x84];
    /** 0x94 */ s32 unk94[239];
} func_801A8694_arg0;

static s32 func_801A7DA0(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801A757C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_801A8438(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801AA994_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801AA964_arg0;

void func_801AA63C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
    /** 0x0C */ SVECTOR unkC;
    /** 0x14 */ SVECTOR unk14;
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ s16 unk26;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
    /** 0x2C */ s16 unk2C;
    /** 0x2E */ s16 unk2E;
    /** 0x30 */ s16 unk30;
    /** 0x32 */ s16 unk32;
    /** 0x34 */ s16 unk34;
    /** 0x36 */ s16 unk36;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ s16 unk42;
    /** 0x44 */ s16 unk44;
    /** 0x46 */ u8 pad46[2];
} func_801A9F34_arg0;

extern func_801A9F34_arg0 D_801E08CC;

extern func_801A9F34_arg0 D_801E0844;

extern func_801A9F34_arg0 D_801E07B4;

extern func_801A9F34_arg0 D_801E076C;

void func_801A9F34(func_801A9F34_arg0 *arg0, SVECTOR *arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801AAA1C_arg1;

// unk30 overlaps EffectEntity's fields from unk030 to unk0C4, which hold separate values in other scripts.
typedef union {
    EffectEntity entity;
    struct {
        /** 0x000 */ u8 pad0[0x30];
        /** 0x030 */ BattleEffectSlot unk30;
        /** 0x0CC */ EffectMesh unkCC;
        /** 0x0DC */ D_800F05F0_Entry unkDC;
        /** 0x110 */ u8 pad110[0x114 - 0x110];
        /** 0x114 */ VECTOR unk114;
        /** 0x124 */ u8 pad124[0x13E - 0x124];
        /** 0x13E */ s16 unk13E;
    } parts;
} func_801AAA1C_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801AAC0C_scratch;

s32 func_801AAC0C(func_801AAA1C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801E2C88;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801A7DA0_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801A7DA0_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801A7DA0_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801A7DA0_colour *colour;
    func_801A7DA0_depth *depth;
    func_801A7DA0_anim *anim;
} func_801A7DA0_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A7DA0_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801A7DA0_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801A7DA0_depthKey *depth;
    func_801A7DA0_animKey *anim;
} func_801A7DA0_table;

static s32 *func_801A7B94(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801A7B2C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801A7B2C_arg1;

static void func_801A7B2C(s32 arg0, func_801A7B2C_arg1 *arg1, s32 *arg2);

#define FUNC_801A7AC4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801A7AC4_arg1;

static void func_801A7AC4(s32 arg0, func_801A7AC4_arg1 *arg1, s16 *arg2);

s32 func_801A99E8(void);

s32 func_801A8D30(void);

static void func_801AB110(SVECTOR *arg0);

static s32 func_801AD89C(EffectEntity *entity);

void func_801ABE60(EffectEntity *entity);

void func_801ABD38(EffectEntity *entity);

void func_801ABCE0(EffectEntity *entity);

void func_801AC020(EffectEntity *entity);

void func_801ABF3C(EffectEntity *entity);

void func_801ABF10(EffectEntity *entity);

void func_801AD894(EffectEntity *entity);

void func_801AD86C(EffectEntity *entity);

void func_801AD82C(EffectEntity *entity);

void func_801AD750(EffectEntity *entity);

void func_801AD6D8(EffectEntity *entity);

void func_801A94D0(EffectEntity *entity);

void func_801A942C(EffectEntity *entity);

void func_801A923C(EffectEntity *entity);

void func_801A9194(EffectEntity *entity);

void func_801A90F0(EffectEntity *entity);

void func_801A8EB8(EffectEntity *entity);

void func_801A88F8(EffectEntity *entity);

void func_801A88B0(EffectEntity *entity);

void func_801A884C(EffectEntity *entity);

void func_801A87A4(EffectEntity *entity);

void func_801A875C(EffectEntity *entity);

void func_801A86F8(EffectEntity *entity);

void func_801A7478(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A757C);

static void func_801A7944(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801A7AC4(s32 arg0, func_801A7AC4_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801A7AC4_END) {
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

static void func_801A7B2C(s32 arg0, func_801A7B2C_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801A7B2C_END) {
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

static s32 *func_801A7B94(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801E2698 != 0) {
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
        func_801A7B2C(arg4, (func_801A7B2C_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801A7B2C(arg4, (func_801A7B2C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801A7B2C(arg4, (func_801A7B2C_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801A7DA0(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801A7DA0_table depthTab;
    func_801A7DA0_table animTab;
    u8 *entry;
    func_801A7DA0_slot slot;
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
        slot.word = func_801A7B94(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801A7B94(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801A7B94(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801E2698 != 0) {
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
            func_801A7AC4(arg0[1], (func_801A7AC4_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801A7AC4(arg0[1], (func_801A7AC4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801A7AC4(arg0[1], (func_801A7AC4_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801E2698 == 0) {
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
                if (depthKey == FUNC_801A7AC4_END) {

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
            if (D_801E2698 == 0) {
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
                if (animKey == FUNC_801A7AC4_END) {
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
    if (D_801E2698 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A83C0);

s32 func_801A8438(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801E2EF4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801A7DA0(arg0->unk94, func_801A757C, (EffectDrawRequest *)&req);
}

void func_801A8568(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801E2EF4;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801A7DA0(arg0->unk94, func_801A757C, (EffectDrawRequest *)&req);
}

void func_801A8694(EffectEntity *entity) {
    func_801A8694_arg0 *task = (func_801A8694_arg0 *)entity;
    func_801A757C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801E2EF4;
    func_801A7DA0(task->unk94, func_801A757C, (EffectDrawRequest *)&req);
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A86F8);

void func_801A875C(EffectEntity *entity) {
    if (func_801A8438((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A87A4(EffectEntity *entity) {
}

static s32 func_801A87AC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A86F8, func_801A875C, func_801A87A4 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A884C);

void func_801A88B0(EffectEntity *entity) {
    if (func_801A8438((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A88F8(EffectEntity *entity) {
}

static s32 func_801A8900(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A884C, func_801A88B0, func_801A88F8 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A89A0);

void func_801A8A24(EffectEntity *entity) {
    if (func_801A8438((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801A8A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8A74);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8B24);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8B90);

void func_801A8BD8(void) {
    func_800BB084(D_801E2824->unkC);
    D_801E2820->unk164 = 0;
}

void func_801A8C0C(void) {
    D_801E2820->unk100 += D_801E2824->unk8;
    D_801E2820->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8C34);

void func_801A8C7C(void) {
    D_801E2820->unk100 += D_801E2824->unk8;
    D_801E2820->unk16A = 1;
    D_801E2820->unk164 = 0;
}

void func_801A8CB0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CC0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CD0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CE0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8CF0(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8D00(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8D10(void) {
    D_801E2820->unk164 = 0;
}

void func_801A8D20(void) {
    D_801E2820->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8D30);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8D84);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8E64);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A8EB8);

void func_801A90F0(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2824->unk0 == 6) {
        if (D_801E2820->unk164 == 0 && D_801E2820->unk16A != 0) {
            D_801E2820->unk16A = 0;
            D_801E2824++;
            entity->pc--;
        }
    } else if (D_801E2820->unk164 == 0) {
        D_801E2824++;
        entity->pc--;
    }
}

void func_801A9194(EffectEntity *entity) {
}

static s32 func_801A919C(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A8EB8, func_801A90F0, func_801A9194 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A923C);

void func_801A942C(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E2824->unk0 == 6) {
        if (D_801E2820->unk164 == 0 && D_801E2820->unk16A != 0) {
            D_801E2820->unk16A = 0;
            D_801E2824++;
            entity->pc--;
        }
    } else if (D_801E2820->unk164 == 0) {
        D_801E2824++;
        entity->pc--;
    }
}

void func_801A94D0(EffectEntity *entity) {
}

static s32 func_801A94D8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801A923C, func_801A942C, func_801A94D0 };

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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A9578);

static void func_801A9628(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A97B8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A99E8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A9F04);

void func_801A9F2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801A9F34);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA2F0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA38C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA484);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA514);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AA5B4);

void func_801AA63C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    CVECTOR colour = D_800E3D10;

    if (arg1 == 0) {
        arg0->unk028.cv = D_800E3D10;
        arg0->unk028.cv.cd = 0;
        arg0->unk7 = 0;
        return;
    }
    switch (arg2) {
    case 0:
        break;
    case 3:
        arg0->unk028.cv.cd = 2;
        arg0->unk7 = 255 - (arg1 * 255) / 4096;
        arg0->unk7 = arg0->unk7 / 4;
        break;
    case 1:
        arg0->unk028.cv.cd = 2;
        colour.r >>= 1;
        colour.g >>= 1;
        colour.b >>= 1;
        break;
    case 2:
        arg0->unk028.cv.cd = 2;
        break;
    }
    arg0->unk028.cv.r = colour.r - (colour.r * arg1) / 4096;
    arg0->unk028.cv.g = colour.g - (colour.g * arg1) / 4096;
    arg0->unk028.cv.b = colour.b - (colour.b * arg1) / 4096;
}

void func_801AA7B0(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AA63C(slot, arg0, arg1);
        }
    }
}

void func_801AA834(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = PARTY_SLOT_COUNT; i < D_800EF2D0_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AA63C(slot, arg0, arg1);
        }
    }
}

void func_801AA8CC(s16 arg0, s16 arg1) {
    BattleEffectSlot *base;
    BattleEffectSlot *slot;
    s32 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        // Same as slot = &D_800EF2D0[i], but the match needs it split into these three steps.
        base = D_800EF2D0;
        slot = base;
        slot += i;
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801AA63C(slot, arg0, arg1);
        }
    }
}

void func_801AA964(func_801AA964_arg0 *arg0, s16 arg1) {
    func_801AA63C(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801AA994(func_801AA994_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801AAA1C(func_801AAA1C_arg0 *arg0, func_801AAA1C_arg1 *arg1, u16 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    EffectMesh *mesh = &arg0->parts.unkCC;
    D_800F05F0_Entry *entry = &arg0->parts.unkDC;

    slot->unk07C = -1;
    slot->unk078 = NULL;
    slot->unk060.unk001 = 0;
    slot->unk060.unk000 = 0;
    slot->flags |= BATTLE_SLOT_FLAG_UNK02;
    slot->unk060.mesh = slot->unk060.unk008 = mesh;
    slot->unk028.word = 0x808080;
    slot->unk02C.cv = D_800E3E80;
    mesh->skeleton = (EffectSkeleton *)((u8 *)arg1 + arg1->unk04);
    mesh->parts = (u32 *)((u8 *)arg1 + arg1->unk08);
    mesh->unk008 = (u8 *)arg1 + arg1->unk0C;
    mesh->unk00C.u = (u16 *)((u8 *)arg1 + arg1->unk10);
    arg0->parts.unk13E = 0x1000;
    slot->unk084 = (u8 *)entry; // unk084 is a byte pointer in the shared slot struct
    entry->unk2 = arg2;
    entry->unk30 = (u8 *)arg1 + arg1->unk10;
}

void func_801AAADC(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801AAB10(EffectEntity *entity) {
    func_801AAA1C_arg0 *task = (func_801AAA1C_arg0 *)entity;
    BattleEffectSlot *slot = &task->parts.unk30;
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&slot->unk060, &slot->unk060.unk00C) == 1) {
        entity->unk138++;
        func_800BCF6C(&slot->unk060, &slot->unk060.unk00C, slot->unk060.unk00C.unk0.b);
        result = 1;
    }
    return result;
}

s32 func_801AABAC(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801AAC0C(func_801AAA1C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801AAC0C_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801AAC0C_scratch));
    attachment = &slot->unk060;
    RotMatrixYXZ((SVECTOR *)&slot->unkC, &slot->mtx);
    slot->mtx.t[0] = slot->pos.vx;
    slot->mtx.t[1] = slot->pos.vy;
    slot->mtx.t[2] = slot->pos.vz;
    ScaleMatrix(&slot->mtx, &arg0->parts.unk114);
    CompMatrix(&D_800F02C8, &slot->mtx, &scratch->unk0);
    func_800BD1B4(attachment, &scratch->unk0);
    scratch->unk20.unk04 = arg1;
    scratch->unk20.unk14 = 0;
    scratch->unk20.unk16 = 0;
    scratch->unk20.unk18 = 320;
    scratch->unk20.unk1A = 216;
    scratch->unk20.unk1C.word = slot->unk028.word;
    scratch->unk20.unk28 = scratch->unk20.unk29 = scratch->unk20.unk2A = slot->unk7;
    scratch->unk20.unk24 = 0;
    scratch->unk20.unk20 = slot->unk07C;
    scratch->unk20.unk10 = D_801E2C88;
    arg2 = func_800BB1B4(attachment->mesh, &scratch->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800BBE48(slot);
    if (arg0->parts.unk13E != ONE) {
        centre.vx = (slot->unk03A + slot->unk034) / 2;
        centre.vz = (slot->unk03E + slot->unk038) / 2;
        slot->unk034 = centre.vx + ((slot->unk034 - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk03A = centre.vx + ((slot->unk03A - centre.vx) * arg0->parts.unk13E) / 4096;
        slot->unk038 = centre.vz + ((slot->unk038 - centre.vz) * arg0->parts.unk13E) / 4096;
        slot->unk03E = centre.vz + ((slot->unk03E - centre.vz) * arg0->parts.unk13E) / 4096;
    }
    if (!(slot->flags & BATTLE_SLOT_FLAG_UNK20)) {
        arg2 = func_800BC060(slot, D_800FA5E8->unk4064, 16, arg2);
    }
    func_800B36B8(sizeof(func_801AAC0C_scratch));
    return arg2;
}


static void func_801AAEB0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801AAEC8(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801AAEC8_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801AAEC8_record *)(entry->unk30 + entry->unk30[arg1]);
    uv = record->unk5[arg2];
    n = record->unk0;
    for (i = 0; i < 12; i++) {
        if ((entry->unk2 >> i) & 1) {
            if (--n == -1) {
                n = i;
                break;
            }
        }
    }
    x = 832 - (n / 2) * 64;
    y = (n & 1) * 128;
    rect.x = uv[0] + x;
    rect.y = uv[1] + y + 256;
    rect.w = record->unk3;
    rect.h = record->unk4;
    func_800BB140(&rect, record->unk1 + x, record->unk2 + y + 256);
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AAFD8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB0B8);

static void func_801AB110(SVECTOR *arg0) {
    MATRIX unused;
    DVECTOR sxy;
    u32 *ot = D_800FA5E8->ot;
    LINE_F2 *line;

    gte_SetTransMatrix(&D_800F02C8);
    gte_SetRotMatrix(&D_800F02C8);
    gte_ldv0(arg0);
    gte_rtps();
    gte_stsxy(&sxy);
    line = (LINE_F2 *)D_800FA5F0;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx - 8, sxy.vy - 8, sxy.vx + 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    setLineF2(line);
    setRGB0(line, 0, 255, 0);
    setXY2(line, sxy.vx + 8, sxy.vy - 8, sxy.vx - 8, sxy.vy + 8);
    AddPrim(ot, line);
    line++;
    D_800FA5F0 = (s32)line;
}

static void func_801AB2A0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801AB110(&pos);
}

void func_801AB2D8(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801DBDA4 >= 63) {
            D_801DBDA4 = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801DBDA4 < 0) {
            D_801DBDA4 = 0;
        }
    }
    if (buttons & PADLright) {
        D_801DBDA6 += 0x100;
        if (D_801DBDA6 > ONE) {
            D_801DBDA6 = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801DBDA6 -= 0x100;
        if (D_801DBDA6 < 0) {
            D_801DBDA6 = 0;
        }
    }
    func_801AB2A0(arg0, D_801DBDA4, D_801DBDA6);
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB3EC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB4CC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB504);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB560);

void func_801AB5BC(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E076C, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

void func_801AB614(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E07B4, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB66C);

void func_801AB6C8(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E0844, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

void func_801AB720(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        func_801A9F34(&D_801E08CC, &D_801ADEFC->unk0, 0);
        entity->pc++;
    }
}

static void func_801AB778(EffectEntity *entity) {
    if (func_801A99E8() == 1) {
        entity->pc++;
    }
}

void func_801AB7BC(EffectEntity *entity) {
    if (func_801A0364(4) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB800);

void func_801AB840(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB848);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB904);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB958);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AB9C0);

void func_801ABA40(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABA48);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABB0C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABB54);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABBC0);

void func_801ABC14(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABC1C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABCE0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABD38);

void func_801ABE60(EffectEntity *entity) {
}

static s32 func_801ABE68(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABCE0, func_801ABD38, func_801ABE60 };

    handlers[entity->pc](entity);
    func_801A5AC0(entity);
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

void func_801ABF10(EffectEntity *entity) {
    entity->unk04C = &D_801AE204;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ABF3C);

void func_801AC020(EffectEntity *entity) {
}

static s32 func_801AC028(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801ABF10, func_801ABF3C, func_801AC020 };

    handlers[entity->pc](entity);
    func_801A5AD8(entity);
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

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC0D0);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC4EC);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC62C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC748);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC87C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AC988);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACA34);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACAC4);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACB4C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACC98);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACD6C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACE34);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACEF0);

void func_801ACF40(func_801AAA1C_arg0 *arg0) {
    func_801AAB10(&arg0->entity);
    if (arg0->entity.unk136 >= 18) {
        arg0->entity.flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        arg0->entity.pc++;
    }
}

void func_801ACF94(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801ACF9C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD240);

void func_801AD290(EffectEntity *entity) {
    if (func_801A0344(1) != 0) {
        entity->pc++;
    }
}

static void func_801AD2D4(EffectEntity *entity) {
    if (func_801A8D30() == 1) {
        entity->pc++;
    }
}

static void func_801AD318(EffectEntity *entity) {
    if (D_801ADEFC->unk46 >= 15) {
        entity->pc++;
    }
}

void func_801AD350(EffectEntity *entity) {
    if (func_801A027C(2) != 0) {
        entity->pc++;
    }
}

void func_801AD394(EffectEntity *entity) {
    if (func_801A0344(2) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD3D8);

void func_801AD40C(EffectEntity *entity) {
    if (func_801A027C(3) != 0) {
        entity->pc++;
    }
}

void func_801AD450(EffectEntity *entity) {
    if (func_801A0344(3) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD494);

static void func_801AD4D0(EffectEntity *entity) {
    if (D_801ADEFC->unk46 >= 60) {
        entity->pc++;
    }
}

void func_801AD508(EffectEntity *entity) {
    if (func_801A027C(4) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD54C);

void func_801AD598(void) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD5A0);

void func_801AD674(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD67C);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD6D8);

INCLUDE_ASM("asm/ovl/effect_086/nonmatchings/effect_086_7478", func_801AD750);

void func_801AD82C(EffectEntity *entity) {
    if (entity->wait == 0 || D_801ADEFC->unk4C == 1) {
        entity->pc++;
    }
}

void func_801AD86C(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801AD894(EffectEntity *entity) {
}

static s32 func_801AD89C(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801AD6D8, func_801AD750, func_801AD82C,
                                  func_801AD86C, func_801AD894 };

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

static void func_801AD95C(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD970(EffectEntity *entity) {
    entity->pc++;
}

static void func_801AD984(EffectEntity *entity) {
    if (entity->wait == 0) {
        entity->pc++;
    }
}

static void func_801AD9AC(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801E2EE4, func_801AD89C, 0x58, entity);
    entity->pc++;
}

static void func_801ADA04(EffectEntity *entity) {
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

static void func_801ADA64(EffectEntity *entity) {
    entity->pc++;
}

static void func_801ADA78(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801ADAA0(EffectEntity *entity) {
    func_800B2FF8(D_801B2938, &entity->unk060[2]);
    entity->pc++;
}

static void func_801ADAE4(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801ADB0C(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801ADB28(EffectEntity *entity) {
}

s32 func_801ADB30(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801AD95C, func_801AD970, func_801AD984, func_801AD9AC, func_801ADA04,
        func_801ADA64, func_801ADA78, func_801ADAA0, func_801ADAE4, func_801ADB0C,
        func_801ADB28
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    D_801E26A0 = (u8 *)view;
    D_801E269C = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801E2C8C;
        D_801E2C88 = (s32)D_801E2C94;
    } else {
        g_effectPrimCursor = D_801E2C90;
        D_801E2C88 = (s32)D_801E2C98;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    entity->unk05E = 0;
    entity->unk05E += func_800B2B68(&D_801E2EE4);
    entity->unk05E += func_800B2B68(&D_801E29E4);
    entity->unk05E += func_800B2B68(&D_801E2894);
    entity->unk05E += func_800B2B68(&D_801E7854);
    entity->unk05E += func_800B2B68(&D_801E5334);
    entity->unk05E += func_800B2B68(&D_801E76E4);
    entity->unk05E += func_800B2B68(&D_801E9244);
    entity->unk05E += func_800B2B68(&D_801E2C74);
    entity->unk05C++;
    entity->unk024++;
    if (entity->flags & EFFECT_FLAG_STOP) {
        if (entity->wait == 0) {
            effectReleaseWait(entity);
            return 2;
        }
    }
    return 0;
}
