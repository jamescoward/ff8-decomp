/**
 * @file effect_325_542C.c
 * @brief Diablos Summon (Dark Messenger)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_325_542C.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"
#include "battle/bc_object13.h"
#include "battle/bc_object11.h"

typedef struct {
    /** 0x0 */ s16 unk0;
    /** 0x2 */ s16 unk2;
    /** 0x4 */ s16 unk4;
} func_80197DFC_vec;

typedef struct {
    /** 0x0 */ func_80197DFC_vec unk0;
    /** 0x6 */ func_80197DFC_vec unk6;
} func_80197DFC_arg0;

#define FUNC_80198F94_GTE_FLAGS 0x60000

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_801961E4_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_801961E4_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_801961E4_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_801961E4_colour *colour;
    func_801961E4_depth *depth;
    func_801961E4_anim *anim;
} func_801961E4_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801961E4_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_801961E4_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_801961E4_depthKey *depth;
    func_801961E4_animKey *anim;
} func_801961E4_table;

static s32 *func_80195FD8(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80196D50_work;

#define FUNC_80195F70_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80195F70_arg1;

static void func_80195F70(s32 arg0, func_80195F70_arg1 *arg1, s32 *arg2);

#define FUNC_80195F08_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_80195F08_arg1;

static void func_80195F08(s32 arg0, func_80195F08_arg1 *arg1, s16 *arg2);

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80196C44_arg2;

void func_80196824(void);

static void func_80196804(void);

extern s32 D_801A3DA0;

void func_80196884(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801A3E38_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801A3E38_Entry unk8[0];
} D_801A3E38_Struct;

extern D_801A3E38_Struct *D_801A3E38;

void func_8019698C(void);

void func_8019542C(MATRIX *arg0, MATRIX *arg1) {
    VECTOR side;
    VECTOR up;
    VECTOR forward;

    up.vx = arg0->m[0][1];
    up.vy = arg0->m[1][1];
    up.vz = arg0->m[2][1];
    VectorNormal(&up, &up);
    arg1->m[0][1] = up.vx;
    arg1->m[1][1] = up.vy;
    arg1->m[2][1] = up.vz;
    side.vx = up.vy;
    side.vy = -up.vx;
    side.vz = 0;
    VectorNormal(&side, &side);
    arg1->m[0][0] = side.vx;
    arg1->m[1][0] = side.vy;
    arg1->m[2][0] = side.vz;
    OuterProduct12(&side, &up, &forward);
    VectorNormal(&forward, &forward);
    arg1->m[0][2] = forward.vx;
    arg1->m[1][2] = forward.vy;
    arg1->m[2][2] = forward.vz;
    arg1->t[0] = arg0->t[0];
    arg1->t[1] = arg0->t[1];
    arg1->t[2] = arg0->t[2];
}

void func_80195550(SVECTOR *arg0, MATRIX *arg1) {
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

void func_801955E0(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_801956E4);

static void func_80195D88(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_80195F08(s32 arg0, func_80195F08_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_80195F08_END) {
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

static void func_80195F70(s32 arg0, func_80195F70_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_80195F70_END) {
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

static s32 *func_80195FD8(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_8019DF38 != 0) {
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
        func_80195F70(arg4, (func_80195F70_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_80195F70(arg4, (func_80195F70_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_80195F70(arg4, (func_80195F70_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_801961E4(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_801961E4_table depthTab;
    func_801961E4_table animTab;
    u8 *entry;
    func_801961E4_slot slot;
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
        slot.word = func_80195FD8(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_80195FD8(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_80195FD8(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_8019DF38 != 0) {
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
            func_80195F08(arg0[1], (func_80195F08_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_80195F08(arg0[1], (func_80195F08_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_80195F08(arg0[1], (func_80195F08_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_8019DF38 == 0) {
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
                if (depthKey == FUNC_80195F08_END) {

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
            if (D_8019DF38 == 0) {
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
                if (animKey == FUNC_80195F08_END) {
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
    if (D_8019DF38 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_80196804(void) {
    func_800C5338(0x1);
}

void func_80196824(void) {
    func_800C5338(0);
}

void func_80196844(D_801A3E38_Struct *arg0) {
    D_801A3E38 = arg0;
    D_801A3E38->unk0 = 0;
    D_801A3E38->unk1 = 0;
    D_801A3E38->unk3 = D_801A3E38->unk4 = 0;
    D_801A3E38->unk2 = 1;
    D_8019DF38 = 0;
}

void func_80196884(s32 arg0) {
    D_801A3E38_Entry *entry = &D_801A3E38->unk8[D_801A3E38->unk4];

    if (entry->unk0 < 3) {
        func_800BB084(entry->unk4);
        D_801A3E38->unk1 = entry->unk0;
    } else if (entry->unk0 < 5) {
        D_801A3E38->unk2 = 0;
        func_800C49A8(entry->unk4, &D_801A3E38->unk2);
        D_801A3E38->unk1 = entry->unk0 - 3;
    } else {
        D_801A3E38->unk1 = 0;
    }
    D_801A3E38->unk4++;
    D_801A3E38->unk0 = 0;
}

void func_80196954(s16 arg0, u8 *arg1, s16 arg2) {
    D_801A3E38_Struct *queue = D_801A3E38;
    D_801A3E38_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_8019698C(void) {
    D_801A3E38_Entry *entry;

    if (D_801A3E38->unk0 == 0) {
        if (D_801A3E38->unk4 < D_801A3E38->unk3) {
            entry = &D_801A3E38->unk8[D_801A3E38->unk4];
            if (D_801A3E38->unk1 != 0) {
                D_801A3E38->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_80196884);
                D_801A3E38->unk0 = 1;
            }
        } else if (D_801A3E38->unk1 != 0) {
            D_801A3E38->unk1--;
        }
    }
}

s32 func_80196A38(void) {
    if (D_801A3E38->unk3 != D_801A3E38->unk4 || D_801A3E38->unk0 != 0 || D_801A3E38->unk2 == 0 || D_801A3E38->unk1 != 0) {
        func_8019698C();
        func_80196804();
        D_8019DF38 = 1;
        return 1;
    }
    func_80196824();
    D_8019DF38 = 0;
    D_801A3E38->unk3 = D_801A3E38->unk4 = 0;
    D_801A3E38->unk2 = 1;
    return 0;
}

s32 func_80196AF0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A3E38->unk4 && D_801A3E38->unk2 != 0 && D_801A3E38->unk1 == 0) || arg0 + 1 < D_801A3E38->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_8019698C();
    }
    if (passed != 0) {
        func_80196824();
    } else {
        func_80196804();
    }
    D_8019DF38 = passed == 0;
    return passed;
}

s32 func_80196BB0(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801A3E38->unk4 && D_801A3E38->unk2 != 0 && D_801A3E38->unk1 == 0) || arg0 + 1 < D_801A3E38->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_8019698C();
    }
    return passed;
}

static void func_80196C44(BattleEffectSlot *arg0, EffectMesh *arg1, func_80196C44_arg2 *arg2) {
    arg0->flags = BATTLE_SLOT_FLAG_UNK02;
    arg0->unk07C = -1;
    arg0->unk08C = NULL;
    arg0->unk078 = NULL;
    arg0->unk060.unk001 = 0;
    arg0->unk060.unk000 = 0;
    arg0->unk060.mesh = arg0->unk060.unk008 = arg1;
    arg0->unk060.unk00C.unk0.bytes[1] = 0;
    arg0->unk028.word = 0x808080;
    arg1->skeleton = (EffectSkeleton *)((u8 *)arg2 + arg2->unk4);
    arg1->parts = (u32 *)((u8 *)arg2 + arg2->unk8);
    arg1->unk008 = (u8 *)arg2 + arg2->unkC;
    arg1->unk00C.u = (u16 *)((u8 *)arg2 + arg2->unk10);
}

static void func_80196CC0(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80196CF0(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_80196D50(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_80196D50_work *work = func_800B3698(sizeof(func_80196D50_work));

    attachment = &arg0->unk060;
    CompMatrix(&D_800F02C8, &arg0->mtx, &work->unk0);
    func_800BD1B4(attachment, &work->unk0);
    work->unk20.unk04 = arg1;
    work->unk20.unk18 = 320;
    work->unk20.unk14 = 0;
    work->unk20.unk16 = 0;
    work->unk20.unk1A = 216;

    *(s32 *)&work->unk20.unk1C.cv = arg0->unk028.word;
    *(u32 *)&work->unk20.unk28 = 0;
    work->unk20.unk24 = 0;
    work->unk20.unk20 = arg0->unk07C;
    work->unk20.unk10 = arg3;

    arg2 = func_800BB1B4(attachment->mesh, &work->unk20, D_800FA5E8->ot, 4, arg2);
    func_800BC420(attachment);
    func_800B36B8(sizeof(func_80196D50_work));
    return arg2;
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80196E48);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019769C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019784C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197A68);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197B60);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197D30);

void func_80197DFC(func_80197DFC_arg0 *arg0, func_80197DFC_arg0 *arg1, s32 arg2) {
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk0);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk0);
    gte_gpl1();
    gte_stsv(&D_800E3D78);
    gte_lddp(0x1000 - arg2);
    gte_ldsv(&arg0->unk6);
    gte_gpf1();
    gte_lddp(arg2);
    gte_ldsv(&arg1->unk6);
    gte_gpl1();
    gte_stsv(&D_800E3D70);
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197EF4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80197FA4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198028);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198238);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198544);

static s32 func_8019871C(void) {

    D_801A3DA0 = (D_801A3DA0 * 128 - D_801A3DA0 - D_801A3DA0 - D_801A3DA0 + 14) & 0x7FFF;
    return D_801A3DA0;
}

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198748);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198DE0);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80198F54);

void *func_80198F94(BattleSpritePrim *arg0, u32 *arg1, s32 arg2, void *arg3) {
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
        if (!(arg0->gteFlag & FUNC_80198F94_GTE_FLAGS)) {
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

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019940C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199488);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199684);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199710);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199880);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019990C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019998C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199A24);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199C9C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199D58);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199E10);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_80199F24);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A038);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A254);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A4F4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A6E0);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A880);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019A988);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019AB20);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019ABFC);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019ACBC);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019AD3C);

POLY_F4 *func_8019AF60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_F4 *arg4) {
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

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019B01C);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019B0A4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019D9C4);

INCLUDE_ASM("asm/ovl/effect_325/nonmatchings/effect_325_542C", func_8019DD28);
