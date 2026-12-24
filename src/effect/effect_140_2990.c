/**
 * @file effect_140_2990.c
 * @brief Phoenix Pinion (Rebirth Flame)
 */
#include "common.h"
#include "battle/bc_object14.h"
#include "effect/lib/rot.h"
#include "effect/lib/func_801A0370.h"
#include "effect/effect_140_2990.h"
#include "battle/bc_object1.h"
#include "effect/lib/fill.h"
#include "effect/lib/pose.h"
#include "battle/bc_object16.h"

typedef struct {
    /** 0x00 */ s32 *unk0;
    /** 0x04 */ CVECTOR unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ u8 padC[0x2];
    /** 0x0E */ u16 unkE;
    /** 0x10 */ RECT unk10;
    /** 0x18 */ RECT unk18;
    /** 0x20 */ s32 *unk20;
    /** 0x24 */ s32 *unk24;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ s32 unk30;
    /** 0x34 */ s32 unk34;
    /** 0x38 */ SVECTOR unk38;
    /** 0x40 */ SVECTOR unk40;
    /** 0x48 */ SVECTOR unk48;
    /** 0x50 */ SVECTOR unk50;
} func_80195830_arg0;

void *func_801953D4(func_80195830_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3);

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
} func_80193548_depth;

typedef struct {
    /** 0x00 */ u16 unk0[4];
    /** 0x08 */ s16 unk8[4];
    /** 0x10 */ s16 unk10[4];
} func_80193548_colour;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
} func_80193548_anim;

typedef union {
    s32 *word;
    u16 *half;
    s16 *shalf;
    func_80193548_colour *colour;
    func_80193548_depth *depth;
    func_80193548_anim *anim;
} func_80193548_slot;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_80193548_depthKey;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u16 unk4[2];
    /** 0x08 */ s32 unk8[3];
} func_80193548_animKey;

typedef union {
    s32 *word;
    u16 *half;
    func_80193548_depthKey *depth;
    func_80193548_animKey *anim;
} func_80193548_table;

static s32 *func_8019333C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5);

typedef struct {
    /** 0x00 */ MATRIX unk0;
    /** 0x20 */ func_800BB1B4_arg1 unk20;
} func_80193C74_work;

#define FUNC_801932D4_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s32 unk4[3];
} func_801932D4_arg1;

static void func_801932D4(s32 arg0, func_801932D4_arg1 *arg1, s32 *arg2);

#define FUNC_8019326C_END (-1)

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ SVECTOR unk4;
} func_8019326C_arg1;

static void func_8019326C(s32 arg0, func_8019326C_arg1 *arg1, s16 *arg2);

typedef struct {
    /** 0x00 */ u8 pad0[0x4];
    /** 0x04 */ s32 unk4;
    /** 0x08 */ s32 unk8;
    /** 0x0C */ s32 unkC;
    /** 0x10 */ s32 unk10;
} func_80193B68_arg2;

void func_801947AC(void);

static void func_8019478C(void);

void func_8019480C(s32 arg0);

typedef struct {
    /** 0x00 */ s16 unk0;
    /** 0x02 */ s16 unk2;
    /** 0x04 */ u8 *unk4;
} D_801B28C0_Entry;

typedef struct {
    /** 0x00 */ u8 unk0;
    /** 0x01 */ u8 unk1;
    /** 0x02 */ u8 unk2;
    /** 0x03 */ u8 unk3;
    /** 0x04 */ u8 unk4;
    /** 0x05 */ u8 pad5[3];
    /** 0x08 */ D_801B28C0_Entry unk8[0];
} D_801B28C0_Struct;

extern D_801B28C0_Struct *D_801B28C0;

void func_80194968(void);

