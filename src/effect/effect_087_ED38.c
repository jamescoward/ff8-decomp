/**
 * @file effect_087_ED38.c
 * @brief Angelo Strike
 */
#include "common.h"
#include "effect/effect_087_ED38.h"
#include "effect.h"
#include "effect/lib/entity.h"
#include "battle/bc_object11.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_087_1F20.h"
#include "effect/effect_087_DB98.h"
#include "effect/lib/func_801A520C.h"
#include "effect/lib/bankclear.h"
#include "effect/lib/drawscript.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object14.h"
#include "battle/bc_object10.h"
#include "effect/effect_087.h"
#include "effect/lib/common.h"
#include "effect/lib/func_801A745C.h"
#include "effect/lib/rotz.h"
#include "effect/lib/tables.h"
#include "effect/lib/packet.h"
#include "battle/bc_object12.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "effect/lib/step.h"

typedef struct {
    /** 0x00 */ u8 pad0[0x1C];
    /** 0x1C */ SVECTOR unk1C;
    /** 0x24 */ s16 unk24;
    /** 0x26 */ u16 flags;
    /** 0x28 */ u8 wait;
    /** 0x29 */ u8 pc;
    /** 0x2A */ u8 pad2A[0x78 - 0x2A];
    /** 0x78 */ SVECTOR unk78;
    /** 0x80 */ s16 unk80;
    /** 0x82 */ s16 unk82;
    /** 0x84 */ u8 pad84[0x90 - 0x84];
} func_801B3E64_task;

void func_801B6504(EffectEntity *entity);

// EFFECT_SCRATCH_MATRIX, reached with the PsyQ macro.
#define EFFECT_SCRATCHPAD ((MATRIX *)getScratchAddr(0xB8))
#define EFFECT_FRAME_ODD 0x1

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 unk5[1][2];
} func_801B2808_record;

static void func_801B2BE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

/**
 * The 0x25C-byte task that func_801AFC08 spawns keeps a model pointer, a word and an s16 at 0x74, 0x78 and 0x82, where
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
    /** 0x94 */ s32 unk94[114];
} func_801AFEDC_arg0;

static s32 func_801AF5E8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2);

void func_801AEE3C(s32 *arg0, EffectPartPose *arg1, EffectDrawRequest *arg2);

s32 func_801AFC80(func_801A745C_arg0 *arg0);

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13C - 0xCC];
    /** 0x13C */ s16 unk13C;
} func_801B22D4_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x30];
    /** 0x30 */ BattleEffectSlot unk30;
    /** 0xCC */ u8 padCC[0x13A - 0xCC];
    /** 0x13A */ s16 unk13A;
} func_801B22A4_arg0;

void func_801B1F7C(BattleEffectSlot *arg0, s16 arg1, s16 arg2);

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
} func_801B16DC_arg0;

extern func_801B16DC_arg0 D_801E8528;

extern func_801B16DC_arg0 D_801E84A0;

void func_801B16DC(func_801B16DC_arg0 *arg0, SVECTOR *arg1, s16 arg2);

typedef struct {
    /** 0x00 */ u8 pad00[0x04];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801B235C_arg1;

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
} func_801B235C_arg0;

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_801B254C_scratch;

s32 func_801B254C(func_801B235C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2);

extern s32 D_801EA850;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801AF5E8_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801AF5E8_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801AF5E8_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801AF5E8_colour *colour;
    func_801AF5E8_depth *depth;
    func_801AF5E8_anim *anim;
} func_801AF5E8_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF5E8_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801AF5E8_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801AF5E8_depthKey *depth;
    func_801AF5E8_animKey *anim;
} func_801AF5E8_table;

static s32 *func_801AF3DC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

#define FUNC_801AF374_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801AF374_arg1;

static void func_801AF374(s32 arg0, func_801AF374_arg1 *arg1, s32 *arg2);

#define FUNC_801AF30C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_801AF30C_arg1;

static void func_801AF30C(s32 arg0, func_801AF30C_arg1 *arg1, s16 *arg2);

s32 func_801B1190(void);

s32 func_801B04E0(void);

static void func_801B2A50(SVECTOR *arg0);

static s32 func_801B6230(EffectEntity *entity);

void func_801B3F48(EffectEntity *entity);

void func_801B3E64(EffectEntity *entity);

void func_801B3E38(EffectEntity *entity);

void func_801B3D98(EffectEntity *entity);

void func_801B3A7C(EffectEntity *entity);

void func_801B6228(EffectEntity *entity);

void func_801B6200(EffectEntity *entity);

void func_801B61C0(EffectEntity *entity);

void func_801B6140(EffectEntity *entity);

void func_801B60C8(EffectEntity *entity);

void func_801B1ED4(EffectEntity *entity);

void func_801B1E8C(EffectEntity *entity);

void func_801B1DE4(EffectEntity *entity);

void func_801B0C78(EffectEntity *entity);

void func_801B0BD4(EffectEntity *entity);

void func_801B09E4(EffectEntity *entity);

void func_801B093C(EffectEntity *entity);

void func_801B0898(EffectEntity *entity);

void func_801B0660(EffectEntity *entity);

void func_801B022C(EffectEntity *entity);

void func_801B01E4(EffectEntity *entity);

void func_801B0158(EffectEntity *entity);

void func_801B00B0(EffectEntity *entity);

void func_801B0068(EffectEntity *entity);

void func_801AFFD4(EffectEntity *entity);

void func_801AED38(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AEE3C);