void func_80192990(MATRIX *arg0, MATRIX *arg1) {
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

void func_80192AB4(SVECTOR *arg0, MATRIX *arg1) {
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

void func_80192B44(EffectVertexAnim *anim, s32 frameA, s32 frameB, s32 t, SVECTOR *out) {
    func_801A0370_1(anim, frameA, frameB, t, out);
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80192C48);

static void func_801930EC(EffectPoseModel *arg0, s32 *arg1, s32 arg2) {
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

static void func_8019326C(s32 arg0, func_8019326C_arg1 *arg1, s16 *arg2) {
    s32 recordId = arg1->unk0;
    SVECTOR *vec;

    while (recordId < arg0) {
        if (recordId == FUNC_8019326C_END) {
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

static void func_801932D4(s32 arg0, func_801932D4_arg1 *arg1, s32 *arg2) {
    s32 recordId = arg1->unk0;
    s32 *words;

    while (recordId < arg0) {
        if (recordId == FUNC_801932D4_END) {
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

static s32 *func_8019333C(s32 arg0, u8 *arg1, s32 **arg2, s32 *arg3, s32 arg4, s16 *arg5) {
    s32 *cursor = *arg2;
    s32 *vel;
    s32 *acc;
    s32 *pos;

    if (D_80197584 != 0) {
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
        func_801932D4(arg4, (func_801932D4_arg1 *)(arg1 + *cursor++), arg3);
        arg5[0] = *arg3++ >> 16;
        arg5[1] = *arg3++ >> 16;
        arg5[2] = *arg3++ >> 16;
    } else if (arg0 & (EFFECT_POSE_VEL0 | EFFECT_POSE_ACC0)) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_VEL0) {
        func_801932D4(arg4, (func_801932D4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    } else if (arg0 & EFFECT_POSE_ACC0) {
        arg3 += 3;
    }
    if (arg0 & EFFECT_POSE_ACC0) {
        func_801932D4(arg4, (func_801932D4_arg1 *)(arg1 + *cursor++), arg3);
        arg3 += 3;
    }
    *arg2 = cursor;
    return arg3;
}

static s32 func_80193548(s32 *arg0, EffectPartFn arg1, EffectDrawRequest *arg2) {
    EffectPartPose part;
    s32 *cursor;
    EffectPoseParts *parts;
    s32 *offset;
    func_80193548_table depthTab;
    func_80193548_table animTab;
    u8 *entry;
    func_80193548_slot slot;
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
        slot.word = func_8019333C(flags, entry, &cursor, slot.word, arg0[1], part.pos);
        slot.word = func_8019333C(flags >> 3, entry, &cursor, slot.word, arg0[1], part.rot);
        slot.word = func_8019333C(flags >> 6, entry, &cursor, slot.word, arg0[1], part.scale);

        if (D_80197584 != 0) {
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
            func_8019326C(arg0[1], (func_8019326C_arg1 *)(entry + *cursor++), slot.shalf);

            part.colour.r = *slot.half++ >> 8;
            part.colour.g = *slot.half++ >> 8;
            part.colour.b = *slot.half >> 8;
            part.colour.cd = 0;
            slot.word++;
        } else if (flags & (EFFECT_POSE_VEL3 | EFFECT_POSE_ACC3)) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_VEL3) {
            func_8019326C(arg0[1], (func_8019326C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        } else if (flags & EFFECT_POSE_ACC3) {
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_ACC3) {
            func_8019326C(arg0[1], (func_8019326C_arg1 *)(entry + *cursor++), slot.shalf);
            slot.word += 2;
        }
        if (flags & EFFECT_POSE_DEPTH) {
            if (D_80197584 == 0) {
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
                if (depthKey == FUNC_8019326C_END) {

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
            if (D_80197584 == 0) {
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
                if (animKey == FUNC_8019326C_END) {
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
    if (D_80197584 == 0) {
        arg0[1]++;
    }
    return frames - arg0[1];
}

static void func_80193B68(BattleEffectSlot *arg0, EffectMesh *arg1, func_80193B68_arg2 *arg2) {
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

static void func_80193BE4(BattleEffectSlot *arg0, s16 arg1) {
    func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg1);
}

static void func_80193C14(BattleEffectSlot *arg0) {
    if (func_800BCA3C(&arg0->unk060, &arg0->unk060.unk00C) == 1) {
        func_800BCF6C(&arg0->unk060, &arg0->unk060.unk00C, arg0->unk060.unk00C.unk0.b);
    }
}

static s32 func_80193C74(BattleEffectSlot *arg0, func_800BB368_out *arg1, u32 arg2, s32 arg3) {
    struct EffectAttachment *attachment;
    func_80193C74_work *work = func_800B3698(sizeof(func_80193C74_work));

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
    func_800B36B8(sizeof(func_80193C74_work));
    return arg2;
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80193D6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801942F8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801944A8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801946B4);

static void func_8019478C(void) {
    func_800C5338(0x1);
}

void func_801947AC(void) {
    func_800C5338(0);
}

void func_801947CC(D_801B28C0_Struct *arg0) {
    D_801B28C0 = arg0;
    D_801B28C0->unk0 = 0;
    D_801B28C0->unk1 = 0;
    D_801B28C0->unk3 = D_801B28C0->unk4 = 0;
    D_801B28C0->unk2 = 1;
    D_80197584 = 0;
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_8019480C);

void func_80194930(s16 arg0, u8 *arg1, s16 arg2) {
    D_801B28C0_Struct *queue = D_801B28C0;
    D_801B28C0_Entry *entry = &queue->unk8[queue->unk3++];

    entry->unk0 = arg2;
    entry->unk2 = arg0;
    entry->unk4 = arg1;
}

void func_80194968(void) {
    D_801B28C0_Entry *entry;

    if (D_801B28C0->unk0 == 0) {
        if (D_801B28C0->unk4 < D_801B28C0->unk3) {
            entry = &D_801B28C0->unk8[D_801B28C0->unk4];
            if (D_801B28C0->unk1 != 0) {
                D_801B28C0->unk1--;
            } else {
                func_8009B5C4(entry->unk2, entry->unk4, 0, func_8019480C);
                D_801B28C0->unk0 = 1;
            }
        } else if (D_801B28C0->unk1 != 0) {
            D_801B28C0->unk1--;
        }
    }
}

s32 func_80194A14(void) {
    if (D_801B28C0->unk3 != D_801B28C0->unk4 || D_801B28C0->unk0 != 0 || D_801B28C0->unk2 == 0 || D_801B28C0->unk1 != 0) {
        func_80194968();
        func_8019478C();
        D_80197584 = 1;
        return 1;
    }
    func_801947AC();
    D_80197584 = 0;
    D_801B28C0->unk3 = D_801B28C0->unk4 = 0;
    D_801B28C0->unk2 = 1;
    return 0;
}

s32 func_80194ACC(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B28C0->unk4 && D_801B28C0->unk2 != 0 && D_801B28C0->unk1 == 0) || arg0 + 1 < D_801B28C0->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80194968();
    }
    if (passed != 0) {
        func_801947AC();
    } else {
        func_8019478C();
    }
    D_80197584 = passed == 0;
    return passed;
}

s32 func_80194B8C(s32 arg0) {
    s32 passed = 0;

    if ((arg0 < D_801B28C0->unk4 && D_801B28C0->unk2 != 0 && D_801B28C0->unk1 == 0) || arg0 + 1 < D_801B28C0->unk4) {
        passed = 1;
    }
    if (passed == 0) {
        func_80194968();
    }
    return passed;
}

void func_80194C20(MATRIX *arg0) {
    ApplyMatrixLV(&D_800F02C8, (VECTOR *)arg0->t, (VECTOR *)arg0->t);
    arg0->t[0] += D_800F02C8.t[0];
    arg0->t[1] += D_800F02C8.t[1];
    arg0->t[2] += D_800F02C8.t[2];

    *(s32 *)&arg0->m[0][0] = *(s32 *)&D_800F02C8.m[0][0];
    *(s32 *)&arg0->m[0][2] = *(s32 *)&D_800F02C8.m[0][2];
    *(s32 *)&arg0->m[1][1] = *(s32 *)&D_800F02C8.m[1][1];
    *(s32 *)&arg0->m[2][0] = *(s32 *)&D_800F02C8.m[2][0];
    arg0->m[2][2] = D_800F02C8.m[2][2];
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194CD8);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194DFC);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80194F6C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195064);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801953D4);

void *func_80195830(func_80195830_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    s32 *file = arg0->unk0;

    file = (s32 *)((u8 *)file + file[0]);
    arg0->unk24 = file + 7;
    return func_801953D4(arg0, arg1, arg2, arg3);
}

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195868);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195970);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195B5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80195BB0);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80196D5C);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_80197050);

INCLUDE_ASM("asm/ovl/effect_140/nonmatchings/effect_140_2990", func_801973F4);