static void func_801AF18C(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_801AF30C(s32 arg0, func_801AF30C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF30C_END) {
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

static void func_801AF374(s32 arg0, func_801AF374_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801AF374_END) {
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

static s32 *func_801AF3DC(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_801E97A0 != 0) {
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
        func_801AF374(arg4, (func_801AF374_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801AF374(arg4, (func_801AF374_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801AF374(arg4, (func_801AF374_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801AF5E8(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801AF5E8_table depthTab;
    func_801AF5E8_table animTab;
    u8 *entry;
    func_801AF5E8_slot slot;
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
        slot.word = func_801AF3DC(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_801AF3DC(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_801AF3DC(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_801E97A0 != 0) {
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
            func_801AF30C(arg0[1], (func_801AF30C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_801AF30C(arg0[1], (func_801AF30C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_801AF30C(arg0[1], (func_801AF30C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_801E97A0 == 0) {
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
                if (depthKey == FUNC_801AF30C_END) {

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
            if (D_801E97A0 == 0) {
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
                if (animKey == FUNC_801AF30C_END) {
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
    if (D_801E97A0 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFC08);

s32 func_801AFC80(func_801A745C_arg0 *arg0) {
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
    req.unk48 = D_801EAABC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    return func_801AF5E8(arg0->unk94, func_801AEE3C, (EffectDrawRequest *)&req);
}

void func_801AFDB0(func_801A745C_arg0 *arg0) {
    func_801A66E0_arg2 req;

    req.unk0 = arg0->unk30;
    ScaleMatrix(&req.unk0, &arg0->unk50);
    req.unk0.t[0] = arg0->unk1C.vx;
    req.unk0.t[1] = arg0->unk1C.vy;
    req.unk0.t[2] = arg0->unk1C.vz;
    CompMatrix(&D_800F02C8, &req.unk0, &req.unk0);
    req.unk48 = D_801EAABC;
    req.unk54 = arg0->unk86;
    req.unk44 = arg0->unk7C;
    req.unk38 = arg0->unk70;
    req.unk4C = arg0->unk8C;
    req.unk4E = arg0->unk8E;
    req.unk50 = arg0->unk90;
    req.unk52 = arg0->unk92;
    req.unk56 = arg0->unk80;
    req.unk58 = arg0->unk88;
    func_801AF5E8(arg0->unk94, func_801AEE3C, (EffectDrawRequest *)&req);
}

void func_801AFEDC(EffectEntity *entity) {
    func_801AFEDC_arg0 *task = (func_801AFEDC_arg0 *)entity;
    func_801AEE3C_arg2 req;

    effectMatrixIdentity(&req.unk0);
    req.unk0.t[0] = entity->pos.vx;
    req.unk0.t[1] = entity->pos.vy;
    req.unk0.t[2] = entity->pos.vz;
    req.unk48 = D_801EAABC;
    func_801AF5E8(task->unk94, func_801AEE3C, (EffectDrawRequest *)&req);
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFF40);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801AFFD4);

void func_801B0068(EffectEntity *entity) {
    if (func_801AFC80((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B00B0(EffectEntity *entity) {
}

static s32 func_801B00B8(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801AFFD4, func_801B0068, func_801B00B0 };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0158);

void func_801B01E4(EffectEntity *entity) {
    if (func_801AFC80((func_801A745C_arg0 *)entity) == 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B022C(EffectEntity *entity) {
}

static s32 func_801B0234(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0158, func_801B01E4, func_801B022C };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B02D4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0340);

void func_801B0388(void) {
    func_800BB084(D_801E992C->unkC);
    D_801E9928->unk164 = 0;
}

void func_801B03BC(void) {
    D_801E9928->unk100 += D_801E992C->unk8;
    D_801E9928->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B03E4);

void func_801B042C(void) {
    D_801E9928->unk100 += D_801E992C->unk8;
    D_801E9928->unk16A = 1;
    D_801E9928->unk164 = 0;
}

void func_801B0460(void) {
    D_801E9928->unk164 = 0;
}

void func_801B0470(void) {
    D_801E9928->unk164 = 0;
}

void func_801B0480(void) {
    D_801E9928->unk164 = 0;
}

void func_801B0490(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04A0(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04B0(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04C0(void) {
    D_801E9928->unk164 = 0;
}

void func_801B04D0(void) {
    D_801E9928->unk164 = 0;
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B04E0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0534);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B060C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0660);

void func_801B0898(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E992C->unk0 == 6) {
        if (D_801E9928->unk164 == 0 && D_801E9928->unk16A != 0) {
            D_801E9928->unk16A = 0;
            D_801E992C++;
            entity->pc--;
        }
    } else if (D_801E9928->unk164 == 0) {
        D_801E992C++;
        entity->pc--;
    }
}

void func_801B093C(EffectEntity *entity) {
}

static s32 func_801B0944(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B0660, func_801B0898, func_801B093C };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B09E4);

void func_801B0BD4(EffectEntity *entity) {
    if (entity->flags & EFFECT_FLAG_STOP) {
        entity->pc++;
    } else if (D_801E992C->unk0 == 6) {
        if (D_801E9928->unk164 == 0 && D_801E9928->unk16A != 0) {
            D_801E9928->unk16A = 0;
            D_801E992C++;
            entity->pc--;
        }
    } else if (D_801E9928->unk164 == 0) {
        D_801E992C++;
        entity->pc--;
    }
}

void func_801B0C78(EffectEntity *entity) {
}

static s32 func_801B0C80(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B09E4, func_801B0BD4, func_801B0C78 };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0D20);

static void func_801B0DD0(SVECTOR *arg0) {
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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B0F60);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1190);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B16AC);

void func_801B16D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B16DC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1A98);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1B34);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1C2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1CBC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1D5C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B1DE4);

void func_801B1E8C(EffectEntity *entity) {
    if (effectDrawScriptRun((EffectDrawScript *)entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B1ED4(EffectEntity *entity) {
}

static s32 func_801B1EDC(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B1DE4, func_801B1E8C, func_801B1ED4 };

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

void func_801B1F7C(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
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

void func_801B20F0(s16 arg0, s16 arg1) {
    BattleEffectSlot *slot = D_800EF2D0;
    s32 i;

    for (i = 0; i < D_800EF2D0_COUNT; i++, slot++) {
        if (slot->flags & BATTLE_SLOT_FLAG_UNK02) {
            slot->flags |= BATTLE_SLOT_FLAG_UNK800;
            func_801B1F7C(slot, arg0, arg1);
        }
    }
}

void func_801B2174(s16 arg0, s16 arg1) {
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
            func_801B1F7C(slot, arg0, arg1);
        }
    }
}

void func_801B220C(s16 arg0, s16 arg1) {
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
            func_801B1F7C(slot, arg0, arg1);
        }
    }
}

void func_801B22A4(func_801B22A4_arg0 *arg0, s16 arg1) {
    func_801B1F7C(&arg0->unk30, arg0->unk13A, arg1);
}

void func_801B22D4(func_801B22D4_arg0 *arg0) {
    BattleEffectSlot *slot = &arg0->unk30;
    s16 scale = arg0->unk13C;

    slot->unk02C.cv.r = D_800E3E80.r - (D_800E3E80.r * scale) / 0x1000;
    slot->unk02C.cv.g = D_800E3E80.g - (D_800E3E80.g * scale) / 0x1000;
    slot->unk02C.cv.b = D_800E3E80.b - (D_800E3E80.b * scale) / 0x1000;
}

static void func_801B235C(func_801B235C_arg0 *arg0, func_801B235C_arg1 *arg1, u16 arg2) {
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

void func_801B241C(EffectEntity *entity, s16 arg1) {
    entity->unk136 = 0;
    func_800BCF6C(&entity->unk090, &entity->unk090.unk00C, arg1);
}

s32 func_801B2450(EffectEntity *entity) {
    func_801B235C_arg0 *task = (func_801B235C_arg0 *)entity;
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

s32 func_801B24EC(EffectEntity *entity) {
    s32 result = 0;

    entity->unk136++;
    if (func_800BCA3C(&entity->unk090, &entity->unk090.unk00C) == 1) {
        entity->unk138 = 0;
        result = 1;
    }
    return result;
}

s32 func_801B254C(func_801B235C_arg0 *arg0, func_800BB368_out *arg1, s32 arg2) {
    BattleEffectSlot *slot = &arg0->parts.unk30;
    struct EffectAttachment *attachment;
    func_801B254C_scratch *scratch;
    SVECTOR centre;

    scratch = func_800B3698(sizeof(func_801B254C_scratch));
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
    scratch->unk20.unk10 = D_801EA850;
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
    func_800B36B8(sizeof(func_801B254C_scratch));
    return arg2;
}


static void func_801B27F0(EffectEntity *entity, EffectEntityUnk110 *arg1, u16 arg2) {
    entity->unk110 = arg1;
    entity->unk12E = arg2;
    entity->unk12C = 0;
    entity->unk130 = 0;
    entity->unk132 = 0;
}

void func_801B2808(BattleEffectSlot *arg0, u16 arg1, u16 arg2) {
    D_800F05F0_Entry *entry = (D_800F05F0_Entry *)arg0->unk084;
    func_801B2808_record *record;
    u8 *uv;
    RECT rect;
    s32 n;
    s32 i;
    s32 x;
    s32 y;

    if (entry->unk30 == NULL || entry->unk30[arg1] == 0) {
        return;
    }
    record = (func_801B2808_record *)(entry->unk30 + entry->unk30[arg1]);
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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2918);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B29F8);

static void func_801B2A50(SVECTOR *arg0) {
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

static void func_801B2BE0(BattleEffectSlot *arg0, s16 arg1, s16 arg2) {
    SVECTOR pos;

    func_800B3960(arg0, arg1, arg2, &pos);
    func_801B2A50(&pos);
}

void func_801B2C18(BattleEffectSlot *arg0) {
    s32 buttons = GetPressedButtons(0, 0);

    if (buttons & PADLup) {
        if (++D_801E321C >= 63) {
            D_801E321C = 62;
        }
    }
    if (buttons & PADLdown) {
        if (--D_801E321C < 0) {
            D_801E321C = 0;
        }
    }
    if (buttons & PADLright) {
        D_801E321E += 0x100;
        if (D_801E321E > ONE) {
            D_801E321E = ONE;
        }
    }
    if (buttons & PADLleft) {
        D_801E321E -= 0x100;
        if (D_801E321E < 0) {
            D_801E321E = 0;
        }
    }
    func_801B2BE0(arg0, D_801E321C, D_801E321E);
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2D2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2E60);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2ED0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2F2C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B2F94);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B302C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B30A8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3124);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3194);

void func_801B323C(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        func_801B16DC(&D_801E84A0, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

void func_801B3294(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        func_801B16DC(&D_801E8528, &D_801B6958->unk0, 0);
        entity->pc++;
    }
}

static void func_801B32EC(EffectEntity *entity) {
    if (func_801B1190() == 1) {
        entity->pc++;
    }
}

void func_801B3330(EffectEntity *entity) {
    if (func_801A0374(3) != 0) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3374);

void func_801B33B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B33BC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3488);

void func_801B34FC(EffectEntity *arg0) {
    arg0->unk050 -= 0x200;
    if (arg0->unk050 <= 0) {
        arg0->unk050 = 0;
        arg0->pc++;
    }
}

void func_801B3530(EffectEntity *entity) {
    if (entity->unk024 >= 10) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B355C);

void func_801B35A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B35AC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3694);

void func_801B373C(EffectEntity *entity) {
    if (entity->unk024 >= 0x19) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3770(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3778);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3894);

void func_801B3924(EffectEntity *entity) {
    if (entity->unk024 >= 0x10) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B3958(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3960);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3A7C);

void func_801B3D98(EffectEntity *entity) {
}

static s32 func_801B3DA0(EffectEntity *entity) {
    EffectHandler handlers[2] = { func_801B3A7C, func_801B3D98 };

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

void func_801B3E38(EffectEntity *entity) {
    entity->unk04C = &D_801B6D48;
    entity->unk056 = -0x40;
    entity->unk052 = 7;
    entity->pc++;
}

void func_801B3E64(EffectEntity *entity) {
    func_801B3E64_task *task = (func_801B3E64_task *)entity;

    if (effectStepCounter(entity) != 0) {
        entity->flags |= EFFECT_FLAG_STOP | EFFECT_FLAG_DONE;
        entity->pc++;
    }
    task->unk78.vy += task->unk82;
    task->unk78.vx -= task->unk78.vx / 8;
    task->unk78.vz -= task->unk78.vz / 8;
    entity->pos.vx += task->unk78.vx / 16;
    entity->pos.vy += task->unk78.vy / 16;
    entity->pos.vz += task->unk78.vz / 16;
}

void func_801B3F48(EffectEntity *entity) {
}

static s32 func_801B3F50(EffectEntity *entity) {
    EffectHandler handlers[3] = { func_801B3E38, func_801B3E64, func_801B3F48 };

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

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B3FF8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B429C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B43DC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4460);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B45BC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B45CC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B46F0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4A20);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4A8C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4AF8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4C68);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4E60);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4EF4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B4FC8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5114);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B51E0);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B53A4);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5404);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5594);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B56AC);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5788);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5808);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5890);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B59B8);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5A10);

void func_801B5A78(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5A80);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5CBC);

void func_801B5D30(EffectEntity *entity) {
    if (func_801A0354(1) != 0) {
        entity->pc++;
    }
}

static void func_801B5D74(EffectEntity *entity) {
    if (func_801B04E0() == 1) {
        entity->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5DB8);

void func_801B5E34(EffectEntity *entity) {
    if (func_801A028C(2) != 0) {
        entity->pc++;
    }
}

void func_801B5E78(EffectEntity *entity) {
    if (func_801A0354(2) != 0) {
        entity->pc++;
    }
}

void func_801B5EBC(EffectEntity *entity) {
    if (D_801B6958->unk46 >= 72) {
        D_801B6958->unk48 = 1;
        entity->pc++;
    }
}

void func_801B5EF8(EffectEntity *entity) {
    if (func_801A028C(3) != 0) {
        entity->pc++;
    }
}

void func_801B5F3C(EffectEntity *entity) {
    if (func_801A0354(3) != 0) {
        entity->flags |= EFFECT_FLAG_STOP;
        entity->pc++;
    }
}

void func_801B5F88(void) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B5F90);

void func_801B6064(EffectEntity *entity) {
}

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B606C);

INCLUDE_ASM("asm/ovl/effect_087/nonmatchings/effect_087_ED38", func_801B60C8);

void func_801B6140(EffectEntity *entity) {
    if (D_801B6958->unk48 == 1) {
        func_800BFE1C(&entity->animSet->anims[entity->unk02A].parts[entity->unk02B]);
        entity->pc++;
    }
}

void func_801B61C0(EffectEntity *entity) {
    if (entity->wait == 0 || D_801B6958->unk4C == 1) {
        entity->pc++;
    }
}

void func_801B6200(EffectEntity *entity) {
    entity->unk010->unk063 = 0;
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B6228(EffectEntity *entity) {
}

static s32 func_801B6230(EffectEntity *entity) {
    EffectHandler handlers[5] = { func_801B60C8, func_801B6140, func_801B61C0,
                                  func_801B6200, func_801B6228 };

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

static void func_801B62F0(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6304(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6318(EffectEntity *entity) {
    if (entity->wait == 0) {
        g_effectEmitterBank = (EffectEmitter *)D_801E97AC;
        D_801E97AC += EFFECT_EMITTER_BANK_BYTES;
        g_effectParticleBank = (EffectParticle *)D_801E97AC;
        D_801E97AC += EFFECT_PARTICLE_BANK_BYTES;
        effectBanksClear();
        entity->pc++;
    }
}

static void func_801B6388(EffectEntity *entity) {
    entity->unk063 = 1;
    effectSpawnTask(&D_801EAAAC, func_801B6230, 0x58, entity);
    entity->pc++;
}

static void func_801B63E0(EffectEntity *entity) {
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

static void func_801B6440(EffectEntity *entity) {
    entity->pc++;
}

static void func_801B6454(EffectEntity *entity) {
    if (entity->unk05E == 0) {
        entity->pc++;
    }
}

static void func_801B647C(EffectEntity *entity) {
    func_800B2FF8(D_801BA1A0, &entity->unk060[2]);
    entity->pc++;
}

static void func_801B64C0(EffectEntity *entity) {
    if (entity->unk060[2] != 0) {
        entity->pc++;
    }
}

static void func_801B64E8(EffectEntity *entity) {
    entity->flags |= EFFECT_FLAG_STOP;
    entity->pc++;
}

void func_801B6504(EffectEntity *entity) {
}

s32 func_801B650C(EffectEntity *entity) {
    EffectHandler handlers[11] = {
        func_801B62F0, func_801B6304, func_801B6318, func_801B6388, func_801B63E0,
        func_801B6440, func_801B6454, func_801B647C, func_801B64C0, func_801B64E8,
        func_801B6504
    };
    MATRIX *view = EFFECT_SCRATCHPAD;

    *view = D_800F02C8;
    g_effectStackTop = (u8 *)view;
    g_effectStackBase = view;
    if (entity->unk05C & EFFECT_FRAME_ODD) {
        g_effectPrimCursor = D_801EA854;
        D_801EA850 = (s32)D_801EA85C;
    } else {
        g_effectPrimCursor = D_801EA858;
        D_801EA850 = (s32)D_801EA860;
    }
    effectCacheAnimSlotAnchors(entity);
    handlers[entity->pc](entity);
    g_effectParticleTotal = 0;
    entity->unk05E = 0;
    g_effectLiveTotal = 0;
    entity->unk05E += func_800B2B68(&D_801EAAAC);
    entity->unk05E += func_800B2B68(&D_801E9AEC);
    entity->unk05E += func_800B2B68(&D_801E999C);
    entity->unk05E += func_800B2B68(&D_801EFC5C);
    entity->unk05E += func_800B2B68(&g_effectChildPool);
    entity->unk05E += func_800B2B68(&D_801ECB3C);
    entity->unk05E += func_800B2B68(&D_801EFACC);
    entity->unk05E += func_800B2B68(&D_801F0A9C);
    entity->unk05E += func_800B2B68(&D_801E9D7C);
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
